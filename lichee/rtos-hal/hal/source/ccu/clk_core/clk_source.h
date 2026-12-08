/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __CLK_SOURCE_H__
#define __CLK_SOURCE_H__

#include "clk_core.h"

typedef struct clk_source
{
	uint32_t rate;
	clk_hw_t hw;
} clk_source_t;

#define to_clk_source(_hw) container_of(_hw, struct clk_source, hw)

#ifdef CLK_HW_INFO_STRUCT_HAS_NAME_MEMBER
#define CLK_SOURCE_WITH_FLAGS(_struct_name, _clk_name, _flags, _rate) \
clk_source_t _struct_name = \
{ \
	.rate = _rate, \
	.hw = \
	{ \
		.info = \
		{				\
			.flags = _flags, \
			.name = _clk_name, \
			.parents =  NULL, \
			.num_parents = 0, \
			.ops = &g_clk_source_ops, \
		} \
	} \
}
#else
#define CLK_SOURCE_WITH_FLAGS(_struct_name, _clk_name, _flags, _rate) \
clk_source_t _struct_name = \
{ \
	.rate = _rate, \
	.hw = \
	{ \
		.info = \
		{				\
			.flags = _flags, \
			.parents =	NULL, \
			.num_parents = 0, \
			.ops = &g_clk_source_ops, \
		} \
	} \
}
#endif

#define CLK_SOURCE(_struct_name, _clk_name, _rate) \
	CLK_SOURCE_WITH_FLAGS(_struct_name, _clk_name, 0, _rate)

extern const clk_hw_ops_t g_clk_source_ops;

#endif /* __CLK_SOURCE_H__ */
