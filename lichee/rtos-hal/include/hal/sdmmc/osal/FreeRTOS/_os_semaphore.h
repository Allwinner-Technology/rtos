/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

/**
 * @file os_semaphore.h
 * @author ALLWINNERTECH IOT WLAN Team
 */

#ifndef _KERNEL_OS_FREERTOS_OS_SEMAPHORE_H_
#define _KERNEL_OS_FREERTOS_OS_SEMAPHORE_H_

#include "_os_common.h"
#include "semphr.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Semaphore object definition
 */
typedef struct OS_Semaphore {
    SemaphoreHandle_t   handle;
} OS_Semaphore_t;

OS_Status OS_SemaphoreCreate(OS_Semaphore_t *sem, uint32_t initCount, uint32_t maxCount);
OS_Status OS_SemaphoreCreateBinary(OS_Semaphore_t *sem);
OS_Status OS_SemaphoreDelete(OS_Semaphore_t *sem);
OS_Status OS_SemaphoreWait(OS_Semaphore_t *sem, OS_Time_t waitMS);
OS_Status OS_SemaphoreRelease(OS_Semaphore_t *sem);
OS_Status OS_SemaphoreReset(OS_Semaphore_t *sem);


/**
 * @brief Check whether the semaphore object is valid or not
 * @param[in] sem Pointer to the semaphore object
 * @return 1 on valid, 0 on invalid
 */
static __always_inline int OS_SemaphoreIsValid(OS_Semaphore_t *sem)
{
	return (sem->handle != OS_INVALID_HANDLE);
}

/**
 * @brief Set the semaphore object to invalid state
 * @param[in] sem Pointer to the semaphore object
 * @return None
 */
static __always_inline void OS_SemaphoreSetInvalid(OS_Semaphore_t *sem)
{
	sem->handle = OS_INVALID_HANDLE;
}

#ifdef __cplusplus
}
#endif

#endif /* _KERNEL_OS_FREERTOS_OS_SEMAPHORE_H_ */
