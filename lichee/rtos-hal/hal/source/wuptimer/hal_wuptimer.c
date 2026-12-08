/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#include <stdlib.h>
#include <sunxi_hal_prcm.h>
#include <hal_clk.h>
#include <hal_interrupt.h>
#include <sunxi_hal_wuptimer.h>

static wuptimer_callback_t wuptimer_cb = NULL;

static hal_irqreturn_t hal_wuptimer_irq(void *dev_id)
{
	uint32_t val;

	if (hal_readl(WUP_TMR_VAL_REG) & WUP_TMR_IRQ_PEND_MASK) {
		val = hal_readl(WUP_TMR_VAL_REG);
		val |= WUP_TMR_IRQ_PEND_MASK;
		hal_writel(val, WUP_TMR_VAL_REG);
		while ((hal_readl(WUP_TMR_VAL_REG) & WUP_TMR_IRQ_PEND_MASK));
	}

	if (wuptimer_cb) {
		wuptimer_cb();
	}
	return HAL_IRQ_OK;
}

void hal_wuptimer_init(void)
{
	HAL_PRCM_SetResetMod(PRCM_RESET_RTC_TIMER, 1);
	hal_request_irq(SUXNI_IRQ_WUPTIMER, hal_wuptimer_irq, "", NULL);
	hal_enable_irq(SUXNI_IRQ_WUPTIMER);
	wuptimer_cb = NULL;
}

void hal_wuptimer_deinit(void)
{
	wuptimer_cb = NULL;
	hal_disable_irq(SUXNI_IRQ_WUPTIMER);
	hal_free_irq(SUXNI_IRQ_WUPTIMER);
	HAL_PRCM_SetResetMod(PRCM_RESET_RTC_TIMER, 0);
}

int hal_wuptimer_register_callback(wuptimer_callback_t callback)
{
	if (callback == NULL) {
		return -1;
	}
	wuptimer_cb = callback;
	return 0;
}

void hal_wuptimer_set_interval(uint32_t intv)
{
	uint32_t val;

	val = hal_readl(WUP_TMR_VAL_REG);
	val &= ~WUP_TMR_INTV_VALUE_MASK;
	val |= (intv & WUP_TMR_INTV_VALUE_MASK);
	hal_writel(val, WUP_TMR_VAL_REG);
	while ((hal_readl(WUP_TMR_VAL_REG) & WUP_TMR_INTV_VALUE_MASK) != (intv & WUP_TMR_INTV_VALUE_MASK));
}

void hal_wuptimer_enable(uint32_t en)
{
	uint32_t val;

	if (en) {
		val = hal_readl(WUP_TMR_CTRL_REG);
		val |= WUP_TMR_EN_MASK;
		hal_writel(val, WUP_TMR_CTRL_REG);
		while (!(hal_readl(WUP_TMR_CTRL_REG) & WUP_TMR_EN_MASK));
	} else {
		val = hal_readl(WUP_TMR_CTRL_REG);
		val &= ~WUP_TMR_EN_MASK;
		hal_writel(val, WUP_TMR_CTRL_REG);
		while (hal_readl(WUP_TMR_CTRL_REG) & WUP_TMR_EN_MASK);
	}
}

