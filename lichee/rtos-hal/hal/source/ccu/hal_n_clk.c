/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#include <hal_clk.h>
#include "clk_core/clk_core.h"

/* new API which provide uniform format with hal_n_clk_ prefix and better prototype */
int hal_n_clk_framework_init(void)
{
	return clk_core_init();
}

int hal_n_clk_get(clk_controller_id_t cc_id, clk_id_t clk_id, hal_clk_t *clk)
{
	int ret;
	clk_t *clk_tmp;

	ret = clk_core_get_clk(cc_id, clk_id, &clk_tmp);
	if (ret)
		return ret;

	*clk = clk_tmp;
	return 0;
}

int hal_n_clk_put(hal_clk_t clk)
{
	return clk_core_put_clk(clk);
}

int hal_n_clk_enable(hal_clk_t clk)
{
	return clk_core_enable_clk(clk);
}

int hal_n_clk_disable(hal_clk_t clk)
{
	return clk_core_disable_clk(clk);
}

int hal_n_clk_get_enable_state(hal_clk_t clk, int *is_enabled)
{
	return clk_core_get_enable_state(clk, is_enabled);
}

int hal_n_clk_set_parent(hal_clk_t clk, hal_clk_t parent)
{
	return clk_core_set_parent(clk, parent);
}

int hal_n_clk_get_parent(hal_clk_t clk, hal_clk_t *parent)
{
	return clk_core_get_parent(clk, (clk_t **)parent);
}

int hal_n_clk_set_freq(hal_clk_t clk, uint32_t freq)
{
	return clk_core_set_freq(clk, freq);
}

int hal_n_clk_get_freq(hal_clk_t clk, uint32_t *freq)
{
	return clk_core_get_freq(clk, freq);
}

int hal_n_clk_round_freq(hal_clk_t clk, uint32_t *freq)
{
	return clk_core_round_freq(clk, freq);
}

int hal_n_clk_get_name(hal_clk_t clk, const char **name)
{
	*name = clk_hw_get_name(clk_to_hw(clk));
	return 0;
}

int hal_n_clk_get_id_info(hal_clk_t clk, clk_controller_id_t *cc_id, clk_id_t *clk_id)
{
	clk_t *clk_tmp = clk;
	*cc_id = clk_tmp->cc_id;
	*clk_id = clk_tmp->clk_id;
	return 0;
}

int hal_n_clk_get_hosc_freq(uint32_t *freq)
{
	int ret;
	hal_clk_t clk;
	clk_controller_id_t cc_id;
	clk_id_t clk_id;

	cc_id = PLAT_HIGH_FREQ_CRYSTAL_CC_ID;
	clk_id = PLAT_HIGH_FREQ_CRYSTAL_CLK_ID;
	ret = hal_n_clk_get(cc_id, clk_id, &clk);
	if (ret)
		return ret;

	ret = hal_n_clk_get_freq(clk, freq);
	if (ret)
		return ret;

	return 0;
}


#include <console.h>

static int cmd_show_all_clk(int argc, char *argv[])
{
	clk_core_show_all_clk();
    return 0;
}
FINSH_FUNCTION_EXPORT_CMD(cmd_show_all_clk, clk_dump, show all clock info);

