/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef __DEV_PIR_H__
#define __DEV_PIR_H__

int hal_pir_init(void);
int hal_pir_deinit(void);
int hal_pir_power_en(int en);
int hal_pir_get_status(int *status);

//开关接口，调用可以关闭或者开启关机休眠时候是否需要唤醒
int hal_pir_poweroff_wakeup(int en);
int hal_pir_standy_set_wakeup(int en, unsigned int  suppend_ms); //enable是开关， suppend_ms 屏蔽唤醒大核一段时间,从接口调用开始计时

#endif
