/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */

#ifndef _KERNEL_XR_OS_COMMON_H_
#define _KERNEL_XR_OS_COMMON_H_

#include <stdio.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum  {
	XR_OS_PRIORITY_IDLE                = 0,
	XR_OS_PRIORITY_LOW                 = 1,
	XR_OS_PRIORITY_BELOW_NORMAL        = 2,
	XR_OS_PRIORITY_NORMAL              = 3,
	XR_OS_PRIORITY_NEAR_ABOVE_NORMAL   = 4,
	XR_OS_PRIORITY_ABOVE_NORMAL        = 5,
	XR_OS_PRIORITY_BELOW_HIGH          = 6,
	XR_OS_PRIORITY_HIGH                = 7,
	XR_OS_PRIORITY_REAL_TIME           = 8,
} XR_OS_Priority;

/**
 * @brief XR_OS status definition
 */
typedef enum {
	XR_OS_OK           = 0,
	XR_OS_FAIL         = -1,
	XR_OS_E_NOMEM      = -2,
	XR_OS_E_PARAM      = -3,
	XR_OS_E_TIMEOUT    = -4,
	XR_OS_E_ISR        = -5,
} XR_OS_Status;

/**
 * @brief Type definition of XR_OS handle
 */
typedef void * XR_OS_Handle_t;

/**
 * @brief Type definition of XR_OS time
 */
#ifdef CONFIG_ARCH_RISCV_RV64
typedef uint64_t XR_OS_Time_t;
typedef uint64_t XR_OS_Count_t;

#define XR_OS_WAIT_FOREVER          0xffffffffffffffffU /* Wait forever timeout value */
#define XR_OS_SEMAPHORE_MAX_COUNT   0xffffffffffffffffU /* Maximum count value for semaphore */
#else
typedef uint32_t XR_OS_Time_t;
typedef uint32_t XR_OS_Count_t;

#define XR_OS_WAIT_FOREVER          0xffffffffU /* Wait forever timeout value */
#define XR_OS_SEMAPHORE_MAX_COUNT   0xffffffffU /* Maximum count value for semaphore */
#endif

#define XR_OS_INVALID_HANDLE        NULL        /* XR_OS invalid handle */

#ifdef __cplusplus
}
#endif

#endif /* _KERNEL_XR_OS_COMMON_H_ */
