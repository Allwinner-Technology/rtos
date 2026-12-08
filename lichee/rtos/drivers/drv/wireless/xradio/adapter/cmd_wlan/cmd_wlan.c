/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


/*
 * net mode <mode>
 *         - net mode sta
 *         - net mode ap
 *         - net mode mon
 */

/*
 * net sta config <ssid> [psk]
 *         - net sta config ssid_example
 *         - net sta config ssid_example psk_example [NOWPA3]
 *
 * net sta set <field> <value>
 *         - net sta set ssid ssid_example
 *         - net sta set psk psk_example
 *         - net sta set wep_key0 wep_key_example
 *         - net sta set wep_key1 wep_key_example
 *         - net sta set wep_key2 wep_key_example
 *         - net sta set wep_key3 wep_key_example
 *         - net sta set wep_key_index <0, 1, 2, 3>
 *         - net sta set key_mgmt {WPA-PSK, WPA-PSK-SHA256, SAE, NONE}
 *         - net sta set pairwise {CCMP, TKIP, WEP40, WEP104, NONE}
 *         - net sta set group {CCMP, TKIP, WEP40, WEP104, NONE}
 *         - net sta set group_mgmt {AES-128-CMAC}
 *         - net sta set proto {WPA, RSN}
 *         - net sta set auth_alg {OPEN, SHARED}
 *         - net sta set ieee80211w <0, 1, 2>
 *         - net sta set ptk_rekey <seconds>
 *         - net sta set scan_ssid (0, 1)
 *
 * net sta get <field>
 *         - net sta get ssid
 *         - net sta get psk
 *         - net sta get wep_key0
 *         - net sta get wep_key1
 *         - net sta get wep_key2
 *         - net sta get wep_key3
 *         - net sta get wep_key_index
 *         - net sta get key_mgmt
 *         - net sta get pairwise
 *         - net sta get group
 *         - net sta get group_mgmt
 *         - net sta get proto
 *         - net sta get auth_alg
 *         - net sta get ieee80211w
 *         - net sta get ptk_rekey
 *         - net sta get scan_ssid
 *
 * net sta enable
 * net sta disable
 *
 * net sta scan once
 * net sta scan result_num
 * net sta scan result <num>
 * net sta scan interval <sec>
 * net sta bss max count <num>
 * net sta bss flush <age>
 *
 * net sta connect
 * net sta disconnect
 * net sta state
 * net sta ap
 *
 * net sta genpsk <ssid> <passphrase>
 *
 * net sta wps pbc
 * net sta wps pin get
 * net sta wps pin set <pin>
 */

/*
 * net ap config <ssid> [psk]
 *         - net ap config ssid_example
 *         - net ap config ssid_example psk_example
 *
 * net ap set <field> <value>
 *         - net ap set ssid ssid_example
 *         - net ap set psk psk_example
 *         - net ap set key_mgmt {WPA-PSK, NONE}
 *         - net ap set wpa {CCMP, TKIP, NONE}
 *         - net ap set rsn {CCMP, TKIP, NONE}
 *         - net ap set proto <NONE, {WPA, RSN}>
 *         - net ap set auth_alg {OPEN}
 *         - net ap set group_rekey <seconds>
 *         - net ap set strict_rekey <0, 1>
 *         - net ap set gmk_rekey <seconds>
 *         - net ap set ptk_rekey <seconds>
 *         - net ap set hw_mode <b, g>
 *         - net ap set 80211n <0, 1>
 *         - net ap set channel <1 ~ 13>
 *         - net ap set beacon_int <15 ~ 65535>
 *         - net ap set dtim <1 ~ 255>
 *         - net ap set max_num_sta <num>
 *
 * net ap get <field>
 *         - net ap get ssid
 *         - net ap get psk
 *         - net ap get key_mgmt
 *         - net ap get wpa
 *         - net ap get rsn
 *         - net ap get proto
 *         - net ap get auth_alg
 *         - net ap get group_rekey
 *         - net ap get strict_rekey
 *         - net ap get gmk_rekey
 *         - net ap get ptk_rekey
 *         - net ap get hw_mode
 *         - net ap get 80211n
 *         - net ap get channel
 *         - net ap get beacon_int
 *         - net ap get dtim
 *         - net ap get max_num_sta
 *
 * net ap enable
 * net ap reload
 * net ap disable
 *
 * net ap sta num
 * net ap sta info <num>
 *
 * net ap scan once
 * net ap scan result_num
 * net ap scan result <num>
 */

#include "cmd_util.h"
#include "net/wlan/wlan.h"
#include "net/wlan/wlan_defs.h"
#include "../net_ctrl/net_ctrl.h"
#include "sysinfo/sysinfo.h"
#include "net/wlan/wlan.h"
#if (defined CONFIG_ARCH_SUN300IW1)
#include "kernel/os/os_stby.h"
#endif

#define CMD_WLAN_MAX_BSS_CNT    50

#ifndef MAC2STR
#define MAC2STR(a) (a)[0], (a)[1], (a)[2], (a)[3], (a)[4], (a)[5]
#define MACSTR "%02x:%02x:%02x:%02x:%02x:%02x"
#endif

extern int hwaddr_aton(const char *txt, uint8_t *addr);

static const char *g_wlan_mode_str[WLAN_MODE_NUM] = {
	[WLAN_MODE_STA]     = "station",
	[WLAN_MODE_HOSTAP]  = "hostap",
	[WLAN_MODE_MONITOR] = "monitor",
};

#ifdef CONFIG_WLAN_STA
static enum cmd_status cmd_wlan_mode_sta_exec(char *cmd)
{
	net_switch_mode(WLAN_MODE_STA);
	return CMD_STATUS_ACKED;
}
#endif

#ifdef CONFIG_WLAN_AP
static enum cmd_status cmd_wlan_mode_ap_exec(char *cmd)
{
	net_switch_mode(WLAN_MODE_HOSTAP);
	return CMD_STATUS_ACKED;
}
#endif

#ifdef CONFIG_WLAN_MONITOR
static enum cmd_status cmd_wlan_mode_mon_exec(char *cmd)
{
	net_switch_mode(WLAN_MODE_MONITOR);
	return CMD_STATUS_ACKED;
}
#endif

static enum cmd_status cmd_wlan_mode_help_exec(char *cmd);

static const struct cmd_data g_wlan_mode_cmds[] = {
#ifdef CONFIG_WLAN_STA
	{ "sta",    cmd_wlan_mode_sta_exec,  CMD_DESC("sta mode") },
#endif
#ifdef CONFIG_WLAN_AP
	{ "ap",     cmd_wlan_mode_ap_exec,   CMD_DESC("ap mode") },
#endif
#ifdef CONFIG_WLAN_MONITOR
	{ "mon",    cmd_wlan_mode_mon_exec,  CMD_DESC("monitor mode") },
#endif
	{ "help",   cmd_wlan_mode_help_exec, CMD_DESC(CMD_HELP_DESC) },
};

static enum cmd_status cmd_wlan_mode_help_exec(char *cmd)
{
	return cmd_help_exec(g_wlan_mode_cmds, cmd_nitems(g_wlan_mode_cmds), 8);
}

enum cmd_status cmd_wlan_mode_exec(char *cmd)
{
	enum wlan_mode cur_mode/*, new_mode*/;
	const char *mode_str;

	if (cmd_strcmp(cmd, "") == 0) {
		cur_mode = wlan_if_get_mode(g_wlan_netif);
		if (cur_mode < WLAN_MODE_NUM) {
			mode_str = g_wlan_mode_str[cur_mode];
		} else {
			mode_str = "invalid";
		}
		cmd_write_respond(CMD_STATUS_OK, "%s", mode_str);
		return CMD_STATUS_ACKED;
	}

	cmd_write_respond(CMD_STATUS_OK, "OK");
	return cmd_exec(cmd, g_wlan_mode_cmds, cmd_nitems(g_wlan_mode_cmds));
}

/* wpas parse */

static int cmd_wpas_parse_int(const char *value, int min, int max, int *dst)
{
	int val;
	char *end;

	val = cmd_strtol(value, &end, 0);
	if (*end) {
		CMD_ERR("Invalid number '%s'", value);
		return -1;
	}

	if (val < min || val > max) {
		CMD_ERR("out of range value %d (%s), range is [%d, %d]\n",
			 val, value, min, max);
		return -1;
	}

	*dst = val;
	return 0;
}

static int cmd_wpas_parse_key_mgmt(const char *value)
{
	int val = 0, last, errors = 0;
	char *start, *end, *buf;

	buf = cmd_strdup(value);
	if (buf == NULL)
		return -1;
	start = buf;

	while (*start != '\0') {
		while (*start == ' ' || *start == '\t')
			start++;
		if (*start == '\0')
			break;
		end = start;
		while (*end != ' ' && *end != '\t' && *end != '\0')
			end++;
		last = *end == '\0';
		*end = '\0';
		if (cmd_strcmp(start, "WPA-PSK") == 0)
			val |= WPA_KEY_MGMT_PSK;
		else if (cmd_strcmp(start, "WPA-EAP") == 0)
			val |= WPA_KEY_MGMT_IEEE8021X;
		else if (cmd_strcmp(start, "IEEE8021X") == 0)
			val |= WPA_KEY_MGMT_IEEE8021X_NO_WPA;
		else if (cmd_strcmp(start, "NONE") == 0)
			val |= WPA_KEY_MGMT_NONE;
		else if (cmd_strcmp(start, "WPA-NONE") == 0)
			val |= WPA_KEY_MGMT_WPA_NONE;
		else if (cmd_strcmp(start, "WPA-PSK-SHA256") == 0)
			val |= WPA_KEY_MGMT_PSK_SHA256;
		else if (cmd_strcmp(start, "SAE") == 0)
			val |= WPA_KEY_MGMT_SAE;
		else {
			CMD_DBG("Invalid key_mgmt '%s'", start);
			errors++;
		}

		if (last)
			break;
		start = end + 1;
	}
	cmd_free(buf);

	if (val == 0) {
		CMD_DBG("No key_mgmt values configured\n");
		errors++;
	}

	CMD_DBG("key_mgmt: 0x%x\n", val);
	return errors ? -1 : val;
}

