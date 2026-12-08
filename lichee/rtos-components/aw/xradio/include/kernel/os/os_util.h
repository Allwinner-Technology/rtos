/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _KERNEL_XR_OS_UTIL_H_
#define _KERNEL_XR_OS_UTIL_H_

#include <string.h>
#include <stdlib.h>
#include "kernel/os/os_time.h"

#ifdef __cplusplus
extern "C" {
#endif

int XR_OS_IsISRContext(void);

TickType_t XR_OS_CalcWaitTicks(XR_OS_Time_t msec);

void *XR_OS_Malloc(size_t size);

void XR_OS_Free(void *ptr);

void *XR_OS_Memcpy(void *dest, const void *src, size_t len);

void *XR_OS_Memset(void *s, int c, size_t n);

int XR_OS_Memcmp(const void *mem1, const void *mem2, size_t len);

void *XR_OS_Memmove(void *dest, const void *src, size_t len);

#ifdef __cplusplus
}
#endif

#endif /* _KERNEL_XR_OS_UTIL_H_ */
