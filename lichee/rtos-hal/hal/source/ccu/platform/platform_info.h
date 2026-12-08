/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */



#ifndef __PLATFORM_CCU_INFO_H__
#define __PLATFORM_CCU_INFO_H__

/*
 These clock controllers below is not exist in every platform!
 Please reference the implemention of specific platform when
 you define the g_clk_controller_arr array.
 */
extern struct clk_controller g_src_ccu;
extern struct clk_controller g_aon_ccu;
extern struct clk_controller g_prcm_ccu;
extern struct clk_controller g_app_ccu;
extern struct clk_controller g_rtc_ccu;

#if defined(CONFIG_ARCH_SUN55IW6)
static struct clk_controller *g_clk_controller_arr[] =
{
	&g_src_ccu,
	NULL,
	&g_app_ccu,
	&g_prcm_ccu,
};
#endif

#if defined(CONFIG_ARCH_SUN300IW1)
static struct clk_controller *g_clk_controller_arr[] =
{
	&g_src_ccu,
	&g_aon_ccu,
	&g_app_ccu,
	&g_rtc_ccu,
};
#endif

#endif /* __PLATFORM_CCU_INFO_H__ */
