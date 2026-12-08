/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef _E907_PLATFORM_SUN300IW1_H_
#define _E907_PLATFORM_SUN300IW1_H_

#define PLAT_ARCH_COUNTER_CLK_FREQ 40000000

#define PLAT_TCIP_BASE_ADDR 0x30000000
#define PLAT_CLINT_BASE_ADDR (PLAT_TCIP_BASE_ADDR)
#define PLAT_CLIC_BASE_ADDR (PLAT_TCIP_BASE_ADDR + 0x800000)

//This 208 value is read from the CPU register
#define PLAT_CLIC_IRQ_CNT 208

#if !defined(_ASMLANGUAGE) && !defined(__ASSEMBLER__)
#define PLAT_IRQ_CONTROLLER_CNT 1

#define PLAT_ROOT_IC_REG_BASE_ADDR PLAT_CLIC_BASE_ADDR
#define PLAT_ROOT_IC_IRQ_CNT PLAT_CLIC_IRQ_CNT

extern const char *irq_major_string[];
extern const char *irq_group_string[];
#endif

#endif

