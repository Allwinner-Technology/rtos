/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef __HAL_HTIMER_H__
#define __HAL_HTIMER_H__
#include <stdint.h>
#include <stdio.h>
#include <interrupt.h>
#include <hal_clk.h>
#include <hal_reset.h>
#include <timer/platform_timer.h>

//#include <stdbool.h>



#ifdef __cplusplus
	extern "C" {
#endif
struct sunxi_timer_params {
	uint8_t id;
	unsigned long reg_base;
	int32_t irq_num;
	/* clock */
	hal_clk_type_t clk_type;
	hal_clk_id_t clk_id;
	hal_clk_type_t bus_type;
	hal_clk_id_t bus_id;
	hal_reset_type_t reset_type;
	u32 reset_id;
};

typedef enum {
	HAL_HRTIMER0,
	HAL_HRTIMER1,
	HAL_HRTIMER2,
	HAL_HRTIMER3,
	HAL_HRTIMER4,
	HAL_HRTIMER5,
	HAL_HRTIMER6,
	HAL_HRTIMER7,
	HAL_HRTIMER8,
	HAL_HRTIMER9,
	HAL_HRTIMER10,
	HAL_HRTIMER11,
	HAL_HRTIMER12,
	HAL_HRTIMER13,
	HAL_HRTIMER14,
	HAL_HRTIMER15,
	HAL_HRTIMER16,
	HAL_HRTIMER17,
	HAL_HRTIMER18,
	HAL_HRTIMER19,
	HAL_HRTIMER20,
	HAL_HRTIMER21,
	HAL_HRTIMER22,
	HAL_HRTIMER23,
	HAL_HRTIMER24,
	HAL_HRTIMER25,
	HAL_HRTIMER26,
	HAL_HRTIMER27,
	HAL_HRTIMER_NUM
}hal_htimer_id;

/** This enum defines the return type of timer API. */
typedef enum {
    HAL_HTIMER_STATUS_ERROR             = -1,
    HAL_HTIMER_STATUS_OK                = 0
} hal_htimer_status_t;

typedef void (*timer_callback)(void *param);

int hal_htimer_freq(void);
void hal_htimer_base_init(int id);
void hal_htimer_base_deinit(int id);

void hal_htimer_init(int id);
void hal_htimer_deinit(int id);

void hal_htimer_stop(hal_htimer_id timer);
void hal_htimer_start(hal_htimer_id timer, bool periodic);

uint32_t hal_htimer_read_cntlow(hal_htimer_id timer);
uint32_t hal_htimer_read_reglow(hal_htimer_id timer);

hal_htimer_status_t hal_htimer_set_oneshot(hal_htimer_id timer, uint32_t delay_us, timer_callback callback, void *callback_param);
hal_htimer_status_t hal_htimer_set_periodic(hal_htimer_id timer, uint32_t delay_us, timer_callback callback, void *callback_param);

#ifdef __cplusplus
}
#endif

#endif
