/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */



#include "sun55iw6_src_ccu.h"

#include "clk_source.h"

CLK_SOURCE(g_hosc_clk, "hosc", 24000000);
CLK_SOURCE(g_losc_clk, "losc", 32768);
CLK_SOURCE(g_rc_lf_clk, "rc_lf", 16000000);


struct clk_hw *g_sun55iw6_src_clk_hws[] =
{
	CLK_HW_ELEMENT(CLK_SRC_HOSC, g_hosc_clk),
	CLK_HW_ELEMENT(CLK_SRC_LOSC, g_losc_clk),
	CLK_HW_ELEMENT(CLK_SRC_RC_HF, g_rc_lf_clk),
};

clk_controller_t g_src_ccu =
{
	.id = AW_SRC_CCU,
	.reg_base = 0,

	.clk_num = ARRAY_SIZE(g_sun55iw6_src_clk_hws),
	.clk_hws = g_sun55iw6_src_clk_hws,

	.reset_num = 0,
	.reset_hws = NULL,

	.ops = NULL,
};