static int cmd_wpas_parse_cipher(const char *value)
{
	int val = 0, last;
	char *start, *end, *buf;

	buf = cmd_strdup(value);
	if (buf == NULL)
		return -1;
	start = buf;

	while (*start != '\0') {
		while (*start == ' ' || *start == '\t')
			start++;
		if (*start == '\0')
			break;
		end = start;
		while (*end != ' ' && *end != '\t' && *end != '\0')
			end++;
		last = *end == '\0';
		*end = '\0';
		if (cmd_strcmp(start, "CCMP-256") == 0)
			val |= WPA_CIPHER_CCMP_256;
		else if (cmd_strcmp(start, "GCMP-256") == 0)
			val |= WPA_CIPHER_GCMP_256;
		else if (cmd_strcmp(start, "CCMP") == 0)
			val |= WPA_CIPHER_CCMP;
		else if (cmd_strcmp(start, "GCMP") == 0)
			val |= WPA_CIPHER_GCMP;
		else if (cmd_strcmp(start, "TKIP") == 0)
			val |= WPA_CIPHER_TKIP;
		else if (cmd_strcmp(start, "WEP104") == 0)
			val |= WPA_CIPHER_WEP104;
		else if (cmd_strcmp(start, "WEP40") == 0)
			val |= WPA_CIPHER_WEP40;
		else if (cmd_strcmp(start, "NONE") == 0)
			val |= WPA_CIPHER_NONE;
		else if (cmd_strcmp(start, "GTK_NOT_USED") == 0)
			val |= WPA_CIPHER_GTK_NOT_USED;
		else if (cmd_strcmp(start, "AES-128-CMAC") == 0)
			val |= WPA_CIPHER_AES_128_CMAC;
		else if (cmd_strcmp(start, "BIP-GMAC-128") == 0)
			val |= WPA_CIPHER_BIP_GMAC_128;
		else if (cmd_strcmp(start, "BIP-GMAC-256") == 0)
			val |= WPA_CIPHER_BIP_GMAC_256;
		else if (cmd_strcmp(start, "BIP-CMAC-256") == 0)
			val |= WPA_CIPHER_BIP_CMAC_256;
		else {
			cmd_free(buf);
			return -1;
		}

		if (last)
			break;
		start = end + 1;
	}
	cmd_free(buf);

	return val;
}

static int cmd_wpas_parse_proto(const char *value)
{
	int val = 0, last, errors = 0;
	char *start, *end, *buf;

	buf = cmd_strdup(value);
	if (buf == NULL)
		return -1;
	start = buf;

	while (*start != '\0') {
		while (*start == ' ' || *start == '\t')
			start++;
		if (*start == '\0')
			break;
		end = start;
		while (*end != ' ' && *end != '\t' && *end != '\0')
			end++;
		last = *end == '\0';
		*end = '\0';

		if (cmd_strcmp(start, "WPA") == 0)
			val |= WPA_PROTO_WPA;
		else if (cmd_strcmp(start, "RSN") == 0 ||
		         cmd_strcmp(start, "WPA2") == 0)
			val |= WPA_PROTO_RSN;
		else if (cmd_strcmp(start, "OSEN") == 0)
			val |= WPA_PROTO_OSEN;
		else if (cmd_strcmp(start, "NONE") == 0) {
			val = 0; /* for softAP work on open mode. */
			break;
		} else {
			CMD_DBG("Invalid proto '%s'\n", start);
			errors++;
		}

		if (last)
			break;
		start = end + 1;
	}
	cmd_free(buf);
	CMD_DBG("proto: 0x%x\n", val);
	return errors ? -1 : val;
}

static int cmd_wpas_parse_auth_alg(const char *value)
{
	int val = 0, last, errors = 0;
	char *start, *end, *buf;

	buf = cmd_strdup(value);
	if (buf == NULL)
		return -1;
	start = buf;

	while (*start != '\0') {
		while (*start == ' ' || *start == '\t')
			start++;
		if (*start == '\0')
			break;
		end = start;
		while (*end != ' ' && *end != '\t' && *end != '\0')
			end++;
		last = *end == '\0';
		*end = '\0';
		if (cmd_strcmp(start, "OPEN") == 0)
			val |= WPA_AUTH_ALG_OPEN;
		else if (cmd_strcmp(start, "SHARED") == 0)
			val |= WPA_AUTH_ALG_SHARED;
		else if (cmd_strcmp(start, "LEAP") == 0)
			val |= WPA_AUTH_ALG_LEAP;
		else if (cmd_strcmp(start, "SAE") == 0)
			val |= WPA_AUTH_ALG_SAE;
		else if (cmd_strcmp(start, "AUTO") == 0) {
			val = WPA_AUTH_ALG_AUTO; /* automatic selection */
			break;
		} else {
			CMD_DBG("Invalid auth_alg '%s'\n", start);
			errors++;
		}

		if (last)
			break;
		start = end + 1;
	}
	cmd_free(buf);
	CMD_DBG("auth_alg: 0x%x\n", val);
	return errors ? -1 : val;
}

static __inline void cmd_wlan_print_ap(wlan_sta_ap_t *ap)
{
	CMD_LOG(1, "%02x:%02x:%02x:%02x:%02x:%02x  ssid=%-32.32s  "
	    "status=0x%x  beacon_int=%d  freq=%d  channel=%u  rssi=%d  level=%d  "
	    "flags=%#010x  wpa_key_mgmt=%#010x  wpa_cipher=%#010x  "
	    "rsn_key_mgmt=%#010x  rsn_cipher=%#010x\n",
	    ap->bssid[0], ap->bssid[1],
	    ap->bssid[2], ap->bssid[3],
	    ap->bssid[4], ap->bssid[5],
	    ap->ssid.ssid,
	    ap->status,
	    ap->beacon_int,
	    ap->freq,
	    ap->channel,
	    ap->rssi,
	    ap->level,
	    ap->wpa_flags,
	    ap->wpa_key_mgmt,
	    ap->wpa_cipher,
	    ap->rsn_key_mgmt,
	    ap->rsn_cipher
	    );
}


static void cmd_wlan_print_scan_results(wlan_sta_scan_results_t *results)
{
	int i;

	for (i = 0; i < results->num; ++i) {
		CMD_LOG(1, "\n%02d:  ", i + 1);
		cmd_wlan_print_ap(&results->ap[i]);
	}
}

#ifdef CONFIG_WLAN_STA
/* @return
 *   -2: CMD_STATUS_INVALID_ARG
 *   -1: CMD_STATUS_FAIL
 *    0: CMD_STATUS_OK
 */
static int cmd_wlan_sta_set(char *cmd)
{
	char *value;
	wlan_sta_config_t config;

	if (cmd_strncmp(cmd, "wep_key", 7) == 0) {
		if (cmd[7] == '0') {
			config.field = WLAN_STA_FIELD_WEP_KEY0;
		} else if (cmd[7] == '1') {
			config.field = WLAN_STA_FIELD_WEP_KEY1;
		} else if (cmd[7] == '2') {
			config.field = WLAN_STA_FIELD_WEP_KEY2;
		} else if (cmd[7] == '3') {
			config.field = WLAN_STA_FIELD_WEP_KEY3;
		} else {
			return -2;
		}

		if (cmd[8] == ' ') {
			cmd_strlcpy((char *)config.u.wep_key, &cmd[9], sizeof(config.u.wep_key));
		} else if (cmd[8] == '\0') {
			config.u.wep_key[0] = '\0'; /* clear wep key */
		} else {
			return -2;
		}
		return wlan_sta_set_config(&config);
	}

	value = cmd_strchr(cmd, ' ');
	if (value == NULL)
		return -2;
	*value++ = '\0';

	config.field = WLAN_STA_FIELD_NUM;

	if (cmd_strcmp(cmd, "ssid") == 0) {
		uint8_t ssid_len = cmd_strlen(value);
		if ((ssid_len >= 0) && (ssid_len <= WLAN_SSID_MAX_LEN)) {
			config.field = WLAN_STA_FIELD_SSID;
			cmd_memcpy(config.u.ssid.ssid, value, ssid_len);
			config.u.ssid.ssid_len = ssid_len;
		}
	} else if (cmd_strcmp(cmd, "psk") == 0) {
		config.field = WLAN_STA_FIELD_PSK;
		cmd_strlcpy((char *)config.u.psk, value, sizeof(config.u.psk));
	} else if (cmd_strcmp(cmd, "wep_key_index") == 0) {
		int index;
		if (cmd_wpas_parse_int(value, 0, 3, &index) == 0) {
			config.field = WLAN_STA_FIELD_WEP_KEY_INDEX;
			config.u.wep_tx_keyidx = index;
		}
	} else if (cmd_strcmp(cmd, "key_mgmt") == 0) {
		int key_mgmt = cmd_wpas_parse_key_mgmt(value);
		if (key_mgmt > 0) {
			config.field = WLAN_STA_FIELD_KEY_MGMT;
			config.u.key_mgmt = key_mgmt;
		}
	} else if (cmd_strcmp(cmd, "pairwise") == 0) {
		int pairwise_cipher = cmd_wpas_parse_cipher(value);
		if (pairwise_cipher > 0) {
			config.field = WLAN_STA_FIELD_PAIRWISE_CIPHER;
			config.u.pairwise_cipher = pairwise_cipher;
		}
	} else if (cmd_strcmp(cmd, "group") == 0) {
		int group_cipher = cmd_wpas_parse_cipher(value);
		if (group_cipher > 0) {
			config.field = WLAN_STA_FIELD_GROUP_CIPHER;
			config.u.group_cipher = group_cipher;
		}
	} else if (cmd_strcmp(cmd, "group_mgmt") == 0) {
		int group_mgmt_cipher = cmd_wpas_parse_cipher(value);
		if (group_mgmt_cipher > 0) {
			config.field = WLAN_STA_FIELD_GROUP_MGMT_CIPHER;
			config.u.group_mgmt_cipher = group_mgmt_cipher;
		}
	} else if (cmd_strcmp(cmd, "proto") == 0) {
		int proto = cmd_wpas_parse_proto(value);
		if (proto >= 0) {
			config.field = WLAN_STA_FIELD_PROTO;
			config.u.proto = proto;
		}
	} else if (cmd_strcmp(cmd, "auth_alg") == 0) {
		int auth_alg = cmd_wpas_parse_auth_alg(value);
		if (auth_alg > 0) {
			config.field = WLAN_STA_FIELD_AUTH_ALG;
			config.u.auth_alg = auth_alg;
		}
	} else if (cmd_strcmp(cmd, "ieee80211w") == 0) {
		int ieee80211w;
		if (cmd_wpas_parse_int(value, 0, 2, &ieee80211w) == 0) {
			config.field = WLAN_STA_FIELD_IEEE80211W;
			config.u.ieee80211w = ieee80211w;
		}
	} else if (cmd_strcmp(cmd, "ptk_rekey") == 0) {
		int sec;
		if (cmd_wpas_parse_int(value, 0, INT32_MAX, &sec) == 0) {
			config.field = WLAN_STA_FIELD_WPA_PTK_REKEY;
			config.u.wpa_ptk_rekey = sec;
		}
	} else if (cmd_strcmp(cmd, "scan_ssid") == 0) {
		int enable;
		if (cmd_wpas_parse_int(value, 0, 1, &enable) == 0) {
			config.field = WLAN_STA_FIELD_SCAN_SSID;
			config.u.scan_ssid = enable;
		}
	} else if (cmd_strcmp(cmd, "bssid") == 0) {
		uint8_t bssid[WLAN_MAC_ADDR_LEN];
		config.field = WLAN_STA_FIELD_BSSID;
		if (value[0] == '\0' || cmd_strcmp(value, "\"\"") == 0 ||
		    cmd_strcmp(value, "any") == 0) {
			config.u.bssid.bssid_set = 0;
			CMD_DBG("BSSID any\n");
		} else {
			if (hwaddr_aton(value, bssid)) {
				CMD_DBG("Invalid BSSID '%s'\n", value);
				return -2;
			}
			cmd_memcpy(config.u.bssid.bssid, bssid, WLAN_MAC_ADDR_LEN);
			config.u.bssid.bssid_set = 1;
		}
	}

	if (config.field < WLAN_STA_FIELD_NUM)
		return wlan_sta_set_config(&config);

	CMD_ERR("invalid arg '%s %s'\n", cmd, value);
	return -2;
}

