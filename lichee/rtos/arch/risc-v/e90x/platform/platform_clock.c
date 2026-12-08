/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#include "platform_clock.h"

__attribute__((weak)) int plat_arch_timer_clock_init(void)
{
	return 0;
}