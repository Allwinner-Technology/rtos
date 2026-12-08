/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#include "clk_core.h"

static int fixed_factor_get_freq(clk_hw_t *hw, uint32_t parent_freq, uint32_t *freq)
{
	struct clk_fixed_factor *fixed = hw_to_clk_fixed_factor(hw);
	unsigned long long int tmp_freq;

	tmp_freq = (unsigned long long int)parent_freq * fixed->mult_val;
	tmp_freq /= fixed->div_val;

	if (tmp_freq > UINT32_MAX)
	{
		clk_err("%u.%u clk freq exceed upper limit %u, p_freq: %u, mult: %u, div: %u",
				hw->clk.cc_id, hw->clk.clk_id, (uint32_t)UINT32_MAX,
				parent_freq, fixed->mult_val, fixed->div_val);
		return CLK_RET_CLK_FREQ_EXCEED_UPPER_LIMIT;
	}

	*freq = tmp_freq;
	return 0;
}

static int fixed_factor_round_freq(struct clk_hw *hw, uint32_t parent_freq, uint32_t *freq)
{
	return fixed_factor_get_freq(hw, parent_freq, freq);
}

const struct clk_hw_ops g_clk_fixed_factor_ops =
{
	.get_freq = fixed_factor_get_freq,
	.round_freq = fixed_factor_round_freq,
};
