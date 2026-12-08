/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */



#include "platform_common.h"

#include "../clk_core/clk_core.h"
#include "platform_info.h"

clk_controller_t *platform_get_controller(uint32_t id)
{
	if (id >= ARRAY_SIZE(g_clk_controller_arr))
		return NULL;

	return g_clk_controller_arr[id];
}

