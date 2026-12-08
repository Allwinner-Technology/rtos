/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _HEAP_RETAIN_H_
#define _HEAP_RETAIN_H_

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
	HEAP_RETAIN_INDEX_EXT = 0,
	HEAP_RETAIN_INDEX_INT,
	HEAP_RETAIN_INDEX_MAX,
} heap_retain_index_t;

void heap_retain_set(heap_retain_index_t idx, uint32_t cnt);
uint32_t heap_retain_get(heap_retain_index_t idx);
void heap_retain_inc(heap_retain_index_t idx, uint32_t inc);
void heap_retain_set_cmp(heap_retain_index_t idx, uint32_t cmp);
uint32_t heap_retain_get_cmp(heap_retain_index_t idx);
void heap_retain_init(void);
void heap_retain_deinit(void);
void heap_retain_start(void);
void heap_retain_stop(void);
uint32_t heap_retain_is_trigger(void);
void heap_retain_show(void);

#ifdef __cplusplus
}
#endif
#endif /* _HEAP_RETAIN_H_ */

