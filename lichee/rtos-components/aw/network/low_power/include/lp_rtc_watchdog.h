/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef __LP_RTC_WDT_H__
#define __LP_RTC_WDT_H__

#define LP_RTC_WATCHDOG_LP_MAX_TIME   (480) //最长500s，预留20s空挡

#define rtc_pr_info(fmt, ...) printf("[lp_rtc]:%s[%d]--" fmt, __func__, __LINE__, ##__VA_ARGS__)

//初始化和反初始化函数
int lp_rtc_wdt_init();
int lp_rtc_wdt_deinit();
//是否开启休眠看门狗（默认开启），如果开启，则休眠不按时唤醒会触发看门狗重启
int lp_rtc_wdt_standy_enable(int en);
//看门狗操作函数
int lp_rtc_wdt_start_timeout(unsigned int time_out_s);
int lp_rtc_wdt_stop();
int lp_rtc_wdt_feed();
int lp_rtc_wdt_reboot();

#endif
