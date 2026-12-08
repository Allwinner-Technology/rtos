/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#include <heap_leak.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <hal/aw_list.h>
#include <hal_cmd.h>
#include <hal_mem.h>
#include <hal_atomic.h>

#define HEAP_LEAK_CALLER_NUM   (5)
#ifndef CONFIG_PM_HEAP_LEAK_MIN_SIZE
#define CONFIG_PM_HEAP_LEAK_MIN_SIZE 512
#endif
#define HEAP_LEAK_MIN_SIZE     (CONFIG_PM_HEAP_LEAK_MIN_SIZE)  /* only track allocations >= this size */

/* per-allocation ptr entry, linked under its aggregate node */
typedef struct heap_leak_ptr {
	void *ptr;
	uint32_t size;
	struct list_head node;
} heap_leak_ptr_t;

/* aggregate node: one per unique backtrace path */
typedef struct {
	uint32_t count;                         /* number of live allocations with this backtrace */
	uint32_t total_size;                    /* sum of all live allocation sizes */
	struct list_head node;                  /* link in heap_leak_list */
	struct list_head ptr_list;              /* list of heap_leak_ptr_t under this path */
	void *caller[HEAP_LEAK_CALLER_NUM];    /* shared backtrace (key for matching) */
} heap_leak_node_t;

extern void __internal_free(void *ptr);
extern void *__internal_malloc(uint32_t size);
extern void memleak_malloc_sethook(void (*hook)(void *ptr, uint32_t size));
extern void memleak_free_sethook(void (*hook)(void *ptr));

static hal_spinlock_t heap_leak_lock;
static struct list_head heap_leak_list = LIST_HEAD_INIT(heap_leak_list);
static uint32_t heap_leak_open = 0;

static void heap_leak_malloc_hook(void *ptr, uint32_t size)
{
	uint32_t i;
	void *caller[HEAP_LEAK_CALLER_NUM];
	struct list_head *pos;
	heap_leak_node_t *node;
	heap_leak_ptr_t *pentry;

	if (!heap_leak_open) {
		return;
	}

	if (size < HEAP_LEAK_MIN_SIZE) {
		return;
	}

	memset(caller, 0, sizeof(caller));
	backtrace(NULL, caller, HEAP_LEAK_CALLER_NUM, 3, NULL);

	hal_spin_lock(&heap_leak_lock);
	/* heap_leak_stop() may have run after the lockless fast check above. */
	if (!heap_leak_open) {
		hal_spin_unlock(&heap_leak_lock);
		return;
	}
	/* find existing node with same backtrace */
	list_for_each(pos, &heap_leak_list) {
		node = container_of(pos, heap_leak_node_t, node);
		for (i = 0; i < HEAP_LEAK_CALLER_NUM; i++) {
			if (node->caller[i] != caller[i]) {
				break;
			}
		}
		if (i == HEAP_LEAK_CALLER_NUM) {
			/* matched: record ptr and increment count */
			pentry = __internal_malloc(sizeof(*pentry));
			if (pentry == NULL) {
				hal_spin_unlock(&heap_leak_lock);
				return;
			}
			pentry->ptr = ptr;
			pentry->size = size;
			list_add(&pentry->node, &node->ptr_list);
			node->count++;
			node->total_size += size;
			hal_spin_unlock(&heap_leak_lock);
			return;
		}
	}

	/* no match: create new aggregate node */
	node = __internal_malloc(sizeof(*node));
	if (node == NULL) {
		hal_spin_unlock(&heap_leak_lock);
		return;
	}
	memset(node, 0x00, sizeof(*node));
	memcpy(node->caller, caller, sizeof(caller));
	INIT_LIST_HEAD(&node->ptr_list);
	/* record ptr entry */
	pentry = __internal_malloc(sizeof(*pentry));
	if (pentry == NULL) {
		__internal_free(node);
		hal_spin_unlock(&heap_leak_lock);
		return;
	}
	pentry->ptr = ptr;
	pentry->size = size;
	list_add(&pentry->node, &node->ptr_list);
	node->count = 1;
	node->total_size = size;
	list_add(&node->node, &heap_leak_list);
	hal_spin_unlock(&heap_leak_lock);
}

static void heap_leak_free_hook(void *ptr)
{
	struct list_head *pos;
	struct list_head *n;
	struct list_head *ppos;
	struct list_head *pn;
	heap_leak_node_t *node;
	heap_leak_ptr_t *pentry;

	/* Always remove an already tracked allocation, including while stopped. */
	hal_spin_lock(&heap_leak_lock);
	if (list_empty(&heap_leak_list)) {
		hal_spin_unlock(&heap_leak_lock);
		return;
	}
	list_for_each_safe(pos, n, &heap_leak_list) {
		node = container_of(pos, heap_leak_node_t, node);
		list_for_each_safe(ppos, pn, &node->ptr_list) {
			pentry = container_of(ppos, heap_leak_ptr_t, node);
			if (pentry->ptr == ptr) {
				/* found: remove ptr entry, decrement count */
				node->total_size -= pentry->size;
				node->count--;
				list_del(ppos);
				__internal_free(pentry);
				/* if no more allocations under this path, remove aggregate node */
				if (node->count == 0) {
					list_del(pos);
					__internal_free(node);
				}
				hal_spin_unlock(&heap_leak_lock);
				return;
			}
		}
	}
	hal_spin_unlock(&heap_leak_lock);
}