/* @return
 *   -2: CMD_STATUS_INVALID_ARG
 *   -1: CMD_STATUS_FAIL
 *    0: CMD_STATUS_OK
 */
static int cmd_wlan_sta_get(char *cmd)
{
	wlan_sta_config_t config;
	cmd_memset(&config, 0, sizeof(config));

	if (cmd_strcmp(cmd, "ssid") == 0) {
		config.field = WLAN_STA_FIELD_SSID;
	} else if (cmd_strcmp(cmd, "psk") == 0) {
		config.field = WLAN_STA_FIELD_PSK;
	} else if (cmd_strcmp(cmd, "wep_key0") == 0) {
		config.field = WLAN_STA_FIELD_WEP_KEY0;
	} else if (cmd_strcmp(cmd, "wep_key1") == 0) {
		config.field = WLAN_STA_FIELD_WEP_KEY1;
	} else if (cmd_strcmp(cmd, "wep_key2") == 0) {
		config.field = WLAN_STA_FIELD_WEP_KEY2;
	} else if (cmd_strcmp(cmd, "wep_key3") == 0) {
		config.field = WLAN_STA_FIELD_WEP_KEY3;
	} else if (cmd_strcmp(cmd, "wep_key_index") == 0) {
		config.field = WLAN_STA_FIELD_WEP_KEY_INDEX;
	} else if (cmd_strcmp(cmd, "key_mgmt") == 0) {
		config.field = WLAN_STA_FIELD_KEY_MGMT;
	} else if (cmd_strcmp(cmd, "pairwise") == 0) {
		config.field = WLAN_STA_FIELD_PAIRWISE_CIPHER;
	} else if (cmd_strcmp(cmd, "group") == 0) {
		config.field = WLAN_STA_FIELD_GROUP_CIPHER;
	} else if (cmd_strcmp(cmd, "group_mgmt") == 0) {
		config.field = WLAN_STA_FIELD_GROUP_MGMT_CIPHER;
	} else if (cmd_strcmp(cmd, "proto") == 0) {
		config.field = WLAN_STA_FIELD_PROTO;
	} else if (cmd_strcmp(cmd, "auth_alg") == 0) {
		config.field = WLAN_STA_FIELD_AUTH_ALG;
	} else if (cmd_strcmp(cmd, "ieee80211w") == 0) {
		config.field = WLAN_STA_FIELD_IEEE80211W;
	} else if (cmd_strcmp(cmd, "ptk_rekey") == 0) {
		config.field = WLAN_STA_FIELD_WPA_PTK_REKEY;
	} else if (cmd_strcmp(cmd, "scan_ssid") == 0) {
		config.field = WLAN_STA_FIELD_SCAN_SSID;
	} else if (cmd_strcmp(cmd, "bssid") == 0) {
		config.field = WLAN_STA_FIELD_BSSID;
	} else {
		CMD_ERR("invalid arg '%s'\n", cmd);
		return -2;
	}

	if (wlan_sta_get_config(&config) != 0) {
		CMD_ERR("get config failed\n");
		return -1;
	}

	if (config.field == WLAN_STA_FIELD_SSID) {
		CMD_LOG(1, "ssid: %.32s\n", config.u.ssid.ssid);
	} else if (config.field == WLAN_STA_FIELD_PSK) {
		CMD_LOG(1, "psk: %s\n", config.u.psk);
	} else if (config.field == WLAN_STA_FIELD_WEP_KEY0) {
		CMD_LOG(1, "wep_key0: %s\n", config.u.wep_key);
	} else if (config.field == WLAN_STA_FIELD_WEP_KEY1) {
		CMD_LOG(1, "wep_key1: %s\n", config.u.wep_key);
	} else if (config.field == WLAN_STA_FIELD_WEP_KEY2) {
		CMD_LOG(1, "wep_key2: %s\n", config.u.wep_key);
	} else if (config.field == WLAN_STA_FIELD_WEP_KEY3) {
		CMD_LOG(1, "wep_key3: %s\n", config.u.wep_key);
	} else if (config.field == WLAN_STA_FIELD_WEP_KEY_INDEX) {
		CMD_LOG(1, "wep_key_index: %d\n", config.u.wep_tx_keyidx);
	} else if (config.field == WLAN_STA_FIELD_KEY_MGMT) {
		CMD_LOG(1, "key_mgmt: %#06x\n", config.u.key_mgmt);
	} else if (config.field == WLAN_STA_FIELD_PAIRWISE_CIPHER) {
		CMD_LOG(1, "pairwise_cipher: %#06x\n", config.u.pairwise_cipher);
	} else if (config.field == WLAN_STA_FIELD_GROUP_CIPHER) {
		CMD_LOG(1, "group_cipher: %#06x\n", config.u.group_cipher);
	} else if (config.field == WLAN_STA_FIELD_GROUP_MGMT_CIPHER) {
		CMD_LOG(1, "group_mgmt_cipher: %#06x\n", config.u.group_mgmt_cipher);
	} else if (config.field == WLAN_STA_FIELD_PROTO) {
		CMD_LOG(1, "proto: %#06x\n", config.u.proto);
	} else if (config.field == WLAN_STA_FIELD_AUTH_ALG) {
		CMD_LOG(1, "auth_alg: %#06x\n", config.u.auth_alg);
	} else if (config.field == WLAN_STA_FIELD_IEEE80211W) {
		CMD_LOG(1, "ieee80211w: %d\n", config.u.ieee80211w);
	} else if (config.field == WLAN_STA_FIELD_WPA_PTK_REKEY) {
		CMD_LOG(1, "ptk_rekey: %d\n", config.u.wpa_ptk_rekey);
	} else if (config.field == WLAN_STA_FIELD_SCAN_SSID) {
		CMD_LOG(1, "scan_ssid: %d\n", config.u.scan_ssid);
	} else if (config.field == WLAN_STA_FIELD_BSSID) {
		char value[20];
		if (!config.u.bssid.bssid_set) {
			CMD_LOG(1, "no bssid set\n");
			return -1;
		}
		cmd_snprintf(value, 20, MACSTR, MAC2STR(config.u.bssid.bssid));
		value[20 - 1] = '\0';
		CMD_LOG(1, "bssid: %s\n", value);
	}

	return 0;
}

static enum cmd_status cmd_wlan_sta_config_exec(char *cmd)
{
// R328 do not support it, TODO: R328 feat it
#if defined(CONFIG_ARCH_SUN20IW2P1) || defined(CONFIG_ARCH_SUN300IW1P1)
	int ret;
	int argc;
	uint32_t flag;
	char *argv[4];

	argc = cmd_parse_argv(cmd, argv, cmd_nitems(argv));
	if (argc == 0) {
		return -2;
	}

	if (argc == 3 && cmd_strcmp(argv[2], "NOWPA3") == 0) {
		flag = 0;
	} else {
		flag = WLAN_STA_CONF_FLAG_WPA3;
	}

	ret = wlan_sta_config((uint8_t *)argv[0], cmd_strlen(argv[0]),
	                      (uint8_t *)argv[1], flag);

	return ret;
#else
	return 0;
#endif
}

static enum cmd_status cmd_wlan_sta_set_exec(char *cmd)
{
	return cmd_wlan_sta_set(cmd);
}

static enum cmd_status cmd_wlan_sta_get_exec(char *cmd)
{
	return cmd_wlan_sta_get(cmd);
}

static enum cmd_status cmd_wlan_sta_enable_exec(char *cmd)
{
	return wlan_sta_enable();
}

static enum cmd_status cmd_wlan_sta_disable_exec(char *cmd)
{
	return wlan_sta_disable();
}

static enum cmd_status cmd_wlan_sta_ap_ssid_psk_exec(char *cmd)
{
	int ret;
	wlan_ssid_psk_t ap_ssid_psk;
	cmd_memset(&ap_ssid_psk, 0, sizeof(wlan_ssid_psk_t));
	ret = wlan_sta_get_ap_ssid_psk(&ap_ssid_psk);
	if (ret == 0) {
		CMD_LOG(1, "connected ap ssid %.32s, pwd %s\n",
		        ap_ssid_psk.ssid, ap_ssid_psk.passphrase);
		if (ap_ssid_psk.psk_valid) {
			int i;
			CMD_LOG(1, "psk: ");
			for (i = 0; i < WLAN_PSK_HEX_LEN; i++)
				CMD_LOG(1, "%02x", ap_ssid_psk.psk[i]);
			CMD_LOG(1, "\n");
		}
	}
	return ret;
}

static enum cmd_status cmd_wlan_sta_scan_once_exec(char *cmd)
{
	return wlan_sta_scan_once();
}

static enum cmd_status cmd_wlan_sta_scan_result_num_exec(char *cmd)
{
	int ret;
	int num;
	ret = wlan_sta_get_scan_result_num(&num);
	if (ret == 0)
		CMD_LOG(1, "scan result num: %d\n", num);
	return ret;
}

static enum cmd_status cmd_wlan_sta_scan_result_exec(char *cmd)
{
	int ret;
	int size;
	if (cmd_wpas_parse_int(cmd, 1, CMD_WLAN_MAX_BSS_CNT, &size) != 0) {
		ret = -2;
		return ret;
	}
	wlan_sta_scan_results_t results;
	results.ap = cmd_malloc(size * sizeof(wlan_sta_ap_t));
	if (results.ap == NULL) {
		CMD_ERR("no mem\n");
		ret = -1;
		return ret;
	}
	results.size = size;
	ret = wlan_sta_scan_result(&results);
	if (ret == 0)
		cmd_wlan_print_scan_results(&results);

