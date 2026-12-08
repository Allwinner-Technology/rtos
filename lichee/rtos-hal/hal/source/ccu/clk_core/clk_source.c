/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#include "clk_core.h"
#include "clk_source.h"

static int clk_src_get_freq(struct clk_hw *hw, uint32_t parent_freq,
							uint32_t *freq)
{
	*freq = to_clk_source(hw)->rate;
	return 0;
}

const clk_hw_ops_t g_clk_source_ops =
{
	.get_freq = clk_src_get_freq,
};

