/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _CCU_PLL_H_
#define _CCU_PLL_H_

#include "aw_ccu.h"
#include "ccu_multiplier.h"

#define MAX_PLL_CONTROL_BIT_OFFSET MAX_CONTROL_BIT_OFFSET
#define PLL_CTRL_BIT_ABSENT_BIT_OFFSET CTRL_BIT_ABSENT_BIT_OFFSET
#define PLL_STATE_BIT_ABSENT_BIT_OFFSET CTRL_BIT_ABSENT_BIT_OFFSET

#define PLL_DEFAULT_STABLE_TIME 20 /* Unit: us */


enum ccu_pll_var_type
{
	CCU_PLL_VAR_TYPE0 = 0, /* default variant, only one reg */
	CCU_PLL_VAR_TYPE1, /* pll with multiple reg and the lock state bit in a new reg */
};

typedef struct ccu_pll_base_type0
{
	uint8_t var_type;
	uint8_t stable_time;

	uint8_t ldo_ctrl_bit_offset;
	uint8_t enable_bit_offset;
	uint8_t output_gate_bit_offset;

	uint8_t lock_ctrl_bit_offset;
	uint8_t lock_state_bit_offset;

	ccu_mult_base_t mult;
} ccu_pll_base_type0_t;

typedef ccu_pll_base_type0_t ccu_pll_base_t;

typedef struct ccu_pll_base_type1
{
	uint8_t var_type;
	uint8_t stable_time;

	uint8_t enable_bit_offset;

	uint8_t lock_ctrl_bit_offset;
	uint8_t lock_state_bit_offset;
	uint16_t lock_state_reg_offset;

	ccu_mult_base_t mult;
} ccu_pll_base_type1_t;

typedef ccu_pll_base_type1_t ccu_pll_base_with_lock_state_reg_t;

/* parent class */
typedef ccu_pll_base_t ccu_pll_base_min_t;
/* child class */
typedef ccu_pll_base_with_lock_state_reg_t ccu_pll_base_max_t;

#define CCU_PLL_BASE(_mult_var_type, _mult_field_offset, _mult_field_width, \
		_pll_var_type, _stable_time, _ldo_ctrl_bit_offset, \
		_enable_bit_offset, _output_gate_bit_offset, \
		_lock_ctrl_bit_offset, _lock_state_bit_offset) \
{ \
	.var_type = _pll_var_type, \
	.stable_time = _stable_time, \
	.ldo_ctrl_bit_offset = _ldo_ctrl_bit_offset, \
	.enable_bit_offset = _enable_bit_offset, \
	.output_gate_bit_offset = _output_gate_bit_offset, \
	.lock_ctrl_bit_offset = _lock_ctrl_bit_offset, \
	.lock_state_bit_offset = _lock_state_bit_offset, \
	.mult = CCU_MULT_BASE(_mult_var_type, _mult_field_offset, _mult_field_width), \
}

#define CCU_PLL_BASE_WITH_LOCK_STATE_REG(_mult_var_type, \
		_mult_field_offset, _mult_field_width, \
		_pll_var_type, _stable_time, \
		_enable_bit_offset, \
		_lock_ctrl_bit_offset, _lock_state_reg_offset, _lock_state_bit_offset) \
{ \
	.var_type = _pll_var_type, \
	.stable_time = _stable_time, \
	.enable_bit_offset = _enable_bit_offset, \
	.lock_ctrl_bit_offset = _lock_ctrl_bit_offset, \
	.lock_state_bit_offset = _lock_state_bit_offset, \
	.lock_state_reg_offset = _lock_state_reg_offset, \
	.mult = CCU_MULT_BASE(_mult_var_type, _mult_field_offset, _mult_field_width), \
}

typedef struct ccu_pll
{
	struct aw_ccu_clk_hw ccu_clk_hw;
	ccu_pll_base_t pll;
} ccu_pll_t;

typedef struct ccu_pll_with_lock_state_reg
{
	struct aw_ccu_clk_hw ccu_clk_hw;
	ccu_pll_base_with_lock_state_reg_t pll;
} ccu_pll_with_lock_state_reg_t;