	cmd_free(results.ap);

	return ret;
}

static enum cmd_status cmd_wlan_sta_scan_interval_exec(char *cmd)
{
	int ret;
	int sec;
	if (cmd_wpas_parse_int(cmd, 0, INT32_MAX, &sec) != 0) {
		ret = -2;
		return ret;
	}
	ret = wlan_sta_scan_interval(sec);
	return ret;
}

static enum cmd_status cmd_wlan_sta_bss_max_count_exec(char *cmd)
{
	int ret;
	int count;
	if (cmd_wpas_parse_int(cmd, 1, CMD_WLAN_MAX_BSS_CNT, &count) != 0) {
		ret = -2;
		return ret;
	}
	ret = wlan_sta_bss_max_count((uint8_t)count);
	return ret;
}

static enum cmd_status cmd_wlan_sta_bss_flush_exec(char *cmd)
{
	int ret;
	int age;
	if (cmd_wpas_parse_int(cmd, 0, INT32_MAX, &age) != 0) {
		ret = -2;
		return ret;
	}
	ret = wlan_sta_bss_flush(age);
	return ret;
}

static enum cmd_status cmd_wlan_sta_connect_exec(char *cmd)
{
	return wlan_sta_connect();
}

static enum cmd_status cmd_wlan_sta_disconnect_exec(char *cmd)
{
	return wlan_sta_disconnect();
}

static enum cmd_status cmd_wlan_sta_state_exec(char *cmd)
{
	int ret;
	wlan_sta_states_t state;
	ret = wlan_sta_state(&state);
	if (ret == 0)
		CMD_LOG(1, "sta state: %d\n", state);
	return ret;
}

static enum cmd_status cmd_wlan_sta_ap_exec(char *cmd)
{
	int ret;
	wlan_sta_ap_t *ap = cmd_malloc(sizeof(wlan_sta_ap_t));
	if (ap == NULL) {
		CMD_ERR("no mem\n");
		ret = -1;
		return ret;
	}
	ret = wlan_sta_ap_info(ap);
	if (ret == 0)
		cmd_wlan_print_ap(ap);
	cmd_free(ap);
	return ret;
}

static enum cmd_status cmd_wlan_sta_genpsk_exec(char *cmd)
{
	int ret;
	uint8_t i;
	char *argv[2];
	wlan_gen_psk_param_t param;

	if (cmd_parse_argv(cmd, argv, cmd_nitems(argv)) != 2) {
		ret = -2;
		return ret;
	}
	param.ssid_len = cmd_strlen(argv[0]);
	cmd_memcpy(param.ssid, argv[0], param.ssid_len);
	cmd_strlcpy(param.passphrase, argv[1], sizeof(param.passphrase));
	ret = wlan_sta_gen_psk(&param);
	if (ret == 0) {
		CMD_LOG(1, "psk: ");
		for (i = 0; i < sizeof(param.psk); ++i)
			CMD_LOG(1, "%02x", param.psk[i]);
		CMD_LOG(1, "\n");
	}
	return ret;
}

static enum cmd_status cmd_wlan_sta_wps_pbc_exec(char *cmd)
{
	return wlan_sta_wps_pbc();
}

static enum cmd_status cmd_wlan_sta_wps_pin_get_exec(char *cmd)
{
	int ret;
	wlan_sta_wps_pin_t wps;
	ret = wlan_sta_wps_pin_get(&wps);
	if (ret == 0)
		CMD_LOG(1, "WPS pin: %s\n", wps.pin);
	return ret;
}

static enum cmd_status cmd_wlan_sta_wps_pin_set_exec(char *cmd)
{
	int ret;
	if (cmd_strlen(cmd) != 8) {
		ret = -2;
		return ret;
	}
	wlan_sta_wps_pin_t wps;
	cmd_memcpy(wps.pin, cmd, 8);
	wps.pin[8] = '\0';
	ret = wlan_sta_wps_pin_set(&wps);

	return ret;
}

static enum cmd_status cmd_wlan_sta_autoconn_enable_exec(char *cmd)
{
	return wlan_sta_set_autoconnect(1);
}

static enum cmd_status cmd_wlan_sta_autoconn_disable_exec(char *cmd)
{
	return wlan_sta_set_autoconnect(0);
}

#ifdef CONFIG_ARCH_SUN20IW2P1
static enum cmd_status cma_wlan_sta_set_ssid_prb_only_enable_exec(char *cmd)
{
	return wlan_sta_set_ssid_prb_only(1);
}

static enum cmd_status cma_wlan_sta_set_ssid_prb_only_disable_exec(char *cmd)
{
	return wlan_sta_set_ssid_prb_only(0);
}
#endif

#ifdef CONFIG_XRADIO_FAST_CONNECT_CMD
/* Wi-Fi fash connect demo
 * Note: need add a new partition to save Wi-Fi info, such as rtos_data
 */

#include <console.h>
#include "flash_read.h"
#define PARTITION_NAME "rtos_data"    /* change to your partition name*/
#define START_SECTOR (0)              /* start sector in your partition */
#define LOAD_SECTOR_SIZE (512)        /* default size, do not change */
#define HEXDUMP (0)                   /* 1 -> on, 0 -> off */

#if HEXDUMP
static void _hexdump(const char *name, uint32_t base, int len, void *p)
{
	int i = 0, ofs = 0, loop;
	char buf[64];

	if (name)
		printf("%s: \n", name);

	while (len > 0) {
		ofs = snprintf(buf, sizeof(buf), "0x%08x:", base + i);
		if (len >= 16)
			loop = 4;
		else if (len >= 12)
			loop = 3;
		else if (len >= 8)
			loop = 2;
		else
			loop = 1;

		while (loop--) {
			ofs += snprintf(buf + ofs, sizeof(buf) - ofs, " %08x", *(uint32_t *)(p + i));
			i += 4;
			len -= 4;
		}
		printf("%s\n", buf);
	}
}
#endif

typedef struct bssinfo {
	uint8_t ssid[WLAN_SSID_MAX_LEN];
	uint8_t ssid_len;
	uint8_t passphrase[WLAN_PASSPHRASE_MAX_LEN + 1];
	uint8_t psk_valid;
	uint8_t psk[WLAN_PSK_HEX_LEN];
	struct sysinfo bss_sys_info;
	uint32_t bss_size;
	uint8_t bss[1024];
}bss_info_t;

bss_info_t g_fc_bss_info;

int volatile g_ap_connected;

extern int flash_write(uint32_t sector, uint32_t sector_num, void *buff);
int save_to_flash(bss_info_t *pbss_info)
{
	int ret;
	uint32_t s_sector, sector, sector_num;
	uint8_t buf[LOAD_SECTOR_SIZE] = { 0 };
	int bytes;
	int i = 0;

	if (!pbss_info) {
		printf("Invalid parameter!\n");
		return -1;
	}

	ret = flash_init();
	if (ret != 0) {
		printf("flash_init failed, ret = %d\n", ret);
		return ret;
	}
	ret = get_partition_by_name(PARTITION_NAME, &s_sector, &sector_num);
	if (ret != 0) {
		printf("get rtos partition fail, ret = %d\n", ret);
		flash_deinit();
		return ret;
	}

	sector = s_sector + START_SECTOR;
	bytes = sizeof(*pbss_info);

	if ((bytes / LOAD_SECTOR_SIZE + (bytes % LOAD_SECTOR_SIZE ? 1 : 0)) > sector_num) {
		printf("Partition too small! Required: %d sectors, Available: %d sectors\n",
			(bytes / LOAD_SECTOR_SIZE + (bytes % LOAD_SECTOR_SIZE ? 1 : 0)), sector_num);
		flash_deinit();
		return -1;
	}

	printf("Begin Write\n");
	printf("Write: %s Sector: %d, sector_num = %d, all bytes: %d\n",
		PARTITION_NAME, sector, sector_num, bytes);

	while (bytes > 0) {
		int copy_len = bytes > LOAD_SECTOR_SIZE ? LOAD_SECTOR_SIZE : bytes;
		memcpy(buf, (uint8_t *)pbss_info + (i * LOAD_SECTOR_SIZE), copy_len);

		ret = flash_write(sector, 1, buf);
		if (ret != 0) {
			printf("Write Sector: %d failed, ret = %d\n", sector, ret);
			flash_deinit();
			return ret;
		}

		bytes -= copy_len;
		sector++;
		i++;
	}

	ret = flash_deinit();
	if (ret != 0) {
		printf("flash_deinit failed, ret = %d\n", ret);
		return ret;
	}
	return 0;
}

int get_from_flash(bss_info_t *pbss_info)
{
	int ret;
	uint32_t s_sector, sector, sector_num;
	uint8_t buf[LOAD_SECTOR_SIZE] = { 0 };
	int32_t bytes = sizeof(*pbss_info);
	int i = 0;

	if (!pbss_info) {
		printf("Invalid parameter!\n");
		return -1;
	}

	ret = flash_init();
	if (ret != 0) {
		printf("flash_init failed, ret = %d\n", ret);
		return ret;
	}
	ret = get_partition_by_name(PARTITION_NAME, &s_sector, &sector_num);
	if (ret != 0) {
		printf("get rtos partition fail, ret = %d\n", ret);
		flash_deinit();
		return ret;
	}

	sector = s_sector + START_SECTOR;
	printf("Begin Read\n");
	printf("Read: %s Sector: %d, sector_num: %d\n",
		PARTITION_NAME, sector, sector_num);

	while (bytes > 0) {
		ret = flash_read(sector, 1, buf);
		if (ret != 0) {
			printf("Read Sector: %d failed, ret = %d\n", sector, ret);
			flash_deinit();
			return ret;
		}

		int copy_len = bytes > LOAD_SECTOR_SIZE ? LOAD_SECTOR_SIZE : bytes;
		memcpy((uint8_t *)pbss_info + (i * LOAD_SECTOR_SIZE), buf, copy_len);
		bytes -= copy_len;

#if HEXDUMP
		_hexdump(NULL, sector * LOAD_SECTOR_SIZE, copy_len, buf);
#endif

		sector++;
		i++;
	}

	ret = flash_deinit();
	if (ret != 0) {
		printf("flash_deinit failed, ret = %d\n", ret);
		return ret;
	}
	return 0;
}

