/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __TMR_SUN20IW1_H__
#define __TMR_SUN20IW1_H__

#include <hal_clk.h>

#define SUNXI_TMR_PBASE 0x02050000

#if defined(CONFIG_ARCH_SUN8IW20) /* ARM */
#define SUNXI_GIC_START 32
#elif defined(CONFIG_ARCH_SUN20IW1) /* RISC-V */
#define SUNXI_GIC_START 16
#endif

#define SUNXI_IRQ_TMR(id) (SUNXI_GIC_START + 59 + (id))

#define SUNXI_AVS_CLK_TYPE HAL_SUNXI_CCU
#define SUNXI_AVS_CLK   CLK_AVS

#define SUNXI_SYS_HTIMER_BASE	0x03008000

enum {
	SUNXI_HTIMER_0 = 0,
	SUNXI_HTIMER_1,
	HTIMER_MAX_NUM
};
#define SUNXI_HTIMER_BASE(id) (SUNXI_SYS_HTIMER_BASE)
#define HTIMER_CTL_REG_OFFSET(id)	(0x20 * (id) + 0x20)
#define HTIMER_INTVAL_LO_REG_OFFSET(id)	(0x20 * (id) + 0x24)
#define HTIMER_INTVAL_HI_REG_OFFSET(id)	(0x20 * (id) + 0x28)
#define HTIMER_CNTVAL_LO_REG_OFFSET(id)	(0x20 * (id) + 0x2c)
#define HTIMER_CNTVAL_HI_REG_OFFSET(id)	(0x20 * (id) + 0x30)
#define PENDING_BIT(id)	BIT(id)
#define HTIMER_IRQ_EN(id)	BIT(id)

#define SUNXI_IRQ_HSTIMER0	71
#define SUNXI_IRQ_HSTIMER1	72

#define TIMER0_PARAMS \
{	.id = 0, \
	.reg_base = SUNXI_SYS_HTIMER_BASE, \
	.irq_num = SUNXI_IRQ_HSTIMER0, \
	.clk_type = HAL_SUNXI_CCU, .clk_id = CLK_BUS_HSTIMER, \
	.bus_type = HAL_SUNXI_CCU, .bus_id = CLK_BUS_HSTIMER, \
	.reset_type = HAL_SUNXI_RESET, .reset_id = RST_BUS_HSTIMER, \
}

#define TIMER1_PARAMS \
{	.id = 1, \
	.reg_base = SUNXI_SYS_HTIMER_BASE, \
	.irq_num = SUNXI_IRQ_HSTIMER1, \
	.clk_type = HAL_SUNXI_CCU, .clk_id = CLK_BUS_HSTIMER, \
	.bus_type = HAL_SUNXI_CCU, .bus_id = CLK_BUS_HSTIMER, \
	.reset_type = HAL_SUNXI_RESET, .reset_id = RST_BUS_HSTIMER, \
}
#endif /*__TWI_SUN8IW19_H__  */
