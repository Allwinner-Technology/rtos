/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#include <fcntl.h>
#include <time.h>
#include <stdio.h>
#include "kernel/os/os_debug.h"
#include <kernel/os/os_queue.h>
#include <kernel/os/os_util.h>

XR_OS_Status XR_OS_QueueCreate(XR_OS_Queue_t *queue, uint32_t queueLen, uint32_t itemSize)
{
//	XR_OS_HANDLE_ASSERT(!XR_OS_QueueIsValid(queue), queue->handle);

	queue->handle = xQueueCreate(queueLen, itemSize);
	if (queue->handle == NULL) {
		XR_OS_ERR("err %"XR_OS_HANDLE_F"\n", queue->handle);
		return XR_OS_FAIL;
	}

	return XR_OS_OK;
}

XR_OS_Status XR_OS_QueueDelete(XR_OS_Queue_t *queue)
{
	UBaseType_t ret;

	XR_OS_HANDLE_ASSERT(XR_OS_QueueIsValid(queue), queue->handle);

	ret = uxQueueMessagesWaiting(queue->handle);
	if (ret > 0) {
		XR_OS_ERR("queue %"XR_OS_HANDLE_F" is not empty\n", queue->handle);
		return XR_OS_FAIL;
	}

	vQueueDelete(queue->handle);
	XR_OS_QueueSetInvalid(queue);
	return XR_OS_OK;
}

XR_OS_Status XR_OS_QueueSend(XR_OS_Queue_t *queue, const void *item, XR_OS_Time_t waitMS)
{
	BaseType_t ret;
	BaseType_t taskWoken;

	XR_OS_HANDLE_ASSERT(XR_OS_QueueIsValid(queue), queue->handle);

	if (XR_OS_IsISRContext()) {
		taskWoken = pdFALSE;
		ret = xQueueSendFromISR(queue->handle, item, &taskWoken);
		if (ret != pdPASS) {
			XR_OS_DBG("%s() fail @ %d\n", __func__, __LINE__);
			return XR_OS_FAIL;
		}
		portEND_SWITCHING_ISR(taskWoken);
	} else {
		ret = xQueueSend(queue->handle, item, XR_OS_CalcWaitTicks(waitMS));
		if (ret != pdPASS) {
			XR_OS_DBG("%s() fail @ %d, %"XR_OS_TIME_F" ms\n", __func__, __LINE__, waitMS);
			return XR_OS_FAIL;
		}
	}

	return XR_OS_OK;
}

XR_OS_Status XR_OS_QueueReceive(XR_OS_Queue_t *queue, void *item, XR_OS_Time_t waitMS)
{
	BaseType_t ret;
	BaseType_t taskWoken;

	XR_OS_HANDLE_ASSERT(XR_OS_QueueIsValid(queue), queue->handle);

	if (XR_OS_IsISRContext()) {
		taskWoken = pdFALSE;
		ret = xQueueReceiveFromISR(queue->handle, item, &taskWoken);
		if (ret != pdPASS) {
			XR_OS_DBG("%s() fail @ %d\n", __func__, __LINE__);
			return XR_OS_FAIL;
		}
		portEND_SWITCHING_ISR(taskWoken);
	} else {
		ret = xQueueReceive(queue->handle, item, XR_OS_CalcWaitTicks(waitMS));
		if (ret != pdPASS) {
			XR_OS_DBG("%s() fail @ %d, %"XR_OS_TIME_F" ms\n", __func__, __LINE__, waitMS);
			return XR_OS_FAIL;
		}
	}

	return XR_OS_OK;
}

uint32_t XR_OS_QueueMessagesWaiting(XR_OS_Queue_t *queue)
{
	XR_OS_HANDLE_ASSERT(XR_OS_QueueIsValid(queue), queue->handle);

	return (uint32_t)uxQueueMessagesWaiting(queue->handle);
}
