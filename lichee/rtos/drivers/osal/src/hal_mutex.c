/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#include <hal_osal.h>
#include "port_misc.h"
#include <trace_event.h>

int hal_mutex_init(hal_mutex_t mutex)
{
	trace_event_count(EV_MUTEX, "", mutex, ARG_INT_RENAME(mutex, 1));
	mutex->ptr = xSemaphoreCreateMutexStatic(&mutex->entry);
	if (mutex->ptr == NULL) {
		return HAL_ERROR;
	}
	return HAL_OK;
}

int hal_mutex_detach(hal_mutex_t mutex)
{
	vSemaphoreDelete(mutex->ptr);
	mutex->ptr = NULL;
	return HAL_OK;
}

hal_mutex_t hal_mutex_create(void)
{
	/* default not support recursive */
	int ret = 0;
	hal_mutex_t mutex = hal_malloc(sizeof(*mutex));
	if (!mutex)
		return NULL;

	ret = hal_mutex_init(mutex);
	if (ret == HAL_ERROR) {
		free(mutex);
		mutex = NULL;
		return NULL;
	}
	return mutex;
}

int hal_mutex_delete(hal_mutex_t mutex)
{
	trace_event_count(EV_MUTEX, "", mutex, ARG_INT_RENAME(mutex, 0));
	if (mutex == NULL || mutex->ptr == NULL) {
		return HAL_ERROR;
	}
	hal_mutex_detach(mutex);
	hal_free(mutex);

	return HAL_OK;
}

int hal_mutex_unlock(hal_mutex_t mutex)
{
	BaseType_t ret;
	BaseType_t xHigherPriorityTaskWoken = pdFALSE;

	if (mutex == NULL || mutex->ptr == NULL) {
		return HAL_INVALID;
	}
	trace_event_end(EV_MUTEX, "unlock", ARG_PTR(mutex));

	if (hal_interrupt_get_nest()) {
		ret = xSemaphoreGiveFromISR(mutex->ptr, &xHigherPriorityTaskWoken);
		if (ret == pdPASS) {
			portEND_SWITCHING_ISR(xHigherPriorityTaskWoken);
		}
	}
	else
		ret = xSemaphoreGive(mutex->ptr);

	if (ret != pdPASS) {
		return HAL_ERROR;
	}

	return HAL_OK;
}

int hal_mutex_timedwait(hal_mutex_t mutex, int ticks)
{
	TickType_t xDelay = (TickType_t)ticks;
	BaseType_t xHigherPriorityTaskWoken = pdFALSE;
	BaseType_t ret;

	if (mutex == NULL || mutex->ptr == NULL) {
		return HAL_INVALID;
	}

	trace_event_begin(EV_MUTEX, "lock", ARG_PTR(mutex), ARG_INT(ticks));

	if (hal_interrupt_get_nest()) {
		ret = xSemaphoreTakeFromISR(mutex->ptr, &xHigherPriorityTaskWoken);
		if (ret == pdPASS) {
			portEND_SWITCHING_ISR(xHigherPriorityTaskWoken);
		}
	}
	else
		ret = xSemaphoreTake(mutex->ptr, xDelay);

	if (ret != pdPASS) {
		trace_event_end(EV_MUTEX, "lock_fail");
		return HAL_ERROR;
	}

	return HAL_OK;
}

int hal_mutex_lock(hal_mutex_t mutex)
{
	TickType_t xDelay = portMAX_DELAY;

	return hal_mutex_timedwait(mutex, xDelay);
}

int hal_mutex_trylock(hal_mutex_t mutex)
{
	TickType_t xDelay = 0;

	return hal_mutex_timedwait(mutex, xDelay);
}

