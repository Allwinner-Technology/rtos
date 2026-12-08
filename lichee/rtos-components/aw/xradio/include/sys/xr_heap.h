/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _SYS_XR_HEAP_H_
#define _SYS_XR_HEAP_H_

#include <stdio.h>
#include <stdint.h>

typedef void *(*sys_malloc_fn)(size_t size);
typedef void *(*sys_realloc_fn)(void *ptr, size_t size);
typedef void *(*sys_calloc_fn)(size_t nmemb, size_t size);
typedef void (*sys_free_fn)(void *ptr);


#endif /* _SYS_XR_HEAP_H_ */
