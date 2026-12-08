/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#include "aw_ccu.h"

#ifdef CONFIG_COMPONENTS_PM
#include <pm_syscore.h>
#include <pm_debug.h>
#endif

void dump_aw_ccu_clk_hw(const aw_ccu_clk_hw_t *hw)
{
	clk_info("----------------AW CCU Clock Hardware object info----------------");
	clk_info("Clock Hardware(%p):", hw);

	clk_info("reg_offset: %u", hw->reg_offset);
	clk_info("features: %u", hw->features);
	clk_info("hw: %p", &hw->hw);
}

static int check_ctrl_bit_offset(const clk_hw_t *hw, uint8_t ctrl_bit_offset)
{
	if (ctrl_bit_offset <= MAX_CONTROL_BIT_OFFSET)
	{
		return 1;
	}

	if (ctrl_bit_offset == CTRL_BIT_ABSENT_BIT_OFFSET)
	{
		clk_hw_dbg(hw, "control bit is absent!");
		return 0;
	}

	clk_hw_err(hw, "invalid control bit index %u", ctrl_bit_offset);
	return CLK_RET_INVALID_CTRL_BIT_OFFSET;
}

int ccu_clk_hw_set_control_bit(aw_ccu_clk_hw_t *ccu_clk_hw,
uint8_t ctrl_bit_offset, int is_set, int is_need_lock)
{
	int ret;
	unsigned long flags;
	uint32_t reg_data;
	clk_controller_t *controller;

	ret = check_ctrl_bit_offset(&ccu_clk_hw->hw, ctrl_bit_offset);
	if (ret <= 0)
	{
		return ret;
	}

	ret = clk_hw_get_controller(&ccu_clk_hw->hw, &controller);
	if (ret)
		return ret;

	if (is_need_lock)
		flags = hal_spin_lock_irqsave(&controller->lock);

	reg_data = readl(controller->reg_base + ccu_clk_hw->reg_offset);

	if (is_set)
		reg_data |= 1 << (uint32_t)ctrl_bit_offset;
	else
		reg_data &= ~(1 << (uint32_t)ctrl_bit_offset);

	writel(reg_data, controller->reg_base + ccu_clk_hw->reg_offset);

	if (is_need_lock)
		hal_spin_unlock_irqrestore(&controller->lock, flags);

	return 0;
}

int ccu_clk_hw_get_control_bit(aw_ccu_clk_hw_t *ccu_clk_hw,
uint8_t ctrl_bit_offset, int *is_set, int is_need_lock)
{
	int ret;
	uint32_t reg_data;
	clk_controller_t *controller;

	ret = check_ctrl_bit_offset(&ccu_clk_hw->hw, ctrl_bit_offset);
	if (ret <= 0)
	{
		return ret;
	}

	ret = clk_hw_get_controller(&ccu_clk_hw->hw, &controller);
	if (ret)
		return ret;

	/* input parameter 'is_need_lock' is reserved for possible future using, currently not need */

	reg_data = readl(controller->reg_base + ccu_clk_hw->reg_offset);

	if (reg_data & (1 << (uint32_t)ctrl_bit_offset))
		*is_set = 1;
	else
		*is_set = 0;

	return 0;
}

