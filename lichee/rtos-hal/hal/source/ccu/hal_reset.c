/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#include "clk_core/clk_core.h"
#include "clk_core/ccu_reset.h"

int hal_rst_get(rst_controller_id_t rc_id, rst_id_t rst_id, hal_rst_t *rst)
{
	int ret;
	reset_hw_t *rst_hw = NULL;

	ret = clk_core_get_rst_hw(rc_id, rst_id, &rst_hw);
	if (ret)
		return ret;

	*rst = rst_hw;
	return 0;
}

int hal_rst_put(hal_rst_t rst)
{
	//currently do nothing.
	return 0;
}

int hal_rst_deassert(hal_rst_t rst)
{
	return ccu_rst_hw_deassert(rst);
}

int hal_rst_assert(hal_rst_t rst)
{
	return ccu_rst_hw_assert(rst);
}

int hal_rst_trigger_reset(hal_rst_t rst, uint32_t us)
{
	int ret = ccu_rst_hw_assert(rst);
	if (ret)
		return ret;

	rst_udelay(us);

	return ccu_rst_hw_deassert(rst);
}

int hal_rst_get_status(hal_rst_t rst, int *status)
{
	return ccu_rst_hw_get_status(rst, status);
}

