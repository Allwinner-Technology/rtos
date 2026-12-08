/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef _SUNXI_HAL_RTC_WDG_H
#define _SUNXI_HAL_RTC_WDG_H

#include <sunxi_hal_common.h>
#include <rtc_watchdog/platform_rtc_watchdog.h>

void hal_rtc_watchdog_init(void);
void hal_rtc_watchdog_deinit(void);
int hal_rtc_watchdog_register_callback(rtc_wdg_callback_t callback);
void hal_rtc_watchdog_sel_clk(RTC_WDG_Clk_t clk);
void hal_rtc_watchdog_set_mode(RTC_WDG_Mode_t mode);
void hal_rtc_watchdog_set_period(uint32_t period);
void hal_rtc_watchdog_start(void);
void hal_rtc_watchdog_stop(void);
void hal_rtc_watchdog_feed(void);
void hal_rtc_watchdog_reboot(void);

#endif /* _SUNXI_HAL_RTC_WDG_H */

