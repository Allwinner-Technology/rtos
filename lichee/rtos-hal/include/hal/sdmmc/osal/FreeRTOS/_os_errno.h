/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

/**
 * @file os_errno.h
 * @author ALLWINNERTECH IOT WLAN Team
 */

#ifndef _KERNEL_OS_FREERTOS_OS_ERRNO_H_
#define _KERNEL_OS_FREERTOS_OS_ERRNO_H_

#include "_os_common.h"
#include "task.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Thread safe errno handling for FreeRTOS
 */

#if (configNUM_THREAD_LOCAL_STORAGE_POINTERS != 0)

#define OS_ERRNO_LOCATION_IDX		0

/**
 * @brief Get error number of the current thread
 * @return Error number of the current thread
 */
static __always_inline int OS_GetErrno(void)
{
	return (int)pvTaskGetThreadLocalStoragePointer(NULL, OS_ERRNO_LOCATION_IDX);
}

/**
 * @brief Set error number of the current thread
 * @param[in] Error number to be set
 * @return None
 */
static __always_inline void OS_SetErrno(int err)
{
	vTaskSetThreadLocalStoragePointer(NULL, OS_ERRNO_LOCATION_IDX, (void *)err);
}

#endif /* configNUM_THREAD_LOCAL_STORAGE_POINTERS */

#ifdef __cplusplus
}
#endif

#endif /* _KERNEL_OS_FREERTOS_OS_ERRNO_H_ */
