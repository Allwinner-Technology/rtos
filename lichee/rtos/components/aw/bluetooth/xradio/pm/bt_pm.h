/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _BT_PM_H_
#define _BT_PM_H_

#ifdef __cplusplus
extern "C" {
#endif

void bt_pm_init(void);
void bt_pm_deinit(void);
void bt_pm_lock(void);
void bt_pm_unlock(void);

#ifdef __cplusplus
}
#endif

#endif/* _BT_PM_H_ */
