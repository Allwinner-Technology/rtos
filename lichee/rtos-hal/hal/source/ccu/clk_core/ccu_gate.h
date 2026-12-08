/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _CCU_GATE_H_
#define _CCU_GATE_H_

#include "aw_ccu.h"

#define MAX_GATE_CONTROL_BIT_OFFSET MAX_CONTROL_BIT_OFFSET
#define GATE_ABSENT_BIT_OFFSET CTRL_BIT_ABSENT_BIT_OFFSET

/* currently not using */
enum ccu_gate_var_type
{
	CCU_GATE_VAR_TYPE1 = 1,
	CCU_GATE_VAR_TYPE2,
};

typedef struct ccu_gate
{
	struct aw_ccu_clk_hw ccu_clk_hw;
	uint8_t var_type; /* currently not using */
	uint8_t bit_offset;
} ccu_gate_t;

#define AW_CCU_GATE(_struct_name, _clk_name, _flags, _parent, _reg_offset, _gate_bit_offset) \
struct ccu_gate _struct_name = \
{ \
	.bit_offset = _gate_bit_offset, \
	.ccu_clk_hw = \
	{ \
		.reg_offset = _reg_offset, \
		.features = 0, \
		.hw = \
		{ \
			.info = CLK_HW_INFO(_clk_name, _parent, &g_ccu_gate_hw_ops, _flags) \
		} \
	} \
}

#define AW_CCU_GATE2(_struct_name, _clk_name, _flags, _parent, _reg_offset, _gate_bit_offset) \
struct ccu_gate _struct_name = \
{ \
	.bit_offset = _gate_bit_offset, \
	.ccu_clk_hw = \
	{ \
		.reg_offset = _reg_offset, \
		.features = 0, \
		.hw = \
		{ \
			.info = \
			{				\
				.flags		= _flags,			\
				.name	  = _clk_name,			  \
				.parents  =  (const clk_number_t []){ _parent }, \
				.num_parents	= 1,				\
				.ops		  = &g_ccu_gate_hw_ops,			  \
			}\
		} \
	} \
}

int ccu_gate_init(aw_ccu_clk_hw_t *ccu_clk_hw, uint8_t gate_bit_offset);

static inline int ccu_gate_set_enable_state_with_lock(aw_ccu_clk_hw_t *ccu_clk_hw, uint8_t gate_bit_offset, int is_enabled)
{
	return ccu_clk_hw_set_control_bit(ccu_clk_hw, gate_bit_offset, is_enabled, 1);
}

static inline int ccu_gate_set_enable_state_without_lock(aw_ccu_clk_hw_t *ccu_clk_hw, uint8_t gate_bit_offset, int is_enabled)
{
	return ccu_clk_hw_set_control_bit(ccu_clk_hw, gate_bit_offset, is_enabled, 0);
}

static inline int ccu_gate_get_enable_state_with_lock(aw_ccu_clk_hw_t *ccu_clk_hw, uint8_t gate_bit_offset, int *is_enabled)
{
	return ccu_clk_hw_get_control_bit(ccu_clk_hw, gate_bit_offset, is_enabled, 1);
}

static inline int ccu_gate_get_enable_state_without_lock(aw_ccu_clk_hw_t *ccu_clk_hw, uint8_t gate_bit_offset, int *is_enabled)
{
	return ccu_clk_hw_get_control_bit(ccu_clk_hw, gate_bit_offset, is_enabled, 0);
}

extern const struct clk_hw_ops g_ccu_gate_hw_ops;

#endif /* _CCU_GATE_H_ */
