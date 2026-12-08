/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#include "kernel/os/os_debug.h"
#include <kernel/os/os_mutex.h>
#include <stdio.h>
#include <FreeRTOS.h>
#include <semphr.h>
#include <kernel/os/os_util.h>

XR_OS_Status XR_OS_MutexCreate(XR_OS_Mutex_t *mutex)
{
	XR_OS_HANDLE_ASSERT(!XR_OS_MutexIsValid(mutex), mutex->handle);

	mutex->handle = xSemaphoreCreateMutex();
	if (mutex->handle == NULL) {
		XR_OS_ERR("err %"XR_OS_HANDLE_F"\n", mutex->handle);
		return XR_OS_FAIL;
	}

	return XR_OS_OK;
}

XR_OS_Status XR_OS_MutexDelete(XR_OS_Mutex_t *mutex)
{
	XR_OS_HANDLE_ASSERT(XR_OS_MutexIsValid(mutex), mutex->handle);

	vSemaphoreDelete(mutex->handle);
	XR_OS_MutexSetInvalid(mutex);
	return XR_OS_OK;
}

XR_OS_Status XR_OS_MutexLock(XR_OS_Mutex_t *mutex, XR_OS_Time_t waitMS)
{
	BaseType_t ret;

	XR_OS_HANDLE_ASSERT(XR_OS_MutexIsValid(mutex), mutex->handle);

	ret = xSemaphoreTake(mutex->handle, XR_OS_CalcWaitTicks(waitMS));
	if (ret != pdPASS) {
		XR_OS_DBG("%s() fail @ %d, %"XR_OS_TIME_F" ms\n", __func__, __LINE__, waitMS);
		return XR_OS_FAIL;
	}

	return XR_OS_OK;
}

XR_OS_Status XR_OS_MutexUnlock(XR_OS_Mutex_t *mutex)
{
	BaseType_t ret;

	XR_OS_HANDLE_ASSERT(XR_OS_MutexIsValid(mutex), mutex->handle);

	ret = xSemaphoreGive(mutex->handle);
	if (ret != pdPASS) {
		XR_OS_DBG("%s() fail @ %d\n", __func__, __LINE__);
		return XR_OS_FAIL;
	}

	return XR_OS_OK;
}

XR_OS_Status XR_OS_RecursiveMutexCreate(XR_OS_Mutex_t *mutex)
{
	XR_OS_HANDLE_ASSERT(!XR_OS_MutexIsValid(mutex), mutex->handle);

	mutex->handle = xSemaphoreCreateRecursiveMutex();
	if (mutex->handle == NULL) {
		XR_OS_ERR("err %"XR_OS_HANDLE_F"\n", mutex->handle);
		return XR_OS_FAIL;
	}

	return XR_OS_OK;
}

XR_OS_Status XR_OS_RecursiveMutexDelete(XR_OS_Mutex_t *mutex)
{
	return XR_OS_MutexDelete(mutex);
}

XR_OS_Status XR_OS_RecursiveMutexLock(XR_OS_Mutex_t *mutex, XR_OS_Time_t waitMS)
{
	BaseType_t ret;

	XR_OS_HANDLE_ASSERT(XR_OS_MutexIsValid(mutex), mutex->handle);

	ret = xSemaphoreTakeRecursive(mutex->handle, XR_OS_CalcWaitTicks(waitMS));
	if (ret != pdPASS) {
		XR_OS_DBG("%s() fail @ %d, %"XR_OS_TIME_F" ms\n", __func__, __LINE__, waitMS);
		return XR_OS_FAIL;
	}

	return XR_OS_OK;
}

XR_OS_Status XR_OS_RecursiveMutexUnlock(XR_OS_Mutex_t *mutex)
{
	BaseType_t ret;

	XR_OS_HANDLE_ASSERT(XR_OS_MutexIsValid(mutex), mutex->handle);

	ret = xSemaphoreGiveRecursive(mutex->handle);
	if (ret != pdPASS) {
		XR_OS_DBG("%s() fail @ %d\n", __func__, __LINE__);
		return XR_OS_FAIL;
	}

	return XR_OS_OK;
}

XR_OS_ThreadHandle_t XR_OS_MutexGetOwner(XR_OS_Mutex_t *mutex)
{
	if (!XR_OS_MutexIsValid(mutex)) {
		return XR_OS_INVALID_HANDLE;
	}

	return (XR_OS_ThreadHandle_t)xSemaphoreGetMutexHolder(mutex->handle);
}
