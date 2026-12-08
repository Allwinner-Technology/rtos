/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef __MSGBOX_SUN20IW2_H
#define __MSGBOX_SUN20IW2_H

#define MSGBOX_ARM		0
#define MSGBOX_ARM_BASE		0x40020800

#define MSGBOX_DSP		1
#define MSGBOX_DSP_BASE		0x40022000

#define MSGBOX_RISCV		2
#define MSGBOX_RISCV_BASE	0x4002b000

/* cpus does not exist, this configuration is to solve compilation errors */
#define MSGBOX_CPUS		-1
#define MSGBOX_CPUS_BASE	-1

#define RST_MSGBOX_TYPE		HAL_SUNXI_RESET
#define CLK_MSGBOX_TYPE		HAL_SUNXI_CCU

#if defined(CONFIG_ARCH_ARM_CORTEX_M33)
#define THIS_MSGBOX_USE		MSGBOX_ARM
#define IRQ_MSGBOX		2
#define RST_MSGBOX		RST_CPU_MSGBOX
#define CLK_MSGBOX		CLK_CPU_MSGBOX

#elif defined(CONFIG_ARCH_RISCV_C906)
#define THIS_MSGBOX_USE		MSGBOX_RISCV
#define IRQ_MSGBOX		121
#define RST_MSGBOX		RST_RISCV_MSGBOX
#define CLK_MSGBOX		CLK_RISCV_MSGBOX

#elif defined(CONFIG_ARCH_DSP)
#define THIS_MSGBOX_USE		MSGBOX_DSP
#define IRQ_MSGBOX		3
#define RST_MSGBOX		RST_DSP_MSGBOX
#define CLK_MSGBOX		CLK_DSP_MSGBOX
#endif

#endif /* __MSGBOX_SUN20IW2_H */
