/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#include <kernel/os/os_time.h>
#include <kernel/os/os_timer.h>
#include "kernel/os/os_debug.h"
#include <stdbool.h>
#include <stdio.h>
#include <FreeRTOS.h>
#include <timers.h>
#include <kernel/os/os_util.h>

/* TODO: what block time should be used ? */
#define XR_OS_TIMER_WAIT_FOREVER	portMAX_DELAY
#define XR_OS_TIMER_WAIT_NONE		0

#define XR_OS_TIMER_USE_FREERTOS_ORIG_CALLBACK	1

#if XR_OS_TIMER_USE_FREERTOS_ORIG_CALLBACK

/* Timer private data definition */
typedef struct XR_OS_TimerPriv {
    TimerHandle_t       handle;   /* Timer handle */
    XR_OS_TimerCallback_t  callback; /* Timer expire callback function */
    void               *argument; /* Argument of timer expire callback function */
} XR_OS_TimerPriv_t;

static void XR_OS_TimerPrivCallback(TimerHandle_t xTimer)
{
	XR_OS_TimerPriv_t *priv;

	priv = pvTimerGetTimerID(xTimer);
	if (priv && priv->callback) {
		priv->callback(priv->argument);
	} else {
		XR_OS_WRN("Invalid timer callback\n");
	}
}

XR_OS_Status XR_OS_TimerCreate(XR_OS_Timer_t *timer, XR_OS_TimerType type,
                               XR_OS_TimerCallback_t cb, void *arg, uint32_t periodMS)
{
	XR_OS_TimerPriv_t *priv;

	XR_OS_HANDLE_ASSERT(!XR_OS_TimerIsValid(timer), timer->handle);

	priv = XR_OS_Malloc(sizeof(XR_OS_TimerPriv_t));
	if (priv == NULL) {
		return XR_OS_E_NOMEM;
	}

	priv->callback = cb;
	priv->argument = arg;
	priv->handle = xTimerCreate("",
	                            XR_OS_MSecsToTicks(periodMS),
	                            type == XR_OS_TIMER_PERIODIC ? pdTRUE : pdFALSE,
	                            priv,
	                            XR_OS_TimerPrivCallback);
	if (priv->handle == NULL) {
		XR_OS_ERR("err %"XR_OS_HANDLE_F"\n", priv->handle);
		XR_OS_Free(priv);
		return XR_OS_FAIL;
	}
	timer->handle = priv;

	return XR_OS_OK;
}

static __inline TimerHandle_t XR_OS_TimerGetKernelHandle(XR_OS_Timer_t *timer)
{
	XR_OS_TimerPriv_t *priv = timer->handle;
	return priv->handle;
}

#else /* XR_OS_TIMER_USE_FREERTOS_ORIG_CALLBACK */

XR_OS_Status XR_OS_TimerCreate(XR_OS_Timer_t *timer, XR_OS_TimerType type,
                               XR_OS_TimerCallback_t cb, void *arg, uint32_t periodMS)
{
	XR_OS_HANDLE_ASSERT(!XR_OS_TimerIsValid(timer), timer->handle);

	timer->handle = xTimerCreate("",
	                             XR_OS_MSecsToTicks(periodMS),
	                             type == XR_OS_TIMER_PERIODIC ? pdTRUE : pdFALSE,
	                             arg,
	                             cb);
	if (timer->handle == NULL) {
		XR_OS_ERR("err %"XR_OS_HANDLE_F"\n", timer->handle);
		return XR_OS_FAIL;
	}
	return XR_OS_OK;
}

static __inline TimerHandle_t XR_OS_TimerGetKernelHandle(XR_OS_Timer_t *timer)
{
	return timer->handle;
}

#endif /* XR_OS_TIMER_USE_FREERTOS_ORIG_CALLBACK */

