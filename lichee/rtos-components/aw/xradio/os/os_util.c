/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#include <string.h>
#include <stdlib.h>
#include "kernel/os/os_time.h"
#include "kernel/os/os_debug.h"
#include "FreeRTOS.h"

extern uint32_t hal_interrupt_get_nest(void);
/* check if in ISR context or not */
int XR_OS_IsISRContext(void)
{
	return hal_interrupt_get_nest();
}

TickType_t XR_OS_CalcWaitTicks(XR_OS_Time_t msec)
{
	TickType_t tick;

	if (msec == XR_OS_WAIT_FOREVER) {
		tick = portMAX_DELAY;
	} else if (msec != 0) {
		tick = XR_OS_MSecsToTicks(msec);
		if (tick == 0)
			tick = 1;
	} else {
		tick = 0;
	}
	return tick;
}

void *XR_OS_Malloc(size_t size)
{
	return malloc(size);
}

void XR_OS_Free(void *ptr)
{
	free(ptr);
}

void *XR_OS_Memcpy(void *dest, const void *src, size_t len)
{
	return memcpy(dest, src, len);
}

void *XR_OS_Memset(void *s, int c, size_t n)
{
	return memset(s, c, n);
}

int XR_OS_Memcmp(const void *mem1, const void *mem2, size_t len)
{
	return memcmp(mem1, mem2, len);
}

void *XR_OS_Memmove(void *dest, const void *src, size_t len)
{
	return memmove(dest, src, len);
}