#define AW_CCU_PLL_FULL(_struct_name, _clk_name, _flags, _parent, \
				_reg_offset, _mult_var_type, _mult_field_offset, _mult_field_width, \
				_pll_var_type, _stable_time, _ldo_ctrl_bit_offset, \
				_enable_bit_offset, _output_gate_bit_offset, \
				_lock_ctrl_bit_offset, _lock_state_bit_offset) \
ccu_pll_t _struct_name = \
{ \
	.pll = CCU_PLL_BASE(_mult_var_type, _mult_field_offset, _mult_field_width, \
		_pll_var_type, _stable_time, _ldo_ctrl_bit_offset, \
		_enable_bit_offset, _output_gate_bit_offset, \
		_lock_ctrl_bit_offset, _lock_state_bit_offset), \
	.ccu_clk_hw = \
	{ \
		.reg_offset = _reg_offset, \
		.features = 0, \
		.hw = \
		{ \
			.info = CLK_HW_INFO(_clk_name, _parent, &g_ccu_pll_hw_ops, _flags) \
		} \
	} \
}

#define AW_CCU_PLL_WITH_LOCK_STATE_REG_FULL(_struct_name, _clk_name, _flags, _parent, \
			_reg_offset, _mult_var_type, _mult_field_offset, _mult_field_width, \
			_pll_var_type, _stable_time, \
			_enable_bit_offset, \
			_lock_ctrl_bit_offset, _lock_state_reg_offset, _lock_state_bit_offset) \
ccu_pll_with_lock_state_reg_t _struct_name = \
{ \
	.pll = CCU_PLL_BASE_WITH_LOCK_STATE_REG(_mult_var_type, \
		_mult_field_offset, _mult_field_width, \
		_pll_var_type, _stable_time, \
		_enable_bit_offset, \
		_lock_ctrl_bit_offset, _lock_state_reg_offset, _lock_state_bit_offset), \
	.ccu_clk_hw = \
	{ \
		.reg_offset = _reg_offset, \
		.features = 0, \
		.hw = \
		{ \
			.info = CLK_HW_INFO(_clk_name, _parent, &g_ccu_pll_hw_ops, _flags) \
		} \
	} \
}

#define AW_CCU_PLL(_struct_name, _clk_name, _flags, _parent, \
			_reg_offset, _mult_field_offset, _mult_field_width, \
			_stable_time, _ldo_ctrl_bit_offset, \
			_enable_bit_offset, _output_gate_bit_offset, \
			_lock_ctrl_bit_offset, _lock_state_bit_offset) \
		AW_CCU_PLL_FULL(_struct_name, _clk_name, _flags, _parent, \
			_reg_offset, CCU_MULT_VAR_TYPE0, _mult_field_offset, _mult_field_width, \
			CCU_PLL_VAR_TYPE0, _stable_time, _ldo_ctrl_bit_offset, \
			_enable_bit_offset, _output_gate_bit_offset, \
			_lock_ctrl_bit_offset, _lock_state_bit_offset)

#define AW_CCU_PLL_WITH_DEFAULT_STABLE_TIME(_struct_name, _clk_name, _flags, _parent, \
			_reg_offset, _mult_field_offset, _mult_field_width, \
			_ldo_ctrl_bit_offset, \
			_enable_bit_offset, _output_gate_bit_offset, \
			_lock_ctrl_bit_offset, _lock_state_bit_offset) \
		AW_CCU_PLL(_struct_name, _clk_name, _flags, _parent, \
			_reg_offset, _mult_field_offset, _mult_field_width, \
			PLL_DEFAULT_STABLE_TIME, _ldo_ctrl_bit_offset, \
			_enable_bit_offset, _output_gate_bit_offset, \
			_lock_ctrl_bit_offset, _lock_state_bit_offset)

