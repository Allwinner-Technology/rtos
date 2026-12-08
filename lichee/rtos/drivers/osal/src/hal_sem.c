/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#include <hal_osal.h>
#include <queue.h>
#include <port_misc.h>
#include <sunxi_hal_common.h>
#include <hal_status.h>
#include <trace_event.h>

void hal_sem_init(hal_sem_t sem, unsigned int cnt)
{
	sem->ptr = xSemaphoreCreateCountingStatic(-1, cnt, &sem->entry);
	hal_assert(sem->ptr);
}

void hal_sem_deinit(hal_sem_t sem)
{
	sem->ptr = NULL;
}


hal_sem_t hal_sem_create(unsigned int cnt)
{
	hal_sem_t sem;

	sem = hal_malloc(sizeof(*sem));
	if (!sem)
		return NULL;

	hal_sem_init(sem, cnt);
	trace_event_count(EV_SEM, "", sem, ARG_INT_RENAME(sem, cnt));

	return sem;
}

int hal_sem_delete(hal_sem_t sem)
{
	hal_assert(sem != NULL);
	trace_event_count(EV_SEM, "", sem, ARG_INT_RENAME(sem, -1));
	hal_sem_deinit(sem);
	hal_free(sem);

	return HAL_OK;
}

int hal_sem_getvalue(hal_sem_t sem, int *val)
{
#define uxSemaphoreGetCountFromISR(sem)		uxQueueMessagesWaitingFromISR((QueueHandle_t)(sem))

	hal_assert(sem != NULL);
	hal_assert(val != NULL);

	if (hal_interrupt_get_nest())
		*val = uxSemaphoreGetCountFromISR(sem->ptr);
	else
		*val = uxSemaphoreGetCount(sem->ptr);

	return HAL_OK;
}

int hal_sem_post(hal_sem_t sem)
{
	BaseType_t ret;
	BaseType_t xHigherPriorityTaskWoken = pdFALSE;
#ifdef CONFIG_COMPONENTS_EVENTS
	int cnt;

	hal_sem_getvalue(sem, &cnt);
#endif
	hal_assert(sem != NULL);
	/* Give the semaphore using the FreeRTOS API. */
	if (hal_interrupt_get_nest()) {
		ret = xSemaphoreGiveFromISR(sem->ptr, &xHigherPriorityTaskWoken);
		if (ret == pdPASS)
			portEND_SWITCHING_ISR(xHigherPriorityTaskWoken);
	}
	else
		ret = xSemaphoreGive(sem->ptr);

	if (ret == pdPASS) {
#ifdef CONFIG_COMPONENTS_EVENTS
		cnt++;
		trace_event_count(EV_SEM, "", sem, ARG_INT_RENAME(sem, cnt));
#endif
		return HAL_OK;
	}

	return HAL_ERROR;
}

int hal_sem_timedwait(hal_sem_t sem, unsigned long ticks)
{
	TickType_t xDelay = (TickType_t)ticks;
	BaseType_t xHigherPriorityTaskWoken = pdFALSE;
	BaseType_t ret;
	int cnt;

	hal_assert(sem != NULL);
	trace_event_begin(EV_SEM, "wait", ARG_PTR(sem), ARG_ULONG(ticks));
	if (hal_interrupt_get_nest()) {
		ret = xSemaphoreTakeFromISR(sem->ptr, &xHigherPriorityTaskWoken);
		if (ret == pdTRUE) {
			portEND_SWITCHING_ISR(xHigherPriorityTaskWoken);
		}
	}
	else
		ret = xSemaphoreTake(sem->ptr, xDelay);

	trace_event_end(EV_SEM, "wait", RET_ARG(ret));

	if (ret != pdTRUE)
		return HAL_ERROR;

	hal_sem_getvalue(sem, &cnt);
	trace_event_count(EV_SEM, "", sem, ARG_INT_RENAME(sem, cnt));

	return HAL_OK;
}

int hal_sem_trywait(hal_sem_t sem)
{
	return hal_sem_timedwait(sem, 0);
}

int hal_sem_wait(hal_sem_t sem)
{
	return hal_sem_timedwait(sem, portMAX_DELAY);
}

int hal_sem_clear(hal_sem_t sem)
{
	hal_assert(sem != NULL);
	xQueueReset((QueueHandle_t)sem->ptr);
	return HAL_OK;
}
