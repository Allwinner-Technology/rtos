/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef __MSGBOX_SUN20IW3_H
#define __MSGBOX_SUN20IW3_H

#define MSGBOX_ARM		0
#define MSGBOX_ARM_BASE		0x03003000

#define MSGBOX_RISCV		1
#define MSGBOX_RISCV_BASE	0x06020000

/* dsp and cpus does not exist, this configuration is to solve compilation errors */
#define MSGBOX_DSP		-1
#define MSGBOX_DSP_BASE		-1
#define MSGBOX_CPUS		-2
#define MSGBOX_CPUS_BASE	-1

#define RST_MSGBOX_TYPE		HAL_SUNXI_RESET
#define CLK_MSGBOX_TYPE		HAL_SUNXI_CCU

#define THIS_MSGBOX_USE		MSGBOX_RISCV
#define IRQ_MSGBOX		144
#define RST_MSGBOX		0	/* in v853, we don't need rst clk */
#define CLK_MSGBOX		HAL_CLK_PERIPH_MSGBOX1

#endif /* __MSGBOX_SUN8IW21_H */
