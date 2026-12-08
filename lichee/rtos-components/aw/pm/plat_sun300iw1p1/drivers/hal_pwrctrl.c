/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */

#include <hal_pwrctrl.h>
#include <hal_gpio.h>
#include <hal_prcm.h>
#include <hal_ts.h>

void HAL_PWRCTRL_EnableCPUXPowerDomain(uint32_t en)
{
	en = (en ? 1 : 0);
	HAL_SET_BIT_VAL(HAL_REG_32BIT(PWRCTRL_AON + WAKUP_CTRL_REG), CPUX_WUP_EN_SHIFT, CPUX_WUP_EN_VMASK, en);
	while (HAL_GET_BIT_VAL(HAL_REG_32BIT(PWRCTRL_AON + LP_STATUS_REG), CPUX_STATUS_SHIFT, CPUX_STATUS_VMASK) != en);
}

void HAL_PWRCTRL_EnablePhyPadHold(uint32_t en)
{
	en = (en ? 1 : 0);
	HAL_SET_BIT_VAL(HAL_REG_32BIT(PWRCTRL_RTC + VDD_OFF_GATING_CTRL_REG), DRAM_ZQ_PAD_HOLD_SHIFT, DRAM_ZQ_PAD_HOLD_VMASK, en);
	HAL_SET_BIT_VAL(HAL_REG_32BIT(PWRCTRL_RTC + VDD_OFF_GATING_CTRL_REG), DRAM_CH_PAD_HOLD_SHIFT, DRAM_CH_PAD_HOLD_VMASK, en);
}

void HAL_PWRCTRL_EnableDramPower(uint32_t is_suspend, uint32_t en)
{
#ifdef CONFIG_PMC_PL6_FOR_PWRCTRL
	if (!is_suspend) {
		/* clear io hold in resume, must delay 125us for hardware handle */
		HAL_CLR_BITS(PRCM + RTC_IO_HOLD_CTRL, 1 << 6);
		HAL_TS_Udelay(125);
	}

	HAL_SET_BIT_VAL(HAL_REG_32BIT(RTC_GPIO + PL_CFG0), PL6_SELECT_SHIFT, PL_SELECT_VMASK, 1);
	if (en) {
		HAL_REG_32BIT(RTC_GPIO + PL_DAT) |= (1 << 6);
	} else {
		HAL_REG_32BIT(RTC_GPIO + PL_DAT) &= ~(1 << 6);
	}

	if (is_suspend) {
		/* set io hold in suspend, must delay 125us for hardware handle */
		HAL_SET_BITS(PRCM + RTC_IO_HOLD_CTRL, 1 << 6);
		HAL_TS_Udelay(125);
	}
#endif
#ifdef CONFIG_PMC_PL7_FOR_PWRCTRL
	if (!is_suspend) {
		/* clear io hold in resume, must delay 125us for hardware handle */
		HAL_CLR_BITS(PRCM + RTC_IO_HOLD_CTRL, 1 << 7);
		HAL_TS_Udelay(125);
	}

	HAL_SET_BIT_VAL(HAL_REG_32BIT(RTC_GPIO + PL_CFG0), PL7_SELECT_SHIFT, PL_SELECT_VMASK, 1);
	if (en) {
		HAL_REG_32BIT(RTC_GPIO + PL_DAT) &= ~(1 << 7);

	} else {
		HAL_REG_32BIT(RTC_GPIO + PL_DAT) |= (1 << 7);
	}

	if (is_suspend) {
		/* set io hold in suspend, must delay 125us for hardware handle */
		HAL_SET_BITS(PRCM + RTC_IO_HOLD_CTRL, 1 << 7);
		HAL_TS_Udelay(125);
	}
#endif
}

void HAL_PWRCTRL_EnableAnaVddon(uint32_t en)
{
	en = (en ? 1 : 0);
	HAL_SET_BIT_VAL(HAL_REG_32BIT(PWRCTRL_RTC + ANA_PWR_RST_REG), SYS_ANA_VDDON_CTRL0_SHIFT, SYS_ANA_VDDON_CTRL0_VMASK, en);
}

void HAL_PWRCTRL_SetSleepMode(PWRCTRL_Mode_t mode)
{
	HAL_SET_BIT_VAL(HAL_REG_32BIT(PWRCTRL_AON + SLP_MODE_CTRL_REG), WIF_MODE_SHIFT, WIF_MODE_VMASK, mode);
}

void HAL_PWRCTRL_StopAppPwrReq(void)
{
	HAL_SET_BIT_VAL(HAL_REG_32BIT(PWRCTRL_APP + RES_VLD_CLR_REG), VLD_CLR_SHIFT, VLD_CLR_VMASK, 1U);
}

