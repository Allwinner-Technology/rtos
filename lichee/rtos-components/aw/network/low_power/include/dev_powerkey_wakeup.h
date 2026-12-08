/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef __DEV_POWERKEY_WAKEUP_H__
#define __DEV_POWERKEY_WAKEUP_H__

int hal_powerkey_wakeup_init(void);
int hal_powerkey_wakeup_deinit(void);
//开关接口，调用可以关闭或者开启关机休眠时候是否需要唤醒
int hal_powerkey_wakeup_poweroff_wakeup(int en);
int hal_powerkey_wakeup_standy_set_wakeup(int en);

#endif