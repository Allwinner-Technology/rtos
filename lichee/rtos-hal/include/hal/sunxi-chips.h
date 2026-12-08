/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __SUNXI_CHIPS_H__
#define __SUNXI_CHIPS_H__

#define SUNXI_CHIP_ALTER_VERSION_DEFAULT	0
#define SUNXI_CHIP_ALTER_VERSION_V821   	1
#define SUNXI_CHIP_ALTER_VERSION_V821B  	2

#ifdef CONFIG_SUNXI_CHIPS

#ifdef CONFIG_CHIP_V821
#define sunxi_chip_alter_version() SUNXI_CHIP_ALTER_VERSION_V821
#elif defined(CONFIG_CHIP_V821B)
#define sunxi_chip_alter_version() SUNXI_CHIP_ALTER_VERSION_V821B
#else
int sunxi_chip_alter_version(void);
#endif

#else

__attribute__((weak)) int sunxi_chip_alter_version(void) { return SUNXI_CHIP_ALTER_VERSION_DEFAULT; }

#endif  /* CONFIG_AW_CHIPS */

#endif  /* __SUNXI_CHIPS_H__ */

