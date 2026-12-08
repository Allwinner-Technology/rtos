/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef _HEAP_TRACE_H_
#define _HEAP_TRACE_H_

#ifdef __cplusplus
extern "C" {
#endif

#ifdef CONFIG_HEAP_TRACE
void *heap_trace_malloc(size_t size);
void *heap_trace_calloc(size_t size, size_t len);
void *heap_trace_realloc(void *old, size_t len);
void heap_trace_free(void *ptr);
#endif

#ifdef __cplusplus
}
#endif

#endif
