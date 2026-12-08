/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef __HAL_TIMER_H__
#define __HAL_TIMER_H__

#include <stdint.h>
#include <stdio.h>
#include <interrupt.h>
#include <timer/platform_timer.h>

#ifdef __cplusplus
	extern "C" {
#endif

/** This enum defines the return type of timer API. */
typedef enum {
    HAL_TIMER_STATUS_ERROR             = -1,
    HAL_TIMER_STATUS_OK                = 0
} hal_timer_status_t;

typedef enum
{
    SUNXI_TMR0 = 0,
    SUNXI_TMR1,
    SUNXI_TMR2,
    SUNXI_TMR3,
    SUNXI_TMR4,
    SUNXI_TMR_NUM,
}  hal_timer_id_t;

typedef void (*timer_callback)(void *param);

void hal_timer_init(hal_timer_id_t timer);
void hal_timer_uninit(hal_timer_id_t timer);
void hal_timer_stop(hal_timer_id_t timer);
void hal_timer_start(hal_timer_id_t timer, bool periodic);
hal_timer_status_t hal_timer_set_oneshot(hal_timer_id_t timer, uint32_t delay_us, timer_callback callback, void *callback_param);
hal_timer_status_t hal_timer_set_periodic(hal_timer_id_t timer, uint32_t delay_us, timer_callback callback, void *callback_param);

void hal_wuptimer_init(hal_timer_id_t timer);
void hal_wuptimer_uninit(hal_timer_id_t timer);
void hal_wuptimer_stop(hal_timer_id_t timer);
void hal_wuptimer_start(hal_timer_id_t timer, bool periodic);
hal_timer_status_t hal_wuptimer_set_oneshot(hal_timer_id_t timer, uint32_t delay_us, timer_callback callback, void *callback_param);
hal_timer_status_t hal_wuptimer_set_periodic(hal_timer_id_t timer, uint32_t delay_us, timer_callback callback, void *callback_param);

#ifdef __cplusplus
}
#endif

#endif
