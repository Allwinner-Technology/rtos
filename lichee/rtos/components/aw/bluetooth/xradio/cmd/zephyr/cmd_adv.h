/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _CMD_ADV_H_
#define _CMD_ADV_H_

#if defined(CONFIG_BLEHOST)

#ifdef __cplusplus
extern "C" {
#endif

enum cmd_status cmd_adv_exec(char *cmd);

#ifdef __cplusplus
}
#endif

#endif /* defined(CONFIG_BLEHOST) */

#endif /* _CMD_ADV_H_ */