int connect_ap(char *cmd)
{
	int ret = -1;
	int argc;
	char *argv[3];
	int flag = WLAN_STA_CONF_FLAG_WPA3;
	wlan_sta_states_t state;

	if (!cmd) {
		printf("Invalid command parameter!\n");
		return -1;
	}

	argc = cmd_parse_argv(cmd, argv, cmd_nitems(argv));
	if (argc < 2) {
		printf("Usage: connect_ap <ssid> <psk>\n");
		return -2;
	}

	if (!argv[0] || !argv[1]) {
		printf("Invalid ssid or psk!\n");
		return -3;
	}

	printf("Will connect ssid:%s ,psk:%s\n", argv[0], argv[1]);

	ret = wlan_sta_enable();
	if (ret != 0) {
		printf("wlan_sta_enable error, ret = %d\n", ret);
		return ret;
	}
	printf("wlan_sta_enable ok\n");

	ret = wlan_sta_config((uint8_t *)argv[0], cmd_strlen(argv[0]), (uint8_t *)argv[1], flag);
	if (ret != 0) {
		printf("wlan_sta_config error, ret = %d\n", ret);
		return ret;
	}
	printf("wlan_sta_config ok\n");

	ret = wlan_sta_connect();
	if (ret != 0) {
		printf("wlan_sta_connect error, ret = %d\n", ret);
		return ret;
	}
	printf("wlan_sta_connect ok\n");

	// Wait for connection to establish
	printf("Waiting for AP connection...\n");

	for (int j = 0; j < 10; j++) {
		XR_OS_MSleep(1000);
		ret = wlan_sta_state(&state);
		if (!ret) {
			printf("fast connect state = %d\n", state);
			if (state == WLAN_STA_STATE_CONNECTED) {
				g_ap_connected = 1;
				break;
			}
		} else {
			printf("Get wlan_sta_state failed\n");
			return -4;
		}
		if (j == 9) {
			printf("wlan sta connect timeout\n");
			return -5;
		}
	}

	struct sysinfo *sysinfo = sysinfo_get();
	if (sysinfo == NULL) {
		printf("sysinfo_get failed!\n");
		return -6;
	}

	if (!g_wlan_netif) {
		printf("g_wlan_netif is NULL!\n");
		return -7;
	}

	// Save IP info to g_fc_bss_info
	memcpy(&sysinfo->netif_sta_param.ip_addr, &g_wlan_netif->ip_addr, sizeof(ip4_addr_t));
	memcpy(&sysinfo->netif_sta_param.gateway, &g_wlan_netif->gw, sizeof(ip4_addr_t));
	memcpy(&sysinfo->netif_sta_param.net_mask, &g_wlan_netif->netmask, sizeof(ip_addr_t));

	memcpy(&g_fc_bss_info.bss_sys_info, sysinfo, sizeof(struct sysinfo));

	return 0;
}

int save_bss_to_flash(bss_info_t *pbss_info)
{
	int ret = 0;
	uint32_t bss_size;
	wlan_sta_bss_info_t bss_get = { 0 };

	if (!pbss_info) {
		printf("Invalid parameter!\n");
		return -1;
	}

	if (!g_ap_connected) {
		printf("Please connect AP first!\n");
		return -1;
	}

	// Try to get current bss info size
	ret = wlan_sta_get_bss_size(&bss_size);
	if (ret != 0) {
		printf("Get current bss info bss_size failed!\n");
		return ret;
	}

	bss_get.size = bss_size;
	bss_get.bss = malloc(bss_size);
	if (bss_get.bss == NULL) {
		printf("malloc bss memory failed!\n");
		return -1;
	}

	// Try to get current bss info
	ret = wlan_sta_get_bss(&bss_get);
	if (ret != 0) {
		printf("Get current bss info failed!\n");
		free(bss_get.bss);
		return ret;
	}

	wlan_ssid_psk_t ssid_psk;
	ret = wlan_sta_get_ap_ssid_psk(&ssid_psk);
	if (ret != 0) {
		printf("Get ssid psk failed!\n");
		free(bss_get.bss);
		return ret;
	}

	// Save current bss info
	pbss_info->ssid_len = ssid_psk.ssid_len;
	memcpy(pbss_info->ssid, ssid_psk.ssid, sizeof(ssid_psk.ssid));
	memcpy(pbss_info->passphrase, ssid_psk.passphrase, sizeof(ssid_psk.passphrase));
	pbss_info->psk_valid = ssid_psk.psk_valid;  /* save psk_valid */

	if (ssid_psk.psk_valid == 1) {
		memcpy(pbss_info->psk, ssid_psk.psk, WLAN_PSK_HEX_LEN);
	} else {
		printf("psk info is invalid!\n");
	}
	pbss_info->bss_size = bss_size;
	memcpy(pbss_info->bss, bss_get.bss, bss_size);

	//Save to flash
	printf("pbss_info(set):\n");
	printf("  ssid_len: %d\n", pbss_info->ssid_len);
	printf("  ssid: %.*s\n", pbss_info->ssid_len, pbss_info->ssid);
	printf("  passphrase: %s\n", pbss_info->passphrase);
	printf("  psk_valid: %d\n", pbss_info->psk_valid);
	if (pbss_info->psk_valid) {
		printf("  psk: ");
		for (int i = 0; i < WLAN_PSK_HEX_LEN; i++) {
			printf("%02x", pbss_info->psk[i]);
		}
		printf("\n");
	}
	printf("  bss_size: %u\n", pbss_info->bss_size);

	ret = save_to_flash(pbss_info);
	if (ret != 0) {
		printf("Save to flash failed!\n");
	}

	free(bss_get.bss);
	printf("Save bss info done!\n");
	return ret;
}

int get_bss_from_flash(bss_info_t *bss_info)
{
	int ret = -1;
	wlan_sta_bss_info_t bss_set = { 0 };

	if (!bss_info) {
		printf("Invalid parameter!\n");
		return -1;
	}

	//Get from flash
	ret = get_from_flash(bss_info);
	if (ret != 0) {
		printf("get_from_flash failed, ret = %d\n", ret);
		return ret;
	}

	bss_set.size = bss_info->bss_size;
	if (bss_set.size <= 0 || bss_set.size > sizeof(bss_info->bss)) {
		printf("Invalid bss info size: %u\n", bss_set.size);
		return -2;
	}
	printf("bss_info(get):\n");
	printf("  ssid_len: %d\n", bss_info->ssid_len);
	printf("  ssid: %.*s\n", bss_info->ssid_len, bss_info->ssid);
	printf("  passphrase: %s\n", bss_info->passphrase);
	printf("  psk_valid: %d\n", bss_info->psk_valid);
	if (bss_info->psk_valid) {
		printf("  psk: ");
		for (int i = 0; i < WLAN_PSK_HEX_LEN; i++) {
			printf("%02x", bss_info->psk[i]);
		}
		printf("\n");
	}
	printf("  bss_size: %u\n", bss_info->bss_size);

	struct sysinfo *sysinfo = sysinfo_get();
	if (sysinfo == NULL) {
		printf("sysinfo_get failed!\n");
		return -3;
	}
	memcpy(sysinfo, &bss_info->bss_sys_info, sizeof(struct sysinfo));
	sysinfo->sta_use_dhcp = 0;

	printf("Set current bss info!\n");
	bss_set.bss = malloc(bss_info->bss_size);
	if (bss_set.bss == NULL) {
		printf("%s malloc error\n", __func__);
		return -4;
	}
	memcpy(bss_set.bss, bss_info->bss, bss_info->bss_size);

	ret = wlan_sta_set_bss(&bss_set);
	if (ret != 0) {
		printf("%s wlan_sta_set_bss error, ret = %d \n", __func__, ret);
	}
	free(bss_set.bss);
	return ret;
}

void connect_ap_normal(char *cmd)
{
	int ret;

	ret = connect_ap(cmd);
	if (ret != 0) {
		printf("connect_ap failed, ret = %d, skip saving bss info\n", ret);
		return;
	}
	// Save new bss info to flash
	ret = save_bss_to_flash(&g_fc_bss_info);
	if (ret != 0) {
		printf("save_bss_to_flash failed, ret = %d\n", ret);
	}
}

int connect_ap_fast(bss_info_t *pbss_info)
{
	char psk_buf[WLAN_PSK_HEX_LEN * 2 + 1] = { 0 };
	char *p;
	int i;
	int ret = -1;
	p = psk_buf;

	if (!pbss_info) {
		printf("Invalid parameter!\n");
		return -1;
	}

	if (pbss_info->ssid_len <= 0 || pbss_info->ssid_len > WLAN_SSID_MAX_LEN) {
		printf("Invalid ssid length: %d\n", pbss_info->ssid_len);
		return -2;
	}

	printf("Set old bss info!\n");
	for (i = 0; i < WLAN_PSK_HEX_LEN; i++) {
		snprintf(p, 3, "%02x", pbss_info->psk[i]);
		p += 2;
	}
	*p = '\0'; // Ensure null termination

	// Enable station mode first
	ret = wlan_sta_enable();
	if (ret != 0) {
		printf("wlan_sta_enable error, ret = %d\n", ret);
		return ret;
	}

	if (pbss_info->psk_valid) {
		printf("Connect ssid with psk!\n");
		ret = wlan_sta_set((uint8_t *)pbss_info->ssid, pbss_info->ssid_len, (uint8_t *)psk_buf);
	} else {
		printf("Connect ssid without psk!\n");
		ret = wlan_sta_set((uint8_t *)pbss_info->ssid, pbss_info->ssid_len, NULL);
	}

	if (ret != 0) {
		printf("wlan_sta_set error, ret = %d\n", ret);
		return ret;
	}

	printf("Try to connect AP\n");
	ret = wlan_sta_connect();
	if (ret != 0) {
		printf("wlan_sta_connect error, ret = %d\n", ret);
		return ret;
	}

	return ret;
}

static enum cmd_status cmd_wlan_sta_fast_connect_exec(char *cmd)
{
	int ret;

	printf("Begin fast connect example\n");
	printf("Try to get old bss info in flash...\n");

	memset(&g_fc_bss_info, '\0', sizeof(g_fc_bss_info));

	ret = get_bss_from_flash(&g_fc_bss_info);
	if (ret != 0) {
		printf("Get old bss failed! ret = %d\n", ret);
		printf("Begin normal connection\n");
		ret = sysinfo_default();
		if (ret != 0) {
			printf("sysinfo_default failed, ret = %d\n", ret);
			return CMD_STATUS_FAIL;
		}
		connect_ap_normal(cmd);
		printf("The first connection is complete, please reboot to run fast connection!\n");
	} else {
		printf("Get old bss info success!\n");
		printf("Begin fast connection\n");
		ret = connect_ap_fast(&g_fc_bss_info);
		if (ret != 0) {
			printf("connect_ap_fast failed, ret = %d\n", ret);
			return CMD_STATUS_FAIL;
		}
	}
	return CMD_STATUS_OK;
}
#endif

#if CMD_DESCRIBE
#define sta_config_help_info \
	"net sta config <ssid> [psk] [NOWPA3]\n"\
	"\t\t\tnet sta config ssid_example\n"\
	"\t\t\tnet sta config ssid_example psk_example"
