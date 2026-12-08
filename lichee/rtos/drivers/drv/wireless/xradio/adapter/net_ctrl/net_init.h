/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _WLAN_NET_INIT_H_
#define _WLAN_NET_INIT_H_

#ifdef __cplusplus
extern "C" {
#endif

typedef enum wlan_init_status {
	WLAN_STATUS_NO_INIT = 0,
	WLAN_STATUS_INITED,
} wlan_init_status;

void net_core_init(void);
int xr_wlan_on(int mode);
int xr_wlan_off(void);
wlan_init_status wlan_get_init_status(void);
void wlan_set_init_status(wlan_init_status status);

#ifdef __cplusplus
}
#endif

#endif /* _WLAN_NET_INIT_H_ */
