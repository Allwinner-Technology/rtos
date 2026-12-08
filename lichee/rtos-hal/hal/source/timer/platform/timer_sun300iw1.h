/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __TMR_SUN300IW1_H__
#define __TMR_SUN300IW1_H__

#include <hal_clk.h>
#include <hal_reset.h>
#include <sunxi_hal_common.h>

#define TIMER_CLK_CTRL_T

#define TIMER_APB1_CLK CLK_AON_HOSC_FAKE_MUX
#define TIMER_APB_CLK_TYPE HAL_SUNXI_AON_CCU

#define TIMER_CLK_ID CLK_TIMER
#define TIMER_APP_CLK_TYPE HAL_SUNXI_CCU

#define TIMER_RESET_ID RST_BUS_TIMER
#define TIMER_APP_RESET_TYPE HAL_SUNXI_RESET

#define HTIMER_APB_CLK CLK_AON_HOSC_FAKE_MUX
#define HTIMER_APB_CLK_TYPE HAL_SUNXI_AON_CCU

#define CCU_APP_TIMER (SUN300IW1_APP_CCU_BASE + 0x0080)

#define SUNXI_TMR_PBASE 0x42050000

#define SUNXI_IRQ_TMR(id) MAKE_IRQn((75 + (id)), 0)

#define SUNXI_SYS_HTIMER_BASE	0x43008000

#ifdef CONFIG_HTIMER_CLK_SOURCE_BY_TIMER
#ifdef CONFIG_HTIMER_CLK_192MHZ
#define HTIMER_CLK_DIV		(0)
#define HTIMER_CLK_BASE_VALUE	(196)
#define HTIMER_CLK_FREQ		(196000000)
#elif CONFIG_HTIMER_CLK_96MHZ
#define HTIMER_CLK_DIV		(1)
#define HTIMER_CLK_BASE_VALUE	(96)
#define HTIMER_CLK_FREQ		(96000000)
#elif CONFIG_HTIMER_CLK_64MHZ
#define HTIMER_CLK_DIV		(2)
#define HTIMER_CLK_BASE_VALUE	(64)
#define HTIMER_CLK_FREQ		(64000000)
#elif CONFIG_HTIMER_CLK_48MHZ
#define HTIMER_CLK_DIV		(4)
#define HTIMER_CLK_BASE_VALUE	(48)
#define HTIMER_CLK_FREQ		(48000000)
#endif
#else
#define HTIMER_CLK_BASE_VALUE   (192)
#define HTIMER_CLK_FREQ         (192000000)
#endif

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

#define SUNXI_IRQ_HSTIMER0	MAKE_IRQn(71, 0)
#define SUNXI_IRQ_HSTIMER1	MAKE_IRQn(72, 0)

#define TIMER0_PARAMS \
{	.id = 0, \
	.reg_base = SUNXI_SYS_HTIMER_BASE, \
	.irq_num = SUNXI_IRQ_HSTIMER0, \
	.clk_type = HAL_SUNXI_CCU, .clk_id = CLK_HSTIMER, \
	.bus_type = HAL_SUNXI_CCU, .bus_id = CLK_HSTIMER, \
	.reset_type = HAL_SUNXI_RESET, .reset_id = RST_BUS_HSTIMER, \
}

#define TIMER1_PARAMS \
{	.id = 1, \
	.reg_base = SUNXI_SYS_HTIMER_BASE, \
	.irq_num = SUNXI_IRQ_HSTIMER1, \
	.clk_type = HAL_SUNXI_CCU, .clk_id = CLK_HSTIMER, \
	.bus_type = HAL_SUNXI_CCU, .bus_id = CLK_HSTIMER, \
	.reset_type = HAL_SUNXI_RESET, .reset_id = RST_BUS_HSTIMER, \
}

#endif /* __TMR_SUN300IW1_H__ */
