/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _CMD_WLAN_H_
#define _CMD_WLAN_H_

#ifdef __cplusplus
extern "C" {
#endif

enum cmd_status cmd_wlan_mode_exec(char *cmd);
enum cmd_status cmd_wlan_sta_exec(char *cmd);
enum cmd_status cmd_wlan_ap_exec(char *cmd);
enum cmd_status cmd_wlan_mon_exec(char *cmd);

#ifdef __cplusplus
}
#endif

#endif /* _CMD_WLAN_H_ */