#define sta_set_help_info \
	"net sta set <field> <value>\n"\
	"\t\t\tnet sta set ssid ssid_example\n"\
	"\t\t\tnet sta set psk psk_example\n"\
	"\t\t\tnet sta set wep_key0 wep_key_example\n"\
	"\t\t\tnet sta set wep_key1 wep_key_example\n"\
	"\t\t\tnet sta set wep_key2 wep_key_example\n"\
	"\t\t\tnet sta set wep_key3 wep_key_example\n"\
	"\t\t\tnet sta set wep_key_index <0, 1, 2, 3>\n"\
	"\t\t\tnet sta set key_mgmt {WPA-PSK, NONE}\n"\
	"\t\t\tnet sta set pairwise {CCMP, TKIP, WEP40, WEP104, NONE}\n"\
	"\t\t\tnet sta set group {CCMP, TKIP, WEP40, WEP104, NONE}\n"\
	"\t\t\tnet sta set group_mgmt {AES-128-CMAC}\n"\
	"\t\t\tnet sta set proto {WPA, RSN}\n"\
	"\t\t\tnet sta set auth_alg {OPEN, SHARED}\n"\
	"\t\t\tnet sta set ptk_rekey <seconds>\n"\
	"\t\t\tnet sta set scan_ssid (0, 1)\n"\
	"\t\t\tnet sta set bssid {xx:xx:xx:xx:xx:xx, any, \"\"}"
#define sta_get_help_info \
	"net sta get <field>\n"\
	"\t\t\tnet sta get ssid\n"\
	"\t\t\tnet sta get psk\n"\
	"\t\t\tnet sta get wep_key0\n"\
	"\t\t\tnet sta get wep_key1\n"\
	"\t\t\tnet sta get wep_key2\n"\
	"\t\t\tnet sta get wep_key3\n"\
	"\t\t\tnet sta get wep_key_index\n"\
	"\t\t\tnet sta get key_mgmt\n"\
	"\t\t\tnet sta get pairwise\n"\
	"\t\t\tnet sta get group\n"\
	"\t\t\tnet sta get group_mgmt\n"\
	"\t\t\tnet sta get proto\n"\
	"\t\t\tnet sta get auth_alg\n"\
	"\t\t\tnet sta get ptk_rekey\n"\
	"\t\t\tnet sta get scan_ssid"
#endif

static enum cmd_status cmd_wlan_sta_help_exec(char *cmd);

static const struct cmd2_data g_wlan_sta_cmds[] = {
	{ "config ",          7,  cmd_wlan_sta_config_exec, CMD_DESC(sta_config_help_info) },
	{ "set ",             4,  cmd_wlan_sta_set_exec, CMD_DESC(sta_set_help_info) },
	{ "get ",             4,  cmd_wlan_sta_get_exec, CMD_DESC(sta_get_help_info) },
	{ "enable",           6,  cmd_wlan_sta_enable_exec, CMD_DESC("enable sta") },
	{ "disable",          7,  cmd_wlan_sta_disable_exec, CMD_DESC("disable sta") },
	{ "ap_ssid_psk",      11, cmd_wlan_sta_ap_ssid_psk_exec, CMD_DESC("get the ap ssid and psk") },
	{ "scan once",        9,  cmd_wlan_sta_scan_once_exec, CMD_DESC("scan once") },
	{ "scan result_num",  15, cmd_wlan_sta_scan_result_num_exec, CMD_DESC("get scan result number") },
	{ "scan result ",     12, cmd_wlan_sta_scan_result_exec, CMD_DESC("scan result <num>, get scan result") },
	{ "scan interval ",   14, cmd_wlan_sta_scan_interval_exec, CMD_DESC("scan interval <sec>, set scan interval") },
	{ "bss max count ",   14, cmd_wlan_sta_bss_max_count_exec, CMD_DESC("bss max count <num>, set max scan count of bss") },
	{ "bss flush ",       10, cmd_wlan_sta_bss_flush_exec, CMD_DESC("bss flush <age>, flush the scan result after <age> senconds") },
	{ "connect",          7,  cmd_wlan_sta_connect_exec, CMD_DESC("connect the ap") },
	{ "disconnect",       10, cmd_wlan_sta_disconnect_exec, CMD_DESC("disconnect the ap") },
	{ "state",            5,  cmd_wlan_sta_state_exec, CMD_DESC("get station state") },
	{ "ap",               2,  cmd_wlan_sta_ap_exec, CMD_DESC("get the ap infomation connected") },
	{ "genpsk ",          7,  cmd_wlan_sta_genpsk_exec, CMD_DESC("genpsk <ssid> <passphrase>, generate a 64byte hex key") },
	{ "wps pbc",          7,  cmd_wlan_sta_wps_pbc_exec, CMD_DESC("get wps pbc") },
	{ "wps pin get",      11, cmd_wlan_sta_wps_pin_get_exec, CMD_DESC("get wps pin") },
	{ "wps pin set ",     12, cmd_wlan_sta_wps_pin_set_exec, CMD_DESC("wps pin set <pin>, set wps pin") },
	{ "autoconn enable",  15, cmd_wlan_sta_autoconn_enable_exec, CMD_DESC("enable auto connection") },
	{ "autoconn disable", 15, cmd_wlan_sta_autoconn_disable_exec, CMD_DESC("disable auto connection") },
#ifdef CONFIG_ARCH_SUN20IW2P1
	{ "ssid prb only enable",    20, cma_wlan_sta_set_ssid_prb_only_enable_exec, CMD_DESC("enable ssid_prb_only") },
	{ "ssid prb only disable",   21, cma_wlan_sta_set_ssid_prb_only_disable_exec, CMD_DESC("disable ssid_prb_only") },
#endif
#ifdef CONFIG_XRADIO_FAST_CONNECT_CMD
	{ "fast_connect", strlen("fast_connect"), cmd_wlan_sta_fast_connect_exec, CMD_DESC("wlan sta fast connect") },
#endif
	{ "help",             4,  cmd_wlan_sta_help_exec, CMD_DESC(CMD_HELP_DESC) },
};

static enum cmd_status cmd_wlan_sta_help_exec(char *cmd)
{
	return cmd2_help_exec(g_wlan_sta_cmds, cmd_nitems(g_wlan_sta_cmds), 16);
}

enum cmd_status cmd_wlan_sta_exec(char *cmd)
{
	int ret;

	ret = cmd2_exec(cmd, g_wlan_sta_cmds, cmd_nitems(g_wlan_sta_cmds));

	if (ret == -2) {
		CMD_ERR("cmd '%s' invalid arg\n", cmd);
	} else if (ret == -1) {
		CMD_ERR("cmd '%s' exec failed\n", cmd);
	}

	cmd_write_respond(CMD_STATUS_OK, "OK");
	return CMD_STATUS_ACKED;
}
#endif /* CONFIG_WLAN_STA */

#ifdef CONFIG_WLAN_AP
static void cmd_wlan_ap_print_sta_info(wlan_ap_stas_t *stas)
{
	int i;

	CMD_LOG(1, "sta_num: %d\n", stas->num);

	for (i = 0; i < stas->num; i++) {
		CMD_LOG(1, "[%02d]Mac addr: %02x:%02x:%02x:%02x:%02x:%02x\n",
		    i + 1, stas->sta[i].addr[0], stas->sta[i].addr[1],
		    stas->sta[i].addr[2], stas->sta[i].addr[3],
		    stas->sta[i].addr[4], stas->sta[i].addr[5]);
	}
}

/* @return
 *   -2: CMD_STATUS_INVALID_ARG
 *   -1: CMD_STATUS_FAIL
 *    0: CMD_STATUS_OK
 */
static int cmd_wlan_ap_set(char *cmd)
{
	char *value;
	wlan_ap_config_t config;

	value = cmd_strchr(cmd, ' ');
	if (value == NULL)
		return -2;
	*value++ = '\0';

	config.field = WLAN_AP_FIELD_NUM;

	if (cmd_strcmp(cmd, "ssid") == 0) {
		uint8_t ssid_len = cmd_strlen(value);
		if ((ssid_len >= 1) && (ssid_len <= 32)) {
			config.field = WLAN_STA_FIELD_SSID;
			cmd_memcpy(config.u.ssid.ssid, value, ssid_len);
			config.u.ssid.ssid_len = ssid_len;
		}
	} else if (cmd_strcmp(cmd, "psk") == 0) {
		config.field = WLAN_AP_FIELD_PSK;
		cmd_strlcpy((char *)config.u.psk, value, sizeof(config.u.psk));
	} else if (cmd_strcmp(cmd, "key_mgmt") == 0) {
		int key_mgmt = cmd_wpas_parse_key_mgmt(value);
		if (key_mgmt > 0) {
			config.field = WLAN_AP_FIELD_KEY_MGMT;
			config.u.key_mgmt = key_mgmt;
		}
	} else if (cmd_strcmp(cmd, "wpa") == 0) {
		int wpa_cipher = cmd_wpas_parse_cipher(value);
		if (wpa_cipher > 0) {
			config.field = WLAN_AP_FIELD_WPA_PAIRWISE_CIPHER;
			config.u.wpa_cipher = wpa_cipher;
		}
	} else if (cmd_strcmp(cmd, "rsn") == 0) {
		int rsn_cipher = cmd_wpas_parse_cipher(value);
		if (rsn_cipher > 0) {
			config.field = WLAN_AP_FIELD_RSN_PAIRWISE_CIPHER;
			config.u.rsn_cipher = rsn_cipher;
		}
	} else if (cmd_strcmp(cmd, "proto") == 0) {
		int proto = cmd_wpas_parse_proto(value);
		if (proto >= 0) {
			config.field = WLAN_AP_FIELD_PROTO;
			config.u.proto = proto;
		}
	} else if (cmd_strcmp(cmd, "auth_alg") == 0) {
		int auth_alg = cmd_wpas_parse_auth_alg(value);
		if (auth_alg > 0) {
			config.field = WLAN_AP_FIELD_AUTH_ALG;
			config.u.auth_alg = auth_alg;
		}
	} else if (cmd_strcmp(cmd, "group_rekey") == 0) {
		int group_rekey;
		if (cmd_wpas_parse_int(value, 0, INT32_MAX, &group_rekey) == 0) {
			config.field = WLAN_AP_FIELD_GROUP_REKEY;
			config.u.group_rekey = group_rekey;
		}
	} else if (cmd_strcmp(cmd, "strict_rekey") == 0) {
		int strict_rekey;
		if (cmd_wpas_parse_int(value, 0, 1, &strict_rekey) == 0) {
			config.field = WLAN_AP_FIELD_STRICT_REKEY;
			config.u.strict_rekey = strict_rekey;
		}
	} else if (cmd_strcmp(cmd, "gmk_rekey") == 0) {
		int gmk_rekey;
		if (cmd_wpas_parse_int(value, 0, INT32_MAX, &gmk_rekey) == 0) {
			config.field = WLAN_AP_FIELD_GMK_REKEY;
			config.u.gmk_rekey = gmk_rekey;
		}
	} else if (cmd_strcmp(cmd, "ptk_rekey") == 0) {
		int ptk_rekey;
		if (cmd_wpas_parse_int(value, 0, INT32_MAX, &ptk_rekey) == 0) {
			config.field = WLAN_AP_FIELD_PTK_REKEY;
			config.u.ptk_rekey = ptk_rekey;
		}
	} else if (cmd_strcmp(cmd, "hw_mode") == 0) {
		if ((value[0] == 'b') && (value[1] == '\0')) {
			config.field = WLAN_AP_FIELD_HW_MODE;
			config.u.hw_mode = WLAN_AP_HW_MODE_IEEE80211B;
		} else if ((value[0] == 'g') && (value[1] == '\0')) {
			config.field = WLAN_AP_FIELD_HW_MODE;
			config.u.hw_mode = WLAN_AP_HW_MODE_IEEE80211G;
		}
	} else if (cmd_strcmp(cmd, "80211n") == 0) {
		int ieee80211n;
		if (cmd_wpas_parse_int(value, 0, 1, &ieee80211n) == 0) {
			config.field = WLAN_AP_FIELD_IEEE80211N;
			config.u.ieee80211n = ieee80211n;
		}
	} else if (cmd_strcmp(cmd, "channel") == 0) {
		int channel;
		if (cmd_wpas_parse_int(value, 1, 14, &channel) == 0) {
			config.field = WLAN_AP_FIELD_CHANNEL;
			config.u.channel = channel;
		}
	} else if (cmd_strcmp(cmd, "beacon_int") == 0) {
		int beacon_int;
		if (cmd_wpas_parse_int(value, 15, 65535, &beacon_int) == 0) {
			config.field = WLAN_AP_FIELD_BEACON_INT;
			config.u.beacon_int = beacon_int;
		}
	} else if (cmd_strcmp(cmd, "dtim") == 0) {
		int dtim;
		if (cmd_wpas_parse_int(value, 1, 255, &dtim) == 0) {
			config.field = WLAN_AP_FIELD_DTIM;
			config.u.dtim = dtim;
		}
	} else if (cmd_strcmp(cmd, "max_num_sta") == 0) {
		int max_num_sta;
		if (cmd_wpas_parse_int(value, 0, INT32_MAX, &max_num_sta) == 0) {
			config.field = WLAN_AP_FIELD_MAX_NUM_STA;
			config.u.max_num_sta = max_num_sta;
		}
	}

	if (config.field < WLAN_AP_FIELD_NUM)
		return wlan_ap_set_config(&config);

	CMD_ERR("invalid arg '%s %s'\n", cmd, value);
	return -2;
}

