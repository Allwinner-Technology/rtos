/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _NET_WLAN_WLAN_COMMON_H_
#define _NET_WLAN_WLAN_COMMON_H_

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* WLAN event */
typedef void (*wlan_event_cb_func)(uint32_t param0, uint32_t param1);

wlan_event_cb_func wlan_event_register_cb(wlan_event_cb_func cb);
int wlan_event_notify(uint32_t param0, uint32_t param1);

#ifdef __cplusplus
}
#endif

#endif /* _NET_WLAN_WLAN_COMMON_H_ */
