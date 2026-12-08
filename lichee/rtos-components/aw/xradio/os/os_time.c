/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#include "FreeRTOS.h"
#include "task.h"
#include "kernel/os/os_time.h"
#include "sunxi_hal_trng.h"

uint32_t XR_OS_TickRateHz = CONFIG_HZ;

XR_OS_Time_t XR_OS_GetTicks(void)
{
	return (XR_OS_Time_t)xTaskGetTickCount();
}

XR_OS_Time_t XR_OS_GetTime(void)
{
	return (XR_OS_Time_t)(xTaskGetTickCount() / XR_OS_HZ);
}

void XR_OS_MSleep(XR_OS_Time_t msec)
{
	vTaskDelay((TickType_t)XR_OS_MSecsToTicks(msec));
}

int rand(void);
uint32_t XR_OS_Rand32(void)
{
	return (uint32_t)((rand() & 0xffffff) | (XR_OS_GetTicks() << 24));
}

#ifdef CONFIG_DRIVERS_TRNG
uint32_t XR_OS_Rand32_Trng(void)
{
	uint32_t random[4] = { 0 };
	HAL_TRNG_Extract(0, random);
	return random[0];
}
#endif /* CONFIG_DRIVERS_TRNG */