void heap_leak_init(void)
{
	hal_spin_lock_init(&heap_leak_lock);

	hal_spin_lock(&heap_leak_lock);
	heap_leak_open = 0;
	INIT_LIST_HEAD(&heap_leak_list);
	memleak_malloc_sethook(heap_leak_malloc_hook);
	memleak_free_sethook(heap_leak_free_hook);
	hal_spin_unlock(&heap_leak_lock);
	printf("heap_leak: INIT, min_size=%u\n", HEAP_LEAK_MIN_SIZE);
}

void heap_leak_reset(void)
{
	heap_leak_node_t *node = NULL;
	heap_leak_ptr_t *pentry;
	struct list_head *pos;
	struct list_head *n;
	struct list_head *ppos;
	struct list_head *pn;

	hal_spin_lock(&heap_leak_lock);
	list_for_each_safe(pos, n, &heap_leak_list) {
		node = container_of(pos, heap_leak_node_t, node);
		/* free all ptr entries under this node */
		list_for_each_safe(ppos, pn, &node->ptr_list) {
			pentry = container_of(ppos, heap_leak_ptr_t, node);
			list_del(ppos);
			__internal_free(pentry);
		}
		list_del(pos);
		__internal_free(node);
	}
	INIT_LIST_HEAD(&heap_leak_list);
	hal_spin_unlock(&heap_leak_lock);
}

void heap_leak_deinit(void)
{
	heap_leak_node_t *node = NULL;
	heap_leak_ptr_t *pentry;
	struct list_head *pos;
	struct list_head *n;
	struct list_head *ppos;
	struct list_head *pn;

	hal_spin_lock(&heap_leak_lock);
	heap_leak_open = 0;
	memleak_malloc_sethook(NULL);
	memleak_free_sethook(NULL);
	list_for_each_safe(pos, n, &heap_leak_list) {
		node = container_of(pos, heap_leak_node_t, node);
		/* free all ptr entries under this node */
		list_for_each_safe(ppos, pn, &node->ptr_list) {
			pentry = container_of(ppos, heap_leak_ptr_t, node);
			list_del(ppos);
			__internal_free(pentry);
		}
		list_del(pos);
		__internal_free(node);
	}
	INIT_LIST_HEAD(&heap_leak_list);
	hal_spin_unlock(&heap_leak_lock);

	hal_spin_lock_deinit(&heap_leak_lock);
}

void heap_leak_start(void)
{
	hal_spin_lock(&heap_leak_lock);
	heap_leak_open = 1;
	hal_spin_unlock(&heap_leak_lock);
	printf("heap_leak: START\n");
}

void heap_leak_stop(void)
{
	hal_spin_lock(&heap_leak_lock);
	heap_leak_open = 0;
	hal_spin_unlock(&heap_leak_lock);
	printf("heap_leak: STOP\n");
}

void heap_leak_show(void)
{
	heap_leak_show_tag(NULL);
}

void heap_leak_show_tag(const char *tag)
{
	uint32_t i = 0;
	uint32_t j = 0;
	uint32_t total = 0;
	uint32_t node_cnt = 0;
	uint32_t ptr_cnt = 0;
	struct list_head *pos;
	struct list_head *ppos;
	heap_leak_node_t *node;
	heap_leak_ptr_t *pentry;

	hal_spin_lock(&heap_leak_lock);
	if (tag)
		printf("===== heap_leak: [%s] =====\n", tag);
	list_for_each(pos, &heap_leak_list) {
		node = container_of(pos, heap_leak_node_t, node);
		total += node->total_size;
		node_cnt++;
		printf("\t heap_leak: %u count = %u, total_size = %u\n",
				i++, node->count, node->total_size);
		/* print each individual size */
		j = 0;
		list_for_each(ppos, &node->ptr_list) {
			pentry = container_of(ppos, heap_leak_ptr_t, node);
			ptr_cnt++;
			printf("                [%u] size = %u\n", j++, pentry->size);
		}
		/* print backtrace */
		for (j = 0; j < HEAP_LEAK_CALLER_NUM; j++)
		{
			if (node->caller[j] != NULL) {
				printf("                backtrace : 0x%p\n", node->caller[j]);
			}
		}
	}
	printf("heap_leak total size: %u\n", total);
	printf("heap_leak meta overhead: %u nodes(%uB) + %u ptrs(%uB) = %uB\n",
			node_cnt, (uint32_t)sizeof(heap_leak_node_t),
			ptr_cnt, (uint32_t)sizeof(heap_leak_ptr_t),
			node_cnt * sizeof(heap_leak_node_t) + ptr_cnt * sizeof(heap_leak_ptr_t));
	if (tag)
		printf("===== heap_leak: [%s] end =====\n", tag);
	hal_spin_unlock(&heap_leak_lock);
}
