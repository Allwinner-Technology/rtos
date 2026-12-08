/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef __MSGBOX_SUN8IW20_H
#define __MSGBOX_SUN8IW20_H

#define MSGBOX_ARM		0
#define MSGBOX_ARM_BASE		0x03003000

#define MSGBOX_DSP		1
#define MSGBOX_DSP_BASE		0x01701000

#define MSGBOX_RISCV		2
#define MSGBOX_RISCV_BASE	0x0601f000

/* cpus does not exist, this configuration is to solve compilation errors */
#define MSGBOX_CPUS		-1
#define MSGBOX_CPUS_BASE	-1

#define RST_MSGBOX_TYPE		HAL_SUNXI_RESET
#define CLK_MSGBOX_TYPE		HAL_SUNXI_CCU

#if defined(CONFIG_ARCH_DSP)
#define THIS_MSGBOX_USE		MSGBOX_DSP
#define IRQ_MSGBOX		3
#define RST_MSGBOX		RST_BUS_MSGBOX1
#define CLK_MSGBOX		CLK_BUS_MSGBOX1
#elif defined(CONFIG_ARCH_RISCV)
#define THIS_MSGBOX_USE		MSGBOX_RISCV
#define IRQ_MSGBOX		144
#define RST_MSGBOX		RST_BUS_MSGBOX2
#define CLK_MSGBOX		CLK_BUS_MSGBOX2
#endif

#endif /* __MSGBOX_SUN8IW20_H */
