/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _CCU_RESET_H_
#define _CCU_RESET_H_

#include "reset_common.h"

#define RESET_STATE_FIELD_VALUE_0

#ifdef RESET_STATE_FIELD_VALUE_0
#define RST_HW_ASSERT_VALUE 0
#define FIELD_VALUE_TO_RESET_STATUS(value) (!(value))
#else
#define RST_HW_ASSERT_VALUE 1
#define FIELD_VALUE_TO_RESET_STATUS(value) (value)
#endif

#define RST_HW_DEASSERT_VALUE (!RST_HW_ASSERT_VALUE)

typedef struct reset_hw
{
	uint16_t reg_offset;
	uint8_t bit_offset;
	rst_controller_id_t rc_id;
} reset_hw_t;

#define RESET_HW_ELEMENT(_id, _reg_offset, _bit_offset) [_id] = { _reg_offset, _bit_offset }

int ccu_rst_hw_set_ctrl_bit(reset_hw_t *rst_hw, int is_set);
int ccu_rst_hw_get_ctrl_bit(reset_hw_t *rst_hw, int *is_set);

static inline int ccu_rst_hw_assert(reset_hw_t *rst_hw)
{
	return ccu_rst_hw_set_ctrl_bit(rst_hw, RST_HW_ASSERT_VALUE);
}

static inline int ccu_rst_hw_deassert(reset_hw_t *rst_hw)
{
	return ccu_rst_hw_set_ctrl_bit(rst_hw, RST_HW_DEASSERT_VALUE);
}

static inline int ccu_rst_hw_get_status(reset_hw_t *rst_hw, int *status)
{
	int ret, is_set;

	ret = ccu_rst_hw_get_ctrl_bit(rst_hw, &is_set);
	if (ret)
		return ret;

	*status = FIELD_VALUE_TO_RESET_STATUS(is_set);
	return 0;
}

#endif /* _CCU_RESET_H_ */
