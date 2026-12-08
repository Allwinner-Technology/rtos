/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef _E906_PLATFORM_SUN55IW3_H_
#define _E906_PLATFORM_SUN55IW3_H_

#define PLAT_ARCH_COUNTER_CLK_FREQ 24000000

#define PLAT_TCIP_BASE_ADDR 0xE0000000
#define PLAT_CLINT_BASE_ADDR (PLAT_TCIP_BASE_ADDR)
#define PLAT_CLIC_BASE_ADDR (PLAT_TCIP_BASE_ADDR + 0x800000)

#define PLAT_CLIC_IRQ_CNT 144


#if !defined(_ASMLANGUAGE) && !defined(__ASSEMBLER__)
#define PLAT_IRQ_CONTROLLER_CNT 20

#define PLAT_ROOT_IC_REG_BASE_ADDR PLAT_CLIC_BASE_ADDR
#define PLAT_ROOT_IC_IRQ_CNT PLAT_CLIC_IRQ_CNT

#define PLAT_HAS_NON_ROOT_IC

#define PLAT_NON_ROOT_IC_IS_AW_INTC

#ifdef PLAT_HAS_NON_ROOT_IC
#define PLAT_NON_ROOT_IC_REG_BASE_ADDR 0x070210C0

#ifdef PLAT_NON_ROOT_IC_IS_AW_INTC
#define PLAT_NON_ROOT_IC_IRQ_CNT 8
#define PLAT_NON_ROOT_IC_OPS (g_aw_intc_ops)
#endif

#define PLAT_NON_ROOT_IC_START_IRQ_ID 90
#endif

extern const char *irq_major_string[];
extern const char *irq_group_string[];
#endif

#endif

