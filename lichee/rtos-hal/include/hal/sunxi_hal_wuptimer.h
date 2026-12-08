/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef _SUNXI_HAL_WUPTIMER_H
#define _SUNXI_HAL_WUPTIMER_H

#include <sunxi_hal_common.h>
#include <wuptimer/platform_wuptimer.h>

typedef int (*wuptimer_callback_t)(void);

void hal_wuptimer_init(void);
void hal_wuptimer_deinit(void);
int hal_wuptimer_register_callback(wuptimer_callback_t callback);
void hal_wuptimer_set_interval(uint32_t intv);
void hal_wuptimer_enable(uint32_t en);

#endif /* _SUNXI_HAL_WUPTIMER_H */

