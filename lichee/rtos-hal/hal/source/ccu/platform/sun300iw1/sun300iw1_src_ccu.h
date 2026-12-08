/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */



#ifndef __SUN300IW1_SRC_CCU_H__
#define __SUN300IW1_SRC_CCU_H__

enum sun300iw1_src_ccu_clk_id
{
	CLK_SRC_UNKNOWN,
	CLK_SRC_USELESS,
	CLK_SRC_HOSC_24M,
	CLK_SRC_HOSC_40M,
	CLK_SRC_LOSC,
	CLK_SRC_RC_LF,
	CLK_SRC_RC_HF,
	CLK_SRC_RCCAL_32K,
	CLK_SRC_XO32K,
	CLK_SRC_RC_FREQ_BASE,

	CLK_SRC_NUMBER,
};

#endif /* __SUN300IW1_SRC_CCU_H__ */
