/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _CMD_BLE_H_
#define _CMD_BLE_H_

#ifdef __cplusplus
extern "C" {
#endif

#ifdef CONFIG_BLEHOST

enum cmd_status cmd_ble_exec(char *cmd);

#endif /* CONFIG_BLEHOST */

#ifdef __cplusplus
}
#endif

#endif /* _CMD_BLE_H_ */

