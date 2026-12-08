/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#include "clk_core.h"
#include "ccu_reset.h"

int ccu_rst_hw_set_ctrl_bit(reset_hw_t *rst_hw, int is_set)
{
	int ret;
	uint32_t reg_addr, reg_data, bit_mask, flags;
	clk_controller_t *controller;

	if (!rst_hw)
		return CLK_RET_INVALID_RST_HW;

	clk_dbg("set reset hw ctrl bit, rc_id: %u, reg_offset: 0x%x, bit_offset: %u, is_set: %d",
			rst_hw->rc_id, rst_hw->reg_offset, rst_hw->bit_offset, is_set);

	ret = rst_hw_get_controller(rst_hw, &controller);
	if (ret)
		return ret;

	reg_addr = controller->reg_base + rst_hw->reg_offset;
	bit_mask = 1 << (uint32_t)rst_hw->bit_offset;

	flags = hal_spin_lock_irqsave(&controller->lock);

	reg_data = readl(reg_addr);

	if (is_set)
		reg_data |= bit_mask;
	else
		reg_data &= ~bit_mask;

	writel(reg_data, reg_addr);

	hal_spin_unlock_irqrestore(&controller->lock, flags);

	return 0;
}

int ccu_rst_hw_get_ctrl_bit(reset_hw_t *rst_hw, int *is_set)
{
	int ret;
	uint32_t reg_addr, reg_data, bit_mask;
	clk_controller_t *controller;

	if (!rst_hw)
		return CLK_RET_INVALID_RST_HW;

	clk_dbg("get reset hw ctrl bit, rc_id: %u, reg_offset: 0x%x, bit_offset: %u, is_set: %d",
			rst_hw->rc_id, rst_hw->reg_offset, rst_hw->bit_offset, *is_set);

	ret = rst_hw_get_controller(rst_hw, &controller);
	if (ret)
		return ret;

	reg_addr = controller->reg_base + rst_hw->reg_offset;
	bit_mask = 1 << (uint32_t)rst_hw->bit_offset;

	reg_data = readl(reg_addr);

	if (reg_data & bit_mask)
		*is_set = 0;
	else
		*is_set = 1;

	return 0;
}
