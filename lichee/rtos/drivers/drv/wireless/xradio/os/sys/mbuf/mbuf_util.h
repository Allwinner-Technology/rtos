/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _MBUF_UTIL_H_
#define _MBUF_UTIL_H_

#include <string.h>
#include "mbuf_debug.h"
#if (CONFIG_MBUF_IMPL_MODE == 0)
#include "mbuf_0_mem.h"
#endif

/*
 * Memory
 */
#define MB_MEMCPY(d, s, l)  memcpy(d, s, l)
#define MB_MEMSET(d, c, l)  memset(d, c, l)
#define MB_MEMCMP(a, b, l)  memcmp(a, b, l)
#define MB_MEMMOVE(d, s, n) memmove(d, s, n)

#endif /* _MBUF_UTIL_H_ */
