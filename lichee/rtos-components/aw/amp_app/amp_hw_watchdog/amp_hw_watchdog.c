/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#include <stdio.h>
#include <stdlib.h>
#include <sunxi_hal_watchdog.h>
#include <console.h>
#include <FreeRTOS.h>
#include <task.h>

#include <hal_thread.h>
#include <hal_time.h>

#define AMP_HW_WATCHDOG_FEED_THREAD_NAME "amp_hw_wdog_feed"

#if CONFIG_AMP_HW_WATCHDOG_THREAD_PRIORITY > (configMAX_PRIORITIES - 1)
#define AMP_HW_WATCHDOG_FEED_THREAD_PRIORITY (configMAX_PRIORITIES - 1)
#else
#define AMP_HW_WATCHDOG_FEED_THREAD_PRIORITY CONFIG_AMP_HW_WATCHDOG_THREAD_PRIORITY
#endif

static int g_feed_thread_running;

static void amp_hw_wdog_feed_thread(void *arg)
{
	TickType_t xLastWakeTime;
	BaseType_t xWasDelayed;
	int feed_interval_tick;

	g_feed_thread_running = 1;

	feed_interval_tick = MS_TO_OSTICK(CONFIG_AMP_HW_WATCHDOG_FEED_INTERVAL);

	printf("%s enter, feed_interval: %ums, feed_interval_tick: %d\n",
		   __func__, CONFIG_AMP_HW_WATCHDOG_FEED_INTERVAL, feed_interval_tick);

	xLastWakeTime = xTaskGetTickCount();

	// update the better timeout
	if (CONFIG_AMP_HW_WATCHDOG_TIMEOUT)
	{
		hal_watchdog_reset(CONFIG_AMP_HW_WATCHDOG_TIMEOUT);
		printf("AMP hardware watchdog's new timeout: %us\n", CONFIG_AMP_HW_WATCHDOG_TIMEOUT);
	}

	// waiting host start wdt
	while(g_feed_thread_running && !hal_watchdog_is_enable())
	{
		xWasDelayed = xTaskDelayUntil(&xLastWakeTime, (TickType_t)feed_interval_tick);
		if (xWasDelayed != pdTRUE)
		{
			printf("Thread stall when waiting remote enable AMP hardware watchdog!\n");
			xLastWakeTime = xTaskGetTickCount();
		}
	}

	// feeding
	printf("Begin to feed AMP hardware watchdog!\n");
	while(g_feed_thread_running)
	{
		hal_watchdog_feed();
		xWasDelayed = xTaskDelayUntil(&xLastWakeTime, (TickType_t)feed_interval_tick);
		if (xWasDelayed != pdTRUE)
		{
			printf("AMP hardware watchdog's feed thread stall!\n");
			xLastWakeTime = xTaskGetTickCount();
		}
	}

	g_feed_thread_running = 0;
	printf("%s exit\n", __func__);
	vTaskDelete(NULL);
}

int amp_hw_wdog_init(void)
{
	void *thread;

	if (g_feed_thread_running)
	{
		printf("AMP hardware watchdog's feed thread already created!\n");
		return -1;
	}

#ifdef CONFIG_KASAN
	thread = hal_thread_create(amp_hw_wdog_feed_thread, NULL,
							   AMP_HW_WATCHDOG_FEED_THREAD_NAME, 1024, AMP_HW_WATCHDOG_FEED_THREAD_PRIORITY);
#else
	thread = hal_thread_create(amp_hw_wdog_feed_thread, NULL,
							   AMP_HW_WATCHDOG_FEED_THREAD_NAME, 256, AMP_HW_WATCHDOG_FEED_THREAD_PRIORITY);
#endif

	if (!thread)
	{
		printf("create thread '%s' for feeding AMP hardware watchdog failed!\n", AMP_HW_WATCHDOG_FEED_THREAD_NAME);
		return -2;
	}
	hal_thread_start(thread);

	return 0;
}
