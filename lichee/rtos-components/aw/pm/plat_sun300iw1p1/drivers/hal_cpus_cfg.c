/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */

#include <stdio.h>
#include <hal_cpus_cfg.h>

uint32_t HAL_CPUS_CFG_EnableIrq(uint32_t en)
{
	en = (en ? 1 : 0);
	return HAL_SET_BIT_VAL(HAL_REG_32BIT(RISCV_CFG + RISCV_IRQ_ENABLE_REG), IRQ_ENABLE_SHIFT, IRQ_ENABLE_VMASK, en);
}