XR_OS_Status XR_OS_TimerDelete(XR_OS_Timer_t *timer)
{
	TimerHandle_t handle;
	BaseType_t ret;

	XR_OS_HANDLE_ASSERT(XR_OS_TimerIsValid(timer), timer->handle);

	handle = XR_OS_TimerGetKernelHandle(timer);
	ret = xTimerDelete(handle, XR_OS_TIMER_WAIT_FOREVER);
	if (ret != pdPASS) {
		XR_OS_ERR("err %"XR_OS_BASETYPE_F"\n", ret);
		return XR_OS_FAIL;
	}

#if XR_OS_TIMER_USE_FREERTOS_ORIG_CALLBACK
	XR_OS_TimerPriv_t *priv = timer->handle;
#endif
	XR_OS_TimerSetInvalid(timer);
#if XR_OS_TIMER_USE_FREERTOS_ORIG_CALLBACK
	XR_OS_Free(priv);
#endif
	return XR_OS_OK;
}

XR_OS_Status XR_OS_TimerStart(XR_OS_Timer_t *timer)
{
	TimerHandle_t handle;
	BaseType_t ret;
	BaseType_t taskWoken;

	XR_OS_HANDLE_ASSERT(XR_OS_TimerIsValid(timer), timer->handle);

	handle = XR_OS_TimerGetKernelHandle(timer);

	if (XR_OS_IsISRContext()) {
		taskWoken = pdFALSE;
		ret = xTimerStartFromISR(handle, &taskWoken);
		if (ret != pdPASS) {
			XR_OS_ERR("err %"XR_OS_BASETYPE_F"\n", ret);
			return XR_OS_FAIL;
		}
		portEND_SWITCHING_ISR(taskWoken);
	} else {
		ret = xTimerStart(handle, XR_OS_TIMER_WAIT_NONE);
		if (ret != pdPASS) {
			XR_OS_ERR("err %"XR_OS_BASETYPE_F"\n", ret);
			return XR_OS_FAIL;
		}
	}

	return XR_OS_OK;
}

XR_OS_Status XR_OS_TimerChangePeriod(XR_OS_Timer_t *timer, XR_OS_Time_t periodMS)
{
	TimerHandle_t handle;
	BaseType_t ret;
	BaseType_t taskWoken;

	XR_OS_HANDLE_ASSERT(XR_OS_TimerIsValid(timer), timer->handle);

	handle = XR_OS_TimerGetKernelHandle(timer);

	if (XR_OS_IsISRContext()) {
		taskWoken = pdFALSE;
		ret = xTimerChangePeriodFromISR(handle, periodMS, &taskWoken);
		if (ret != pdPASS) {
			XR_OS_ERR("err %"XR_OS_BASETYPE_F"\n", ret);
			return XR_OS_FAIL;
		}
		portEND_SWITCHING_ISR(taskWoken);
	} else {
		ret = xTimerChangePeriod(handle, periodMS, XR_OS_TIMER_WAIT_NONE);
		if (ret != pdPASS) {
			XR_OS_ERR("err %"XR_OS_BASETYPE_F"\n", ret);
			return XR_OS_FAIL;
		}
	}

	return XR_OS_OK;
}

XR_OS_Status XR_OS_TimerStop(XR_OS_Timer_t *timer)
{
	TimerHandle_t handle;
	BaseType_t ret;
	BaseType_t taskWoken;

	XR_OS_HANDLE_ASSERT(XR_OS_TimerIsValid(timer), timer->handle);

	handle = XR_OS_TimerGetKernelHandle(timer);

	if (XR_OS_IsISRContext()) {
		taskWoken = pdFALSE;
		ret = xTimerStopFromISR(handle, &taskWoken);
		if (ret != pdPASS) {
			XR_OS_ERR("err %"XR_OS_BASETYPE_F"\n", ret);
			return XR_OS_FAIL;
		}
		portEND_SWITCHING_ISR(taskWoken);
	} else {
		ret = xTimerStop(handle, XR_OS_TIMER_WAIT_FOREVER);
		if (ret != pdPASS) {
			XR_OS_ERR("err %"XR_OS_BASETYPE_F"\n", ret);
			return XR_OS_FAIL;
		}
	}

	return XR_OS_OK;
}

int XR_OS_TimerIsActive(XR_OS_Timer_t *timer)
{
	TimerHandle_t handle;

	if (!XR_OS_TimerIsValid(timer)) {
		return 0;
	}

	handle = XR_OS_TimerGetKernelHandle(timer);

	return (xTimerIsTimerActive(handle) != pdFALSE);
}
