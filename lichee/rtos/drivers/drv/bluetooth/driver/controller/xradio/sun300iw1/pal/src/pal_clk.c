/*************************************************************************************************/
/*!
 *  \file
 *
 *  \brief      BT clk driver.
 *
 *  Copyright (c) 2018-2019 Arm Ltd. All Rights Reserved.
 *
 *  Copyright (c) 2019-2020 Packetcraft, Inc.
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */
/*************************************************************************************************/
#include "hal_clk.h"
#include "pal_clk.h"
#include "hal_reset.h"
#include "platform_prcm.h"

#define CCU_DCXO_CNT_REG                   (0x4a010510)
#define CCU_DIV32K_HALFCYCLE_TARGET_MASK   (0x000003ff)

void pal_clk_enable_ble_48m(void)
{
	hal_clk_t clk;
	hal_n_clk_get(AW_APP_CCU, CLK_APP_BUS_BT_CLK48M_GATE, &clk);
	hal_n_clk_enable(clk);
	hal_n_clk_put(clk);
}

void pal_clk_enable_ble_32m(void)
{
	hal_clk_t clk;
	hal_n_clk_get(AW_APP_CCU, CLK_APP_BUS_BT_CLK32M_GATE, &clk);
	hal_n_clk_enable(clk);
	hal_n_clk_put(clk);
}

void pal_clk_disable_ble_48m(void)
{
	hal_clk_t clk;
	hal_n_clk_get(AW_APP_CCU, CLK_APP_BUS_BT_CLK48M_GATE, &clk);
	hal_n_clk_disable(clk);
	hal_n_clk_put(clk);
}

void pal_clk_disable_ble_32m(void)
{
	hal_clk_t clk;
	hal_n_clk_get(AW_APP_CCU, CLK_APP_BUS_BT_CLK32M_GATE, &clk);
	hal_n_clk_disable(clk);
	hal_n_clk_put(clk);
}

void pal_clk_set_ble_sel_parent_losc_32k(void)
{
	hal_clk_t lf_sel_clk, ble_clk_32K_sel;

	hal_n_clk_get(AW_SRC_CCU, CLK_SRC_XO32K, &lf_sel_clk);
	hal_n_clk_get(AW_APP_CCU, CLK_APP_BT, &ble_clk_32K_sel);
	hal_n_clk_set_parent(ble_clk_32K_sel, lf_sel_clk);
	hal_n_clk_put(lf_sel_clk);
	hal_n_clk_put(ble_clk_32K_sel);
}

void pal_clk_set_ble_sel_parent_rccail_32k(void)
{
	hal_clk_t rccail32k, ble_clk_32K_sel;

	hal_n_clk_get(AW_SRC_CCU, CLK_SRC_RCCAL_32K, &rccail32k);
	hal_n_clk_get(AW_APP_CCU, CLK_APP_BT, &ble_clk_32K_sel);
	hal_n_clk_set_parent(rccail32k, ble_clk_32K_sel);
	hal_n_clk_put(rccail32k);
	hal_n_clk_put(ble_clk_32K_sel);
}

void pal_clk_enable_ble_div_32k(void)
{
	/* set the source clk of div_clk */
	hal_clk_t div_clk, div_clk_parent;
	uint32_t hosc_freq, div;

	hal_n_clk_get(AW_AON_CCU, CLK_AON_HOSC_DIV_32K, &div_clk_parent);
	hal_n_clk_get(AW_APP_CCU, CLK_APP_BT, &div_clk);
	hal_clk_set_parent(div_clk, div_clk_parent);
	//hal_n_clk_set_freq((hal_clk_t)CLK_AON_HOSC_DIV_32K, 32000);

	/* set div_clk to 32k */
	hal_n_clk_get_hosc_freq(&hosc_freq);
	div = hosc_freq / (32 * 1000) / 2 - 1;
	div &= CCU_DIV32K_HALFCYCLE_TARGET_MASK;
	HAL_MODIFY_REG(HAL_REG_32BIT(CCU_DCXO_CNT_REG), CCU_DIV32K_HALFCYCLE_TARGET_MASK, div);

	/* enable div clk */
	hal_n_clk_enable(div_clk);
	hal_n_clk_put(div_clk);
	hal_n_clk_put(div_clk_parent);
}

void pal_clk_disable_ble_div_32k(void)
{
	/* disable div clk */
	hal_clk_t div_clk;

	hal_n_clk_get(AW_AON_CCU, CLK_AON_HOSC_DIV_32K, &div_clk);
	hal_n_clk_disable(div_clk);
	hal_n_clk_put(div_clk);
}

uint32_t pal_clk_get_hosc_freq(void)
{
	uint32_t hosc_freq = 40000000; /* default 40M */
	hal_n_clk_get_hosc_freq(&hosc_freq);
	return hosc_freq;
}