#define AW_CCU_PLL_WITHOUT_LDO_CTRL(_struct_name, _clk_name, _flags, _parent, \
			_reg_offset, _mult_field_offset, _mult_field_width, \
			_stable_time, \
			_enable_bit_offset, _output_gate_bit_offset, \
			_lock_ctrl_bit_offset, _lock_state_bit_offset) \
		AW_CCU_PLL(_struct_name, _clk_name, _flags, _parent, \
			_reg_offset, _mult_field_offset, _mult_field_width, \
			_stable_time, PLL_CTRL_BIT_ABSENT_BIT_OFFSET, \
			_enable_bit_offset, _output_gate_bit_offset, \
			_lock_ctrl_bit_offset, _lock_state_bit_offset)


#define AW_CCU_PLL_ZERO_BASED(_struct_name, _clk_name, _flags, _parent, \
			_reg_offset, _mult_field_offset, _mult_field_width, \
			_stable_time, _ldo_ctrl_bit_offset, \
			_enable_bit_offset, _output_gate_bit_offset, \
			_lock_ctrl_bit_offset, _lock_state_bit_offset) \
		AW_CCU_PLL_FULL(_struct_name, _clk_name, _flags, _parent, \
			_reg_offset, CCU_MULT_VAR_TYPE1, _mult_field_offset, _mult_field_width, \
			CCU_PLL_VAR_TYPE0, PLL_DEFAULT_STABLE_TIME, _ldo_ctrl_bit_offset, \
			_enable_bit_offset, _output_gate_bit_offset, \
			_lock_ctrl_bit_offset, _lock_state_bit_offset)

#define AW_CCU_PLL_ZERO_BASED_WITH_LOCK_STATE_REG(_struct_name, _clk_name, _flags, _parent, \
			_reg_offset, _mult_field_offset, _mult_field_width, \
			_stable_time, \
			_enable_bit_offset, \
			_lock_ctrl_bit_offset, _lock_state_reg_offset, _lock_state_bit_offset) \
		AW_CCU_PLL_WITH_LOCK_STATE_REG_FULL(_struct_name, _clk_name, _flags, _parent, \
			_reg_offset, CCU_MULT_VAR_TYPE1, _mult_field_offset, _mult_field_width, \
			CCU_PLL_VAR_TYPE1, _stable_time, \
			_enable_bit_offset, \
			_lock_ctrl_bit_offset, _lock_state_reg_offset, _lock_state_bit_offset)

#define AW_CCU_PLL_ZERO_BASED_WITH_LOCK_STATE_REG_AND_DEFAULT_STABLE_TIME( \
			_struct_name, _clk_name, _flags, _parent, \
			_reg_offset, _mult_field_offset, _mult_field_width, \
			_enable_bit_offset, \
			_lock_ctrl_bit_offset, _lock_state_reg_offset, _lock_state_bit_offset) \
		AW_CCU_PLL_ZERO_BASED_WITH_LOCK_STATE_REG( \
			_struct_name, _clk_name, _flags, _parent, \
			_reg_offset, _mult_field_offset, _mult_field_width, \
			PLL_DEFAULT_STABLE_TIME, \
			_enable_bit_offset, \
			_lock_ctrl_bit_offset, _lock_state_reg_offset, _lock_state_bit_offset)

extern const struct clk_hw_ops g_ccu_pll_hw_ops;

int ccu_pll_init(aw_ccu_clk_hw_t *ccu_clk_hw, ccu_pll_base_t *pll);

int ccu_pll_set_enable_state(aw_ccu_clk_hw_t *ccu_clk_hw, ccu_pll_base_t *pll, int is_enabled);
int ccu_pll_get_enable_state(aw_ccu_clk_hw_t *ccu_clk_hw, ccu_pll_base_t *pll, int *is_enabled);

int ccu_pll_set_freq(aw_ccu_clk_hw_t *ccu_clk_hw, ccu_pll_base_t *pll, uint32_t parent_freq, uint32_t freq);
int ccu_pll_get_freq(aw_ccu_clk_hw_t *ccu_clk_hw, ccu_pll_base_t *pll, uint32_t parent_freq, uint32_t *freq);

#endif /* _CCU_PLL_H_ */
