/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _SUNXI_HAL_WATCHDOG_H_
#define _SUNXI_HAL_WATCHDOG_H_

#include "sunxi_hal_common.h"

void hal_watchdog_disable(void);
void hal_watchdog_reset(int timeout);
void hal_watchdog_restart(void);
void hal_watchdog_info(void);
void hal_watchdog_init(void);
void hal_watchdog_stop(int timeout);
void hal_watchdog_start(int timeout);
void hal_watchdog_feed(void);
int hal_watchdog_suspend(int timeout);
int hal_watchdog_resume(int timeout);
int hal_watchdog_is_running(void);
int hal_watchdog_is_enable(void);
#endif /* _SUNXI_HAL_WATCHDOG_H_ */
