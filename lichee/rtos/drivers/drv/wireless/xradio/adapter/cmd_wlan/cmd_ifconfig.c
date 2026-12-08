/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#include "lwip/inet.h"

#include "cmd_util.h"
#include "../net_ctrl/net_ctrl.h"

enum cmd_status cmd_ifconfig_exec(char *cmd)
{
	struct netif *nif = g_wlan_netif;

#ifdef CONFIG_STA_SOFTAP_COEXIST
	int argc;
	char *argv[3];
	argc = cmd_parse_argv(cmd, argv, cmd_nitems(argv));
	if (argc == 0) {
		CMD_ERR("invalid argument '%s'\n", cmd);
		return CMD_STATUS_INVALID_ARG;
	}
	if (argc == 2 && cmd_strcmp(argv[0], "ap") == 0) {
		nif = g_wlan_ap_netif;
		cmd += cmd_strlen("ap ");
	}
#endif

	if (nif == NULL) {
		return CMD_STATUS_FAIL;
	}

	if (cmd_strcmp(cmd, "status") == 0) {
		if (NET_IS_IP4_VALID(nif) && netif_is_link_up(nif)) {
			char address[16];
			char gateway[16];
			char netmask[16];
			inet_ntoa_r(nif->ip_addr, address, sizeof(address));
			inet_ntoa_r(nif->gw, gateway, sizeof(gateway));
			inet_ntoa_r(nif->netmask, netmask, sizeof(netmask));
			cmd_write_respond(CMD_STATUS_OK, "%c%c%d up, "
				              "address:%s gateway:%s netmask:%s",
			                  nif->name[0], nif->name[1], nif->num,
			                  address, gateway, netmask);
		} else {
			cmd_write_respond(CMD_STATUS_OK, "%c%c%d down",
			                  nif->name[0], nif->name[1], nif->num);
		}
#if (!defined(CONFIG_LWIP_V1) && LWIP_IPV6)
		if (netif_is_link_up(nif)) {
			int i;
			for (i = 0; i < LWIP_IPV6_NUM_ADDRESSES; ++i) {
				if (ip6_addr_isvalid(netif_ip6_addr_state(nif, i))) {
					CMD_LOG(1, "IPv6 addr [%d]: %s\n",
					        i, inet6_ntoa(nif->ip6_addr[i]));
				}
			}
		}
#endif /* (!defined(CONFIG_LWIP_V1) && LWIP_IPV6) */
		return CMD_STATUS_ACKED;
	} else if (cmd_strcmp(cmd, "up") == 0) {
		net_config(nif, 1);
	} else if (cmd_strcmp(cmd, "down") == 0) {
		net_config(nif, 0);
	} else {
		CMD_ERR("invalid argument '%s'\n", cmd);
		return CMD_STATUS_INVALID_ARG;
	}

	return CMD_STATUS_OK;
}
