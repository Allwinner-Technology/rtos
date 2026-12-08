/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */

#include <stdio.h>
#include <hal_cpux_cfg.h>

uint32_t HAL_CPUX_CFG_IsEnterWfi(void)
{
	return HAL_GET_BIT_VAL(HAL_REG_32BIT(CPUX_CFG + RISCV_STATUS_REG), HART0_CORE_WFI_MODE_SHIFT, HART0_CORE_WFI_MODE_VMASK);
}

void HAL_CPUX_CFG_EnableWfiMode(uint32_t en)
{
	en = (en ? 1 : 0);
	HAL_SET_BIT_VAL(HAL_REG_32BIT(CPUX_CFG + RISCV_WFI_MODE_REG), WFI_MODE_SHIFT, WFI_MODE_VMASK, en);
}

void HAL_CPUX_CFG_SetStartAddr(uint32_t addr)
{
	HAL_REG_32BIT(CPUX_CFG + RISCV_STA_ADD_REG) = addr;
	while (HAL_REG_32BIT(CPUX_CFG + RISCV_STA_ADD_REG) != addr) {
		printf("cpux address: 0x%08x\n", HAL_REG_32BIT(CPUX_CFG + RISCV_STA_ADD_REG));
	}
}

