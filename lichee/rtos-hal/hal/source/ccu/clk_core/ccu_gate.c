/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#include "clk_core.h"
#include "ccu_gate.h"

static inline struct ccu_gate *hw_to_ccu_gate(struct clk_hw *hw)
{
	struct aw_ccu_clk_hw *ccu_clk_hw = hw_to_ccu_clk_hw(hw);

	return container_of(ccu_clk_hw, struct ccu_gate, ccu_clk_hw);
}

int ccu_gate_init(aw_ccu_clk_hw_t *ccu_clk_hw, uint8_t gate_bit_offset)
{
	if ((gate_bit_offset > MAX_GATE_CONTROL_BIT_OFFSET)
		&& (gate_bit_offset != GATE_ABSENT_BIT_OFFSET))
	{
		clk_err("invalid gate bit offset: %u", gate_bit_offset);
		return CLK_RET_INVALID_GATE_BIT_OFFSET;
	}

	return 0;
}

static int gate_set_enable_state(struct clk_hw *hw, int is_enabled)
{
	struct ccu_gate *cg = hw_to_ccu_gate(hw);
	return ccu_gate_set_enable_state_with_lock(&cg->ccu_clk_hw, cg->bit_offset, is_enabled);
}

static int gate_gate_get_enable_state(struct clk_hw *hw, int *is_enabled)
{
	struct ccu_gate *cg = hw_to_ccu_gate(hw);
	return ccu_gate_get_enable_state_without_lock(&cg->ccu_clk_hw, cg->bit_offset, is_enabled);
}

int gate_init(struct clk_hw *hw)
{
	aw_ccu_clk_hw_t *ccu_clk_hw = hw_to_ccu_clk_hw(hw);
	struct ccu_gate *cg = hw_to_ccu_gate(hw);

	return ccu_gate_init(ccu_clk_hw, cg->bit_offset);
}

const struct clk_hw_ops g_ccu_gate_hw_ops =
{
	.init = gate_init,
	.set_enable_state = gate_set_enable_state,
	.get_enable_state = gate_gate_get_enable_state,
};