/* @return
 *   -2: CMD_STATUS_INVALID_ARG
 *   -1: CMD_STATUS_FAIL
 *    0: CMD_STATUS_OK
 */
static int cmd_wlan_ap_get(char *cmd)
{
	wlan_ap_config_t config;
	cmd_memset(&config, 0, sizeof(config));

	if (cmd_strcmp(cmd, "ssid") == 0) {
		config.field = WLAN_AP_FIELD_SSID;
	} else if (cmd_strcmp(cmd, "psk") == 0) {
		config.field = WLAN_AP_FIELD_PSK;
	} else if (cmd_strcmp(cmd, "key_mgmt") == 0) {
		config.field = WLAN_AP_FIELD_KEY_MGMT;
	} else if (cmd_strcmp(cmd, "wpa") == 0) {
		config.field = WLAN_AP_FIELD_WPA_PAIRWISE_CIPHER;
	} else if (cmd_strcmp(cmd, "rsn") == 0) {
		config.field = WLAN_AP_FIELD_RSN_PAIRWISE_CIPHER;
	} else if (cmd_strcmp(cmd, "proto") == 0) {
		config.field = WLAN_AP_FIELD_PROTO;
	} else if (cmd_strcmp(cmd, "auth_alg") == 0) {
		config.field = WLAN_AP_FIELD_AUTH_ALG;
	} else if (cmd_strcmp(cmd, "group_rekey") == 0) {
		config.field = WLAN_AP_FIELD_GROUP_REKEY;
	} else if (cmd_strcmp(cmd, "strict_rekey") == 0) {
		config.field = WLAN_AP_FIELD_STRICT_REKEY;
	} else if (cmd_strcmp(cmd, "gmk_rekey") == 0) {
		config.field = WLAN_AP_FIELD_GMK_REKEY;
	} else if (cmd_strcmp(cmd, "ptk_rekey") == 0) {
		config.field = WLAN_AP_FIELD_PTK_REKEY;
	} else if (cmd_strcmp(cmd, "hw_mode") == 0) {
		config.field = WLAN_AP_FIELD_HW_MODE;
	} else if (cmd_strcmp(cmd, "80211n") == 0) {
		config.field = WLAN_AP_FIELD_IEEE80211N;
	} else if (cmd_strcmp(cmd, "channel") == 0) {
		config.field = WLAN_AP_FIELD_CHANNEL;
	} else if (cmd_strcmp(cmd, "beacon_int") == 0) {
		config.field = WLAN_AP_FIELD_BEACON_INT;
	} else if (cmd_strcmp(cmd, "dtim") == 0) {
		config.field = WLAN_AP_FIELD_DTIM;
	} else if (cmd_strcmp(cmd, "max_num_sta") == 0) {
		config.field = WLAN_AP_FIELD_MAX_NUM_STA;
	} else {
		CMD_ERR("invalid arg '%s'\n", cmd);
		return -2;
	}

	if (wlan_ap_get_config(&config) != 0) {
		CMD_ERR("get config failed\n");
		return -1;
	}

	if (config.field == WLAN_AP_FIELD_SSID) {
		CMD_LOG(1, "ssid: %.32s\n", config.u.ssid.ssid);
	} else if (config.field == WLAN_AP_FIELD_PSK) {
		CMD_LOG(1, "psk: %s\n", config.u.psk);
	} else if (config.field == WLAN_AP_FIELD_KEY_MGMT) {
		CMD_LOG(1, "key_mgmt: %#06x\n", config.u.key_mgmt);
	} else if (config.field == WLAN_AP_FIELD_WPA_PAIRWISE_CIPHER) {
		CMD_LOG(1, "wpa_cipher: %#06x\n", config.u.wpa_cipher);
	} else if (config.field == WLAN_AP_FIELD_RSN_PAIRWISE_CIPHER) {
		CMD_LOG(1, "rsn_cipher: %#06x\n", config.u.rsn_cipher);
	} else if (config.field == WLAN_AP_FIELD_PROTO) {
		CMD_LOG(1, "proto: %#06x\n", config.u.proto);
	} else if (config.field == WLAN_AP_FIELD_AUTH_ALG) {
		CMD_LOG(1, "auth_alg: %#06x\n", config.u.auth_alg);
	} else if (config.field == WLAN_AP_FIELD_GROUP_REKEY) {
		CMD_LOG(1, "group_rekey: %d\n", config.u.group_rekey);
	} else if (config.field == WLAN_AP_FIELD_STRICT_REKEY) {
		CMD_LOG(1, "strict_rekey: %d\n", config.u.strict_rekey);
	} else if (config.field == WLAN_AP_FIELD_GMK_REKEY) {
		CMD_LOG(1, "gmk_rekey: %d\n", config.u.gmk_rekey);
	} else if (config.field == WLAN_AP_FIELD_PTK_REKEY) {
		CMD_LOG(1, "ptk_rekey: %d\n", config.u.ptk_rekey);
	} else if (config.field == WLAN_AP_FIELD_HW_MODE) {
		if (config.u.hw_mode == WLAN_AP_HW_MODE_IEEE80211B) {
			CMD_LOG(1, "hw_mode: b\n");
		} else if (config.u.hw_mode == WLAN_AP_HW_MODE_IEEE80211G) {
			CMD_LOG(1, "hw_mode: g\n");
		} else if (config.u.hw_mode == WLAN_AP_HW_MODE_IEEE80211A) {
			CMD_LOG(1, "hw_mode: a\n");
		} else if (config.u.hw_mode == WLAN_AP_HW_MODE_IEEE80211AD) {
			CMD_LOG(1, "hw_mode: ad\n");
		} else {
			CMD_ERR("invalid hw_mode %d\n", config.u.hw_mode);
		}
	} else if (config.field == WLAN_AP_FIELD_IEEE80211N) {
		CMD_LOG(1, "ieee80211n: %d\n", config.u.ieee80211n);
	} else if (config.field == WLAN_AP_FIELD_CHANNEL) {
		CMD_LOG(1, "channel: %d\n", config.u.channel);
	} else if (config.field == WLAN_AP_FIELD_BEACON_INT) {
		CMD_LOG(1, "beacon_int: %d\n", config.u.beacon_int);
	} else if (config.field == WLAN_AP_FIELD_DTIM) {
		CMD_LOG(1, "dtim: %d\n", config.u.dtim);
	} else if (config.field == WLAN_AP_FIELD_MAX_NUM_STA) {
		CMD_LOG(1, "max_num_sta: %d\n", config.u.max_num_sta);
	}

	return 0;
}

static enum cmd_status cmd_wlan_ap_config_exec(char *cmd)
{
	int ret;
	char *argv[2];
	if (cmd_parse_argv(cmd, argv, cmd_nitems(argv)) == 0) {
		ret = -2;
		return ret;
	}
	ret = wlan_ap_set((uint8_t *)argv[0], cmd_strlen(argv[0]), (uint8_t *)argv[1]);
	return ret;
}

static enum cmd_status cmd_wlan_ap_set_exec(char *cmd)
{
	return cmd_wlan_ap_set(cmd);
}

static enum cmd_status cmd_wlan_ap_get_exec(char *cmd)
{
	return cmd_wlan_ap_get(cmd);
}

static enum cmd_status cmd_wlan_ap_enable_exec(char *cmd)
{
	return wlan_ap_enable();
}

static enum cmd_status cmd_wlan_ap_reload_exec(char *cmd)
{
	return wlan_ap_reload();
}

static enum cmd_status cmd_wlan_ap_disable_exec(char *cmd)
{
	return wlan_ap_disable();
}

static enum cmd_status cmd_wlan_ap_sta_num_exec(char *cmd)
{
	int ret;
	int num;
	ret = wlan_ap_sta_num(&num);
	if (ret == 0)
		CMD_LOG(1, "sta num: %d\n", num);
	return ret;
}

