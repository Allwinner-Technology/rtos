/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __XR_COEX_H__
#define __XR_COEX_H__

#include <stdint.h>

/* return 0: wlan cpu is stop; else wlan cpu is running */
int xr_coex_get_wlan_status(void);
int xr_coex_release_wireless_sys(uint8_t enable);
int xr_coex_wakeup_wireless_sys(uint8_t enable);
int xr_coex_get_freq_offset_from_efuse(uint8_t *freq_offset);
int xr_coex_init(void);
int xr_coex_deinit(void);
#if CONFIG_BT_CLOSE_WLAN_FREQ_AUTO_ALIGN
int xr_coex_set_freq_auto_align(uint8_t msg_call, uint8_t sta_connect, uint8_t coex_status);
#endif
#endif

