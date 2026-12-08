/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#include <hal/sunxi_hal_common.h>

#include "amp_ts_core.h"

#define __iomem

static uint64_t arm_arch_counter_read(const amp_counter_t *counter)
{
	uint32_t low, high;
	unsigned long high_addr, low_addr;

	low_addr = ((unsigned long)counter->reg_base_addr) + 0x8;
	high_addr = low_addr + 4;

	do {
		high = readl((void __iomem *)high_addr);
		low = readl((void __iomem *)low_addr);
	} while (high != readl((void __iomem *)high_addr));

	return ((uint64_t)high) << 32 | low;
}

static int arm_arch_counter_init(amp_counter_t *counter)
{
	return 0;
}

amp_counter_ops_t g_arm_arch_counter_ops = {
	.init = arm_arch_counter_init,
	.read_counter = arm_arch_counter_read,
};
