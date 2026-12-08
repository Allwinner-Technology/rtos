/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __SLAVE_WLAN_H__
#define __SLAVE_WLAN_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "xrlink_debug.h"

typedef enum {
    WIFI_COUNTRY_CODE_AU = 0,
    WIFI_COUNTRY_CODE_CA,
    WIFI_COUNTRY_CODE_CN,
    WIFI_COUNTRY_CODE_DE,
    WIFI_COUNTRY_CODE_EU,
    WIFI_COUNTRY_CODE_FR,
    WIFI_COUNTRY_CODE_JP,
    WIFI_COUNTRY_CODE_RU,
    WIFI_COUNTRY_CODE_SA,
    WIFI_COUNTRY_CODE_US,
    WIFI_COUNTRY_CODE_NONE
} wifi_country_code_t;

typedef struct {
    wifi_country_code_t code;
} wifi_country_code_info_t;

typedef int (*wlan_user_msg_cb)(void);

int wlan_net_ctrl_init(void);
int wlan_net_ctrl_deinit(void);
int wlan_net_ctrl_msg_register(wlan_user_msg_cb init_cb, wlan_user_msg_cb deinit_cb);

int wifi_set_countrycode(wifi_country_code_t countrycode);
wifi_country_code_t wifi_get_countrycode(void);

#ifdef __cplusplus
}
#endif

#endif
