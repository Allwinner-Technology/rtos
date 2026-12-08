/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _CMD_DHCPS_H_
#define _CMD_DHCPS_H_

#if PRJCONF_NET_EN

#ifdef __cplusplus
extern "C" {
#endif

enum cmd_status cmd_dhcps_exec(char *cmd);

#ifdef __cplusplus
}
#endif

#endif /* PRJCONF_NET_EN */
#endif /* _CMD_DHCPS_H_ */
