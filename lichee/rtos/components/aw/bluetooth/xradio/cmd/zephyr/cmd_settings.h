/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _CMD_SETTINGS_H_
#define _CMD_SETTINGS_H_

#ifdef __cplusplus
extern "C" {
#endif

#ifdef CONFIG_SETTINGS

enum cmd_status cmd_settings_exec(char *cmd);

#endif /* CONFIG_SETTINGS */

#ifdef __cplusplus
}
#endif

#endif /* _CMD_SETTINGS_H_ */

