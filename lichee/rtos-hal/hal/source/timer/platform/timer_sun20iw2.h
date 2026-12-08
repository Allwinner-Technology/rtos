/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __TMR_SUN20IW2_H__
#define __TMR_SUN20IW2_H__

#include <hal_clk.h>

#define TIMER_APB1_CLK CLK_HOSC
#define TIMER_APB_CLK_TYPE HAL_SUNXI_AON_CCU

#define SUNXI_TMR_PBASE 0x40043000
#if defined(CONFIG_ARCH_RISCV_C906)

#define SUNXI_IRQ_TMR(id) (36 + (id))
#define SUNXI_IRQ_WUPTMR(id) (44 + (id))

#elif defined(CONFIG_ARCH_DSP)

#define SUNXI_IRQ_TMR(id)\
({int irq;\
if (id == 0 || id == 1)\
irq = (15 + (id));\
else if (id == 2 || id == 3)\
irq  = (RINTC_IRQ_MASK | (21 + (id)));\
else if (id == 4)\
irq = (13 + (id));\
irq;\
})
#define SUNXI_IRQ_WUPTMR(id) (RINTC_IRQ_MASK | (29 + (id)))

#else

#define SUNXI_IRQ_TMR(id) (20 + (id))
#define SUNXI_IRQ_WUPTMR(id) (28 + (id))

#endif

#define SUNXI_WUPTMR_PBASE 0x4004CC00

#endif /*__TWI_SUN20IW2_H__  */
