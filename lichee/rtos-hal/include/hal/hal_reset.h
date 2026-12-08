/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _HAL_RESET_H_
#define _HAL_RESET_H_

#include <aw_list.h>
#include <sunxi_hal_common.h>

#ifdef CONFIG_DRIVERS_CCU
#include <ccu/clk_core/reset_common.h>

int hal_rst_get(rst_controller_id_t rc_id, rst_id_t rst_id, hal_rst_t *rst);
int hal_rst_put(hal_rst_t rst);
int hal_rst_deassert(hal_rst_t rst);
int hal_rst_assert(hal_rst_t rst);
int hal_rst_trigger_reset(hal_rst_t rst, uint32_t us);
int hal_rst_get_status(hal_rst_t rst, int *status);


/* Provide legacy API */
struct reset_control {
	int legacy_struct;
};

static inline struct reset_control *hal_reset_control_get(hal_reset_type_t type, hal_reset_id_t id)
{
	int ret;
	hal_rst_t rst = NULL;

	ret = hal_rst_get(type, id, &rst);
	if (ret)
		return NULL;

	return rst;
}

static inline int hal_reset_control_put(struct reset_control *reset)
{
	return hal_rst_put(reset);
}

static inline int hal_reset_control_deassert(struct reset_control *reset)
{
	return hal_rst_deassert(reset);
}

static inline int hal_reset_control_assert(struct reset_control *reset)
{
	return hal_rst_assert(reset);
}

#define DEFAULT_RESET_ASSERT_TIME 10 /* unit: us */
static inline int hal_reset_control_reset(struct reset_control *reset)
{
	return hal_rst_trigger_reset(reset, DEFAULT_RESET_ASSERT_TIME);
}

static inline int hal_reset_control_status(struct reset_control *reset)
{
	int ret, status;
	ret = hal_rst_get_status(reset, &status);
	if (ret)
		return 1;

	return status;
}

#endif /* CONFIG_DRIVERS_CCU */

#endif
