/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _CCU_MULT_H_
#define _CCU_MULT_H_

#include "aw_ccu.h"

/* basic multiplier, it has no other control function except multiple */
enum ccu_mult_var_type
{
	CCU_MULT_VAR_TYPE0 = 0, /* default variant, multiplier value = field value + 1, linear with minimum value 1 */
	CCU_MULT_VAR_TYPE1, /* variant type1, multiplier value = field value, linear with minimum value 0 */
};

typedef struct ccu_mult_base
{
	uint8_t var_type;
	u8 field_offset;
	u8 field_width;
} ccu_mult_base_t;

#define CCU_MULT_BASE(_var_type, _field_offset, _field_width) \
{ \
	.var_type = _var_type, \
	.field_offset = _field_offset, \
	.field_width = _field_width, \
}

typedef struct ccu_mult
{
	struct aw_ccu_clk_hw ccu_clk_hw;
	ccu_mult_base_t mult;
} ccu_mult_t;

#define AW_CCU_MULT(_struct_name, _clk_name, _flags, _parent, \
			_reg_offset, _field_offset, _field_width) \
struct ccu_mult _struct_name = \
{ \
	.mult = \
	{ \
		.field_offset = _field_offset, \
		.field_width = _field_width, \
	}, \
	.ccu_clk_hw = \
	{ \
		.reg_offset = _reg_offset, \
		.features = 0, \
		.hw = \
		{ \
			.info = CLK_HW_INFO(_clk_name, _parent, &g_ccu_mult_hw_ops, _flags) \
		} \
	} \
}


extern const struct clk_hw_ops g_ccu_mult_hw_ops;



int ccu_mult_init(aw_ccu_clk_hw_t *ccu_clk_hw, ccu_mult_base_t *mult);

int ccu_mult_set_freq(aw_ccu_clk_hw_t *ccu_clk_hw, ccu_mult_base_t *mult,
					  uint32_t parent_freq, uint32_t freq, int is_need_lock);

static inline int ccu_mult_set_freq_with_lock(aw_ccu_clk_hw_t *ccu_clk_hw,
					ccu_mult_base_t *mult,
					uint32_t parent_freq, uint32_t freq)
{
	return ccu_mult_set_freq(ccu_clk_hw, mult, parent_freq, freq, 1);
}

static inline int ccu_mult_set_freq_without_lock(aw_ccu_clk_hw_t *ccu_clk_hw,
					ccu_mult_base_t *mult,
					uint32_t parent_freq, uint32_t freq)
{
	return ccu_mult_set_freq(ccu_clk_hw, mult, parent_freq, freq, 0);
}

int ccu_mult_get_freq(aw_ccu_clk_hw_t *ccu_clk_hw, ccu_mult_base_t *mult,
					  uint32_t parent_freq, uint32_t *freq, int is_need_lock);

static inline int ccu_mult_get_freq_with_lock(aw_ccu_clk_hw_t *ccu_clk_hw,
					ccu_mult_base_t *mult,
					uint32_t parent_freq, uint32_t *freq)
{
	return ccu_mult_get_freq(ccu_clk_hw, mult, parent_freq, freq, 1);
}

static inline int ccu_mult_get_freq_without_lock(aw_ccu_clk_hw_t *ccu_clk_hw,
					ccu_mult_base_t *mult,
					uint32_t parent_freq, uint32_t *freq)
{
	return ccu_mult_get_freq(ccu_clk_hw, mult, parent_freq, freq, 0);
}

int ccu_mult_round_freq(aw_ccu_clk_hw_t *ccu_clk_hw, ccu_mult_base_t *mult,
						uint32_t parent_freq, uint32_t *freq, int is_need_lock);

static inline int ccu_mult_round_freq_with_lock(aw_ccu_clk_hw_t *ccu_clk_hw,
					ccu_mult_base_t *mult,
					uint32_t parent_freq, uint32_t *freq)
{
	return ccu_mult_round_freq(ccu_clk_hw, mult, parent_freq, freq, 1);
}

static inline int ccu_mult_round_freq_without_lock(aw_ccu_clk_hw_t *ccu_clk_hw,
					ccu_mult_base_t *mult,
					uint32_t parent_freq, uint32_t *freq)
{
	return ccu_mult_round_freq(ccu_clk_hw, mult, parent_freq, freq, 0);
}

#endif /* _CCU_MULT_H_ */
