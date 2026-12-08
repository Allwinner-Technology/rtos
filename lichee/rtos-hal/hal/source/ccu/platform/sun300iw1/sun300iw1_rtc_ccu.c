/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */



#include "aw_ccu.h"
#include "clk_core.h"


#include "ccu_gate.h"
#include "ccu_mux.h"
#include "ccu_div.h"
#include "ccu_pll.h"

#include "sun300iw1_rtc_ccu.h"

AW_CCU_MULT(g_rcdiv_32k_clk, "rcdiv_32k", 0,
	MAKE_CLKn(AW_SRC_CCU, CLK_SRC_RC_FREQ_BASE), 0x04, 0, 20);

static struct clk_hw *g_sun300iw1_clk_hws[] = {
	CCU_CLK_HW_ELEMENT(CLK_RTC_RCDIV_32K, g_rcdiv_32k_clk),
};

clk_controller_t g_rtc_ccu =
{
	.id = AW_RTC_CCU,
	.reg_base = RTC_CCU_REG_BASE,

	.clk_num = ARRAY_SIZE(g_sun300iw1_clk_hws),
	.clk_hws = g_sun300iw1_clk_hws,
};

