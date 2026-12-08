/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#include <hal_clk.h>
#include <sunxi_hal_htimer.h>
#include "sunxi_htimer.h"

void hal_htimer_base_init(int id)
{
    int ret;

	ret = sunxi_htimer_clk_deinit(id);
	if (ret < 0) {
		return;
	}

	ret = sunxi_htimer_clk_init(id);
	if (ret < 0) {
		return;
	}
}

void hal_htimer_base_deinit(int id)
{
	sunxi_htimer_clk_deinit(id);
}

void hal_htimer_init(int id)
{
	sunxi_htimer_init(id);
}

void hal_htimer_deinit(int id)
{
	sunxi_htimer_deinit(id);
}

void hal_htimer_stop(hal_htimer_id timer)
{
    sunxi_htimer_stop(timer);
}

void hal_htimer_start(hal_htimer_id timer, bool periodic)
{
    sunxi_htimer_start(timer, periodic);
}

hal_htimer_status_t hal_htimer_set_oneshot(hal_htimer_id timer, uint32_t delay_us, timer_callback callback, void *callback_param)
{
    int ret = 0;

    ret = sunxi_htimer_set_oneshot(delay_us, timer, callback, callback_param);

    if (ret < 0)
    {
        return HAL_HTIMER_STATUS_ERROR;
    }

    return HAL_HTIMER_STATUS_OK;
}

hal_htimer_status_t hal_htimer_set_periodic(hal_htimer_id timer, uint32_t delay_us, timer_callback callback, void *callback_param)
{
    int ret = 0;

    ret = sunxi_htimer_set_periodic(delay_us, timer, callback, callback_param);

    if (ret < 0)
    {
        return HAL_HTIMER_STATUS_ERROR;
    }

    return HAL_HTIMER_STATUS_OK;
}

uint32_t hal_htimer_read_cntlow(hal_htimer_id timer)
{
	return sunxi_htimer_read_cntlow(timer);
}

uint32_t hal_htimer_read_reglow(hal_htimer_id timer)
{
	return sunxi_htimer_read_reglow(timer);
}

int hal_htimer_freq(void)
{
	return sunxi_htimer_freq();
}
