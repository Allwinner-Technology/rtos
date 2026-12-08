/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#include <stdbool.h>

#include "cmd_util.h"
#include "cmd_wlan.h"
#include "cmd_ifconfig.h"
#ifdef CONFIG_XRADIO
#include "cmd_iperf.h"
#endif
#include "cmd_lmac.h"
#include "cmd_wlancmd.h"
#include <console.h>
#ifdef CONFIG_ETF
#include "cmd_etf.h"
#endif
#include "net_init.h"

/*
 * net commands
 */
static const struct cmd_data g_net_cmds[] = {
#ifndef CONFIG_ETF
	{ "mode",		cmd_wlan_mode_exec },
#ifdef CONFIG_WLAN_AP
	{ "ap", 		cmd_wlan_ap_exec },
#endif
#ifdef CONFIG_WLAN_STA
	{ "sta",		cmd_wlan_sta_exec },
#endif
#ifdef CONFIG_WLAN_MONITOR
	{ "monitor",	cmd_wlan_mon_exec },
#endif
	{ "ifconfig",	cmd_ifconfig_exec },
	{ "wlan",		cmd_wlan_exec },
#endif
};

static enum cmd_status cmd_net_exec(char *cmd)
{
	return cmd_exec(cmd, g_net_cmds, cmd_nitems(g_net_cmds));
}

static void xradio_net_exec(int argc, char *argv[])
{
	if ((wlan_get_init_status() == WLAN_STATUS_NO_INIT)) {
		net_core_init();
		wlan_set_init_status(WLAN_STATUS_INITED);
	}

	if (argc <= 1) {
		CMD_WRN("please input parameter.\n");
		return;
	}
	cmd2_main_exec(argc, argv, cmd_net_exec);
}

FINSH_FUNCTION_EXPORT_CMD(xradio_net_exec, net, xradio testcmd);
