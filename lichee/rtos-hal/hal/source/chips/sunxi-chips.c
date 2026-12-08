/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#include <sunxi-chips.h>
#include <sunxi_hal_common.h>

#if !defined(CONFIG_CHIP_V821) && !defined(CONFIG_CHIP_V821B)
int sunxi_chip_alter_version(void)
{
#ifdef CONFIG_ARCH_SUN300IW1
	#define PRCM_ROM_REG		(0x4A000040)
	unsigned int val;
	static int ver = -1;

	if (ver == -1) {
		val = readl(PRCM_ROM_REG);
		ver = ((val == 0x2) ? SUNXI_CHIP_ALTER_VERSION_V821 : SUNXI_CHIP_ALTER_VERSION_V821B);
	}

	return ver;
#else
	return SUNXI_CHIP_ALTER_VERSION_DEFAULT;
#endif
}
#endif

