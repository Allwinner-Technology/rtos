/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef _DEV_WUIO_MANAGER_H_
#define _DEV_WUIO_MANAGER_H_

#ifdef CONFIG_DRIVERS_WUPIO
#include <sunxi_hal_wupio.h>
#endif

int hal_wuio_manager(wupio_pin_t wuio_num, int en, wupio_callback_t cb, int sys_mode, wupio_mode_t wuio_mode);

#endif