static enum cmd_status cmd_wlan_ap_sta_info_exec(char *cmd)
{
	int ret;
	int size;
	if (cmd_wpas_parse_int(cmd, 1, 30, &size) != 0) {
		ret = -2;
		return ret;
	}
	wlan_ap_stas_t stas;
	stas.sta = (wlan_ap_sta_t *)cmd_malloc(size * sizeof(wlan_ap_sta_t));
	if (stas.sta == NULL) {
		CMD_ERR("no mem\n");
		ret = -1;
		return ret;
	}
	stas.size = size;
	ret = wlan_ap_sta_info(&stas);
	if (ret == 0)
		cmd_wlan_ap_print_sta_info(&stas);
	cmd_free(stas.sta);
	return ret;
}

static enum cmd_status cmd_wlan_ap_scan_once_exec(char *cmd)
{
	return wlan_ap_scan_once();
}

static enum cmd_status cmd_wlan_ap_scan_result_exec(char *cmd)
{
	int ret;
	int size;
	if (cmd_wpas_parse_int(cmd, 1, CMD_WLAN_MAX_BSS_CNT, &size) != 0) {
		ret = -2;
		return ret;
	}
	wlan_sta_scan_results_t results;
	results.ap = cmd_malloc(size * sizeof(wlan_sta_ap_t));
	if (results.ap == NULL) {
		CMD_ERR("no mem\n");
		ret = -1;
		return ret;
	}
	results.size = size;
	ret = wlan_ap_scan_result(&results);
	if (ret == 0)
		cmd_wlan_print_scan_results(&results);
	cmd_free(results.ap);
	return ret;
}

static enum cmd_status cmd_wlan_ap_scan_result_num_exec(char *cmd)
{
	int ret;
	int num;
	ret = wlan_ap_get_scan_result_num(&num);
	if (ret == 0)
		CMD_LOG(1, "scan result num: %d\n", num);
	return ret;
}

static enum cmd_status cmd_wlan_ap_bss_max_count_exec(char *cmd)
{
	int ret;
	int count;
	if (cmd_wpas_parse_int(cmd, 1, CMD_WLAN_MAX_BSS_CNT, &count) != 0) {
		ret = -2;
		return ret;
	}
	ret = wlan_ap_scan_bss_max_count((uint8_t)count);
	if (ret == 0)
		CMD_LOG(1, "ap scan bss max count: %d\n", count);
	return ret;
}

static enum cmd_status cmd_wlan_ap_bss_flush_exec(char *cmd)
{
	int ret;
	int age;
	if (cmd_wpas_parse_int(cmd, 0, INT32_MAX, &age) != 0) {
		ret = -2;
		return ret;
	}
	ret = wlan_ap_bss_flush(age);
	return ret;
}

#if CMD_DESCRIBE
#define ap_config_help_info \
	"net ap config <ssid> [psk]\n"\
	"\t\t\tnet ap config ssid_example\n"\
	"\t\t\tnet ap config ssid_example psk_example"
#define ap_set_help_info \
	"net ap set <field> <value>]\n"\
	"\t\t\tnet ap set ssid ssid_example\n"\
	"\t\t\tnet ap set psk psk_example\n"\
	"\t\t\tnet ap set key_mgmt {WPA-PSK, NONE}\n"\
	"\t\t\tnet ap set wpa {CCMP, TKIP, NONE}\n"\
	"\t\t\tnet ap set rsn {CCMP, TKIP, NONE}\n"\
	"\t\t\tnet ap set proto <NONE, {WPA, RSN}>\n"\
	"\t\t\tnet ap set auth_alg {OPEN}\n"\
	"\t\t\tnet ap set group_rekey <seconds>\n"\
	"\t\t\tnet ap set strict_rekey <0, 1>\n"\
	"\t\t\tnet ap set gmk_rekey <seconds>\n"\
	"\t\t\tnet ap set ptk_rekey <seconds>\n"\
	"\t\t\tnet ap set hw_mode <b, g>\n"\
	"\t\t\tnet ap set 80211n <0, 1>\n"\
	"\t\t\tnet ap set channel <1 ~ 13>\n"\
	"\t\t\tnet ap set beacon_int <15 ~ 65535>\n"\
	"\t\t\tnet ap set dtim <1 ~ 255>\n"\
	"\t\t\tnet ap set max_num_sta <num>"
#define ap_get_help_info \
	"net ap get <field>\n"\
	"\t\t\tnet ap get ssid\n"\
	"\t\t\tnet ap get psk\n"\
	"\t\t\tnet ap get key_mgmt\n"\
	"\t\t\tnet ap get wpa\n"\
	"\t\t\tnet ap get rsn\n"\
	"\t\t\tnet ap get proto\n"\
	"\t\t\tnet ap get auth_alg\n"\
	"\t\t\tnet ap get group_rekey\n"\
	"\t\t\tnet ap get strict_rekey\n"\
	"\t\t\tnet ap get gmk_rekey\n"\
	"\t\t\tnet ap get ptk_rekey\n"\
	"\t\t\tnet ap get hw_mode\n"\
	"\t\t\tnet ap get 80211n\n"\
	"\t\t\tnet ap get channel\n"\
	"\t\t\tnet ap get beacon_int\n"\
	"\t\t\tnet ap get dtim\n"\
	"\t\t\tnet ap get max_num_sta"
#endif

static enum cmd_status cmd_wlan_ap_help_exec(char *cmd);

static const struct cmd2_data g_wlan_ap_cmds[] = {
	{ "config ",         7,  cmd_wlan_ap_config_exec, CMD_DESC(ap_config_help_info) },
	{ "set ",            4,  cmd_wlan_ap_set_exec, CMD_DESC(ap_set_help_info) },
	{ "get ",            4,  cmd_wlan_ap_get_exec, CMD_DESC(ap_get_help_info) },
	{ "enable",          6,  cmd_wlan_ap_enable_exec, CMD_DESC("enable the ap") },
	{ "reload",          6,  cmd_wlan_ap_reload_exec, CMD_DESC("reload ap") },
	{ "disable",         7,  cmd_wlan_ap_disable_exec, CMD_DESC("disable ap") },
	{ "sta num",         7,  cmd_wlan_ap_sta_num_exec, CMD_DESC("get the number and information of connected stations") },
	{ "sta info ",       9,  cmd_wlan_ap_sta_info_exec, CMD_DESC("sta info <num>, get the infomation of sta connected to ap") },
	{ "scan once",       9,  cmd_wlan_ap_scan_once_exec, CMD_DESC("scan once") },
	{ "scan result ",    12, cmd_wlan_ap_scan_result_exec, CMD_DESC("scan result <num>, get scan result") },
	{ "scan result_num", 15, cmd_wlan_ap_scan_result_num_exec, CMD_DESC("get scan result number") },
	{ "bss max count ",  14, cmd_wlan_ap_bss_max_count_exec, CMD_DESC("bss max count <num>, set bss max count") },
	{ "bss flush ",      10, cmd_wlan_ap_bss_flush_exec, CMD_DESC("bss flush <age>, flush the scan result after <age> senconds") },
	{ "help",            4,  cmd_wlan_ap_help_exec, CMD_DESC(CMD_HELP_DESC) },
};

static enum cmd_status cmd_wlan_ap_help_exec(char *cmd)
{
	return cmd2_help_exec(g_wlan_ap_cmds, cmd_nitems(g_wlan_ap_cmds), 16);
}

enum cmd_status cmd_wlan_ap_exec(char *cmd)
{
	int ret;

	ret = cmd2_exec(cmd, g_wlan_ap_cmds, cmd_nitems(g_wlan_ap_cmds));

	if (ret == -2) {
		CMD_ERR("cmd '%s' invalid arg\n", cmd);
	} else if (ret == -1) {
		CMD_ERR("cmd '%s' exec failed\n", cmd);
	}

	cmd_write_respond(CMD_STATUS_OK, "OK");
	return CMD_STATUS_ACKED;
}
#endif /* CONFIG_WLAN_AP */

#ifdef CONFIG_WLAN_MONITOR
static void cmd_wlan_monitor_rx_cb(uint8_t *data, uint32_t len, void *info)
{
	struct frame_info *p = info;

	CMD_LOG(1, "rx data %p, len %u, ", data, len);
	if (p) {
		CMD_LOG(1, "type 0x%02x, rx ch %d, ap ch %d, rssi %u, alg %d\n",
		        p->type, p->recv_channel, p->ap_channel, p->rssi, p->alg);
	} else {
		CMD_LOG(1, "info NULL\n");
	}
}

static enum cmd_status cmd_wlan_mon_set_rx_cb_exec(char *cmd)
{
	int32_t cnt, enable;

	cnt = cmd_sscanf(cmd, "%u", &enable);
	if (cnt != 1) {
		return CMD_STATUS_INVALID_ARG;
	}

	wlan_monitor_set_rx_cb(g_wlan_netif, enable ? cmd_wlan_monitor_rx_cb : NULL);
	return CMD_STATUS_OK;
}

static enum cmd_status cmd_wlan_mon_set_chan_exec(char *cmd)
{
	int ret;
	int32_t cnt, channel;

	cnt = cmd_sscanf(cmd, "%u", &channel);
	if (cnt != 1) {
		return CMD_STATUS_INVALID_ARG;
	}

	ret = wlan_monitor_set_channel(g_wlan_netif, channel);
	return (ret == 0) ? CMD_STATUS_OK : CMD_STATUS_FAIL;
}

static enum cmd_status cmd_wlan_mon_help_exec(char *cmd);

static const struct cmd_data g_wlan_mon_cmds[] = {
	{ "rx_cb",    cmd_wlan_mon_set_rx_cb_exec, CMD_DESC("Set monitor rx callback. Syntax: rx_cb <0|1>") },
	{ "set_chan", cmd_wlan_mon_set_chan_exec,  CMD_DESC("Set monitor channel. Syntax: set_chan <1~14>") },
	{ "help",     cmd_wlan_mon_help_exec,      CMD_DESC(CMD_HELP_DESC) },
};

static enum cmd_status cmd_wlan_mon_help_exec(char *cmd)
{
	return cmd_help_exec(g_wlan_mon_cmds, cmd_nitems(g_wlan_mon_cmds), 16);
}

enum cmd_status cmd_wlan_mon_exec(char *cmd)
{
	if (g_wlan_netif == NULL ||
		wlan_if_get_mode(g_wlan_netif) != WLAN_MODE_MONITOR) {
		CMD_ERR("wlan is not working on monitor mode\n");
		return CMD_STATUS_FAIL;
	}

	return cmd_exec(cmd, g_wlan_mon_cmds, cmd_nitems(g_wlan_mon_cmds));
}
#endif /* CONFIG_WLAN_MONITOR */

