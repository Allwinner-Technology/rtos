/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef __MSGBOX_SUN300IW1_H
#define __MSGBOX_SUN300IW1_H

#define MSGBOX_RISCV		(0)
#define MSGBOX_RISCV_BASE	(0x43033000)

#define MSGBOX_ARM			(1)
#define MSGBOX_ARM_BASE		(0x49102000)

#define MSGBOX_CPUS			(-1)
#define MSGBOX_CPUS_BASE	(-1)

#define MSGBOX_DSP			(-2)
#define MSGBOX_DSP_BASE		(-1)

#define RST_MSGBOX_TYPE		(HAL_SUNXI_RESET)
#define CLK_MSGBOX_TYPE		(HAL_SUNXI_CCU)

#define THIS_MSGBOX_USE		(MSGBOX_RISCV)
#define IRQ_MSGBOX			(MAKE_IRQn(144U, 0))
#define RST_MSGBOX			(RST_BUS_RV_MSGBOX)
#define CLK_MSGBOX			(CLK_RV_MSGBOX)

#endif /* __MSGBOX_SUN300IW1_H */

