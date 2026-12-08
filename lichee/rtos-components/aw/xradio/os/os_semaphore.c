/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#include "kernel/os/os_debug.h"
#include "kernel/os/os_semaphore.h"
#include "semphr.h"
#include <kernel/os/os_util.h>

XR_OS_Status XR_OS_SemaphoreCreate(XR_OS_Semaphore_t *sem, uint32_t initCount, XR_OS_Count_t maxCount)
{
//	XR_OS_HANDLE_ASSERT(!XR_OS_SemaphoreIsValid(sem), sem->handle);

	sem->handle = xSemaphoreCreateCounting(maxCount, initCount);
	if (sem->handle == NULL) {
		XR_OS_ERR("err %"XR_OS_HANDLE_F"\n", sem->handle);
		return XR_OS_FAIL;
	}

	return XR_OS_OK;
}

XR_OS_Status XR_OS_SemaphoreCreateBinary(XR_OS_Semaphore_t *sem)
{
//	XR_OS_HANDLE_ASSERT(!XR_OS_SemaphoreIsValid(sem), sem->handle);

	sem->handle = xSemaphoreCreateBinary();
	if (sem->handle == NULL) {
		XR_OS_ERR("err %"XR_OS_HANDLE_F"\n", sem->handle);
		return XR_OS_FAIL;
	}

	return XR_OS_OK;
}

XR_OS_Status XR_OS_SemaphoreDelete(XR_OS_Semaphore_t *sem)
{
	XR_OS_HANDLE_ASSERT(XR_OS_SemaphoreIsValid(sem), sem->handle);

	vSemaphoreDelete(sem->handle);
	XR_OS_SemaphoreSetInvalid(sem);
	return XR_OS_OK;
}

XR_OS_Status XR_OS_SemaphoreWait(XR_OS_Semaphore_t *sem, XR_OS_Time_t waitMS)
{
	BaseType_t ret;
	BaseType_t taskWoken;

	XR_OS_HANDLE_ASSERT(XR_OS_SemaphoreIsValid(sem), sem->handle);

	if (XR_OS_IsISRContext()) {
		if (waitMS != 0) {
			XR_OS_ERR("%s() in ISR, wait %lu ms\n", __func__, (unsigned long)waitMS);
			return XR_OS_E_ISR;
		}
		taskWoken = pdFALSE;
		ret = xSemaphoreTakeFromISR(sem->handle, &taskWoken);
		if (ret != pdPASS) {
			XR_OS_DBG("%s() fail @ %d\n", __func__, __LINE__);
			return XR_OS_E_TIMEOUT;
		}
		portEND_SWITCHING_ISR(taskWoken);
	} else {
		ret = xSemaphoreTake(sem->handle, XR_OS_CalcWaitTicks(waitMS));
		if (ret != pdPASS) {
			XR_OS_DBG("%s() fail @ %d, %"XR_OS_TIME_F" ms\n", __func__, __LINE__, waitMS);
			return XR_OS_E_TIMEOUT;
		}
	}

	return XR_OS_OK;
}

XR_OS_Status XR_OS_SemaphoreRelease(XR_OS_Semaphore_t *sem)
{
	BaseType_t ret;
	BaseType_t taskWoken;

	XR_OS_HANDLE_ASSERT(XR_OS_SemaphoreIsValid(sem), sem->handle);

	if (XR_OS_IsISRContext()) {
		taskWoken = pdFALSE;
		ret = xSemaphoreGiveFromISR(sem->handle, &taskWoken);
		if (ret != pdPASS) {
			XR_OS_DBG("%s() fail @ %d\n", __func__, __LINE__);
			return XR_OS_FAIL;
		}
		portEND_SWITCHING_ISR(taskWoken);
	} else {
		ret = xSemaphoreGive(sem->handle);
		if (ret != pdPASS) {
			XR_OS_DBG("%s() fail @ %d\n", __func__, __LINE__);
			return XR_OS_FAIL;
		}
	}

	return XR_OS_OK;
}
