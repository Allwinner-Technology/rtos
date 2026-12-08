/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef __MSGBOX_SUN60IW1_H
#define __MSGBOX_SUN60IW1_H

#define MSGBOX_ARM		0
#define MSGBOX_ARM_BASE		0x03004000

#define MSGBOX_CPUS		1
#define MSGBOX_CPUS_BASE	0x07094000

#define MSGBOX_DSP		2
#define MSGBOX_DSP_BASE		0x07320000

#define MSGBOX_RISCV		3
#define MSGBOX_RISCV_BASE	0x07136000

#if defined(CONFIG_ARCH_DSP)
/* @TODO:change RST_MSGBOX_TYPE CLK_MSGBOX_TYPE RST_MSGBOX CLK_MSGBOX atfer clock adaptation complete */
#define RST_MSGBOX_TYPE		0
#define CLK_MSGBOX_TYPE		0
#define THIS_MSGBOX_USE		MSGBOX_DSP
#define IRQ_MSGBOX		3
#define RST_MSGBOX		0
#define CLK_MSGBOX		0
#endif

#if defined(CONFIG_ARCH_RISCV)
/* @TODO:change RST_MSGBOX_TYPE CLK_MSGBOX_TYPE RST_MSGBOX CLK_MSGBOX atfer clock adaptation complete */
#define RST_MSGBOX_TYPE		0
#define CLK_MSGBOX_TYPE		0
#define THIS_MSGBOX_USE		MSGBOX_RISCV
#define IRQ_MSGBOX		MAKE_IRQn(17, 0)
#define RST_MSGBOX		0
#define CLK_MSGBOX		0
#endif
#endif /* __MSGBOX_SUN60IW1_H */
