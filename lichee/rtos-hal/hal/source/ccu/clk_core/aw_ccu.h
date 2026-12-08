/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __AW_CCU_H__
#define __AW_CCU_H__

#include "clk_core.h"

#define CCU_FEATURE_FRACTIONAL      BIT(0)
#define CCU_FEATURE_VARIABLE_PREDIV BIT(1)
#define CCU_FEATURE_FIXED_PREDIV    BIT(2)
#define CCU_FEATURE_FIXED_POSTDIV   BIT(3)
#define CCU_FEATURE_ALL_PREDIV      BIT(4)
#define CCU_FEATURE_LOCK_REG        BIT(5)
#define CCU_FEATURE_MMC_TIMING_SWITCH   BIT(6)
#define CCU_FEATURE_SIGMA_DELTA_MOD BIT(7)

/* Support key-field reg setting */
#define CCU_FEATURE_KEY_FIELD_MOD   BIT(8)

/* New formula support in MP: clk = parent / M / P */
#define CCU_FEATURE_MP_NO_INDEX_MODE    BIT(9)

/* Support fixed rate in gate-clk */
#define CCU_FEATURE_FIXED_RATE_GATE BIT(10)

/* In R328, the high and low bits of the fractional division part are reversed */
#define CCU_FEATURE_DPLL_FRAC_REVERSE	BIT(11)
/* MMC timing mode switch bit */
#define CCU_MMC_NEW_TIMING_MODE     BIT(30)

/* Some clks need two gate register */
#define CCU_FEATURE_GATE_DOUBLE_REG     BIT(13)

#define UPDATE_BIT_ACTIVE_HIGH

#ifdef UPDATE_BIT_ACTIVE_HIGH
#define CCU_CLK_HW_VALIDATE_CFG_VALUE 1
#else
#define CCU_CLK_HW_VALIDATE_CFG_VALUE 0
#endif

typedef struct aw_ccu_clk_hw
{
	uint16_t reg_offset;
	uint16_t features; /* AW CCU level flags */
	struct clk_hw hw;
} aw_ccu_clk_hw_t;

static inline aw_ccu_clk_hw_t *hw_to_ccu_clk_hw(clk_hw_t *hw)
{
	return container_of(hw, aw_ccu_clk_hw_t, hw);
}

void dump_aw_ccu_clk_hw(const aw_ccu_clk_hw_t *hw);

int ccu_clk_hw_set_control_bit(aw_ccu_clk_hw_t *ccu_clk_hw, uint8_t ctrl_bit_offset, int is_set, int is_need_lock);

static inline int ccu_clk_hw_set_control_bit_with_lock(aw_ccu_clk_hw_t *ccu_clk_hw,
	uint8_t ctrl_bit_offset, int is_set)
{
	return ccu_clk_hw_set_control_bit(ccu_clk_hw, ctrl_bit_offset, is_set, 1);
}

static inline int ccu_clk_hw_set_control_bit_without_lock(aw_ccu_clk_hw_t *ccu_clk_hw,
	uint8_t ctrl_bit_offset, int is_set)
{
	return ccu_clk_hw_set_control_bit(ccu_clk_hw, ctrl_bit_offset, is_set, 0);
}

int ccu_clk_hw_get_control_bit(aw_ccu_clk_hw_t *ccu_clk_hw, uint8_t ctrl_bit_offset, int *is_set, int is_need_lock);

static inline int ccu_clk_hw_get_control_bit_with_lock(aw_ccu_clk_hw_t *ccu_clk_hw,
	uint8_t ctrl_bit_offset, int *is_set)
{
	return ccu_clk_hw_get_control_bit(ccu_clk_hw, ctrl_bit_offset, is_set, 1);
}

static inline int ccu_clk_hw_get_control_bit_without_lock(aw_ccu_clk_hw_t *ccu_clk_hw,
	uint8_t ctrl_bit_offset, int *is_set)
{
	return ccu_clk_hw_get_control_bit(ccu_clk_hw, ctrl_bit_offset, is_set, 0);
}

#endif /* __AW_CCU_H__ */
