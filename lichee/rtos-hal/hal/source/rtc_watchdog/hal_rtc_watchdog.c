/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#include <stdio.h>
#include <hal_reset.h>
#include <hal_log.h>
#include <hal_prcm.h>
#include "sunxi_hal_common.h"
#include "platform_rtc_watchdog.h"
#include "hal_interrupt.h"
#include <irq_core.h>

static rtc_wdg_callback_t rtc_wdg_cb = NULL;

static hal_irqreturn_t hal_rtc_wdg_irq(void *dev_id)
{
	if (hal_readl(RTC_WDG_IRQ_STA_REG) & RTC_WDG_IRQ_STA_MASK) {
		clr_word(RTC_WDG_IRQ_STA_REG, RTC_WDG_IRQ_STA_MASK);
		if (rtc_wdg_cb) {
			rtc_wdg_cb();
		}
	}
	return HAL_IRQ_OK;
}

void hal_rtc_watchdog_init(void)
{
	HAL_PRCM_SetResetMod(PRCM_RESET_RTC_WATCHDOG, 1);
	hal_disable_irq(SUNXI_IRQ_RTC_WDG);
	hal_free_irq(SUNXI_IRQ_RTC_WDG);
	rtc_wdg_cb = NULL;
}

void hal_rtc_watchdog_deinit(void)
{
	hal_disable_irq(SUNXI_IRQ_RTC_WDG);
	hal_free_irq(SUNXI_IRQ_RTC_WDG);
	rtc_wdg_cb = NULL;
	HAL_PRCM_SetResetMod(PRCM_RESET_RTC_WATCHDOG, 0);
}

int hal_rtc_watchdog_register_callback(rtc_wdg_callback_t callback)
{
	if (callback == NULL) {
		return -1;
	}
	rtc_wdg_cb = callback;
	return 0;
}

void hal_rtc_watchdog_sel_clk(RTC_WDG_Clk_t clk)
{
	uint32_t val;

	val = hal_readl(RTC_WDG_CFG_REG);
	val &= ~(RTC_WDG_KEY_FIELD_16AA);
	val &= ~(RTC_WDG_CLK_SEL_VMASK << RTC_WDG_CLK_SEL_SHIFT);
	val |= (RTC_WDG_KEY_FIELD_16AA);
	val |= ((clk & RTC_WDG_CLK_SEL_VMASK) << RTC_WDG_CLK_SEL_SHIFT);
	hal_writel(val, RTC_WDG_CFG_REG);
}

void hal_rtc_watchdog_set_mode(RTC_WDG_Mode_t mode)
{
	uint32_t val;

	val = hal_readl(RTC_WDG_CFG_REG);
	val &= ~(RTC_WDG_KEY_FIELD_16AA);
	val &= ~(RTC_WDG_RST_MODE_VMASK << RTC_WDG_RST_MODE_SHIFT);
	val |= (RTC_WDG_KEY_FIELD_16AA);
	val |= ((mode & RTC_WDG_RST_MODE_VMASK) << RTC_WDG_RST_MODE_SHIFT);
	hal_writel(val, RTC_WDG_CFG_REG);
	if (mode == RTC_WDG_MODE_INTERRUPT) {
		clr_word(RTC_WDG_IRQ_STA_REG, RTC_WDG_IRQ_STA_MASK);
		set_word(RTC_WDG_IRQ_EN_REG, RTC_WDG_IRQ_EN_MASK);
		hal_request_irq(SUNXI_IRQ_RTC_WDG, hal_rtc_wdg_irq, "", NULL);
		hal_enable_irq(SUNXI_IRQ_RTC_WDG);
	} else {
		clr_word(RTC_WDG_IRQ_EN_REG, RTC_WDG_IRQ_EN_MASK);
		clr_word(RTC_WDG_IRQ_STA_REG, RTC_WDG_IRQ_STA_MASK);
		hal_disable_irq(SUNXI_IRQ_RTC_WDG);
		hal_free_irq(SUNXI_IRQ_RTC_WDG);
	}
}

void hal_rtc_watchdog_set_period(uint32_t period)
{
	uint32_t val;

	val = hal_readl(RTC_WDG_MODE_REG);
	val &= ~(RTC_WDG_KEY_FIELD_16AA);
	val &= ~(RTC_WDG_INTERVAL_VMASK << RTC_WDG_INTERVAL_SHIFT);
	val |= (RTC_WDG_KEY_FIELD_16AA);
	val |= ((period & RTC_WDG_INTERVAL_VMASK) << RTC_WDG_INTERVAL_SHIFT);
	hal_writel(val, RTC_WDG_MODE_REG);
}

void hal_rtc_watchdog_start(void)
{
	uint32_t val;

	val = hal_readl(RTC_WDG_MODE_REG) & (RTC_WDG_INTERVAL_VMASK << RTC_WDG_INTERVAL_SHIFT);
	val |= ((RTC_WDG_KEY_FIELD_16AA) | (1 << RTC_WDG_EN_SHIFT));
	hal_writel(val, RTC_WDG_MODE_REG);
}

void hal_rtc_watchdog_stop(void)
{
	uint32_t val;

	val = hal_readl(RTC_WDG_MODE_REG) & (RTC_WDG_INTERVAL_VMASK << RTC_WDG_INTERVAL_SHIFT);
	val |= RTC_WDG_KEY_FIELD_16AA;
	hal_writel(val, RTC_WDG_MODE_REG);
}

void hal_rtc_watchdog_feed(void)
{
	uint32_t val;

	val = RTC_WDG_KEY_FIELD_0A57 | (1 << RTC_WDG_RESTART_SHIFT);
	hal_writel(val, RTC_WDG_CTRL_REG);
}

void hal_rtc_watchdog_reboot(void)
{
	uint32_t val;

	hal_rtc_watchdog_deinit();
	HAL_PRCM_SetResetMod(PRCM_RESET_RTC_WATCHDOG, 1);
	val = RTC_WDG_KEY_FIELD_16AA | (1 << RTC_WDG_SRST_EN_SHIFT);
	hal_writel(val, RTC_WDG_SRST_REG);
	while(1);
}

