/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */



#include "sun300iw1_src_ccu.h"

#include "clk_source.h"

static CLK_SOURCE(g_unknown_clk, "unknown", 999999999);
static CLK_SOURCE(g_useless_clk, "useless", 123456789);
static CLK_SOURCE(g_hosc_24m_clk, "hosc-24M", 24000000);
static CLK_SOURCE(g_hosc_40m_clk, "hosc-40M", 40000000);
static CLK_SOURCE(g_losc_clk, "losc", 32768);
static CLK_SOURCE(g_rc_lf_clk, "rc-lf", 1000000);
static CLK_SOURCE(g_rc_hf_clk, "rc-hf", 16000000);
static CLK_SOURCE(g_rccal_32k_clk, "rccal_32k", 32000);
static CLK_SOURCE(g_xo32k_clk, "xo32k_32k", 32000);
static CLK_SOURCE(g_rc_freq_base_clk, "rc_fcr_base", 1);

static struct clk_hw *g_sun300iw1_src_clk_hws[] =
{
	CLK_HW_ELEMENT(CLK_SRC_UNKNOWN, g_unknown_clk),
	CLK_HW_ELEMENT(CLK_SRC_USELESS, g_useless_clk),
	CLK_HW_ELEMENT(CLK_SRC_HOSC_24M, g_hosc_24m_clk),
	CLK_HW_ELEMENT(CLK_SRC_HOSC_40M, g_hosc_40m_clk),
	CLK_HW_ELEMENT(CLK_SRC_LOSC, g_losc_clk),
	CLK_HW_ELEMENT(CLK_SRC_RC_LF, g_rc_lf_clk),
	CLK_HW_ELEMENT(CLK_SRC_RC_HF, g_rc_hf_clk),
	CLK_HW_ELEMENT(CLK_SRC_RCCAL_32K, g_rccal_32k_clk),
	CLK_HW_ELEMENT(CLK_SRC_XO32K, g_xo32k_clk),
	CLK_HW_ELEMENT(CLK_SRC_RC_FREQ_BASE, g_rc_freq_base_clk),
};

clk_controller_t g_src_ccu =
{
	.id = AW_SRC_CCU,
	.reg_base = 0,

	.clk_num = ARRAY_SIZE(g_sun300iw1_src_clk_hws),
	.clk_hws = g_sun300iw1_src_clk_hws,

	.reset_num = 0,
	.reset_hws = NULL,

	.ops = NULL,
};

