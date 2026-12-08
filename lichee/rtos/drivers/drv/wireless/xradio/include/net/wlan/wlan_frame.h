/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _NET_WLAN_WLAN_FRAME_H_
#define _NET_WLAN_WLAN_FRAME_H_

#include "net/wlan/wlan_defs.h"

#ifdef __cplusplus
extern "C" {
#endif

uint32_t wlan_construct_beacon(uint8_t *frm, uint32_t len,
                               const uint8_t sa[IEEE80211_ADDR_LEN],
                               const uint8_t da[IEEE80211_ADDR_LEN],
                               const uint8_t bssid[IEEE80211_ADDR_LEN],
                               const uint8_t *ssid, size_t ssidlen,
                               uint8_t ch);
uint32_t wlan_construct_probereq(uint8_t *frm, uint32_t len,
                                 const uint8_t sa[IEEE80211_ADDR_LEN],
                                 const uint8_t da[IEEE80211_ADDR_LEN],
                                 const uint8_t bssid[IEEE80211_ADDR_LEN],
                                 const uint8_t *ssid, size_t ssidlen);
uint32_t wlan_construct_probersp(uint8_t *frm, uint32_t len,
                                 const uint8_t sa[IEEE80211_ADDR_LEN],
                                 const uint8_t da[IEEE80211_ADDR_LEN],
                                 const uint8_t bssid[IEEE80211_ADDR_LEN],
                                 const uint8_t *ssid, size_t ssidlen,
                                 uint8_t ch);
uint32_t wlan_construct_assocreq(uint8_t *frm, uint32_t len,
                                 const uint8_t sa[IEEE80211_ADDR_LEN],
                                 const uint8_t da[IEEE80211_ADDR_LEN],
                                 const uint8_t bssid[IEEE80211_ADDR_LEN],
                                 const uint8_t *ssid, size_t ssidlen);
uint32_t wlan_construct_assocrsp(uint8_t *frm, uint32_t len,
                                 const uint8_t sa[IEEE80211_ADDR_LEN],
                                 const uint8_t da[IEEE80211_ADDR_LEN],
                                 const uint8_t bssid[IEEE80211_ADDR_LEN]);
uint32_t wlan_construct_reassocreq(uint8_t *frm, uint32_t len,
                                   const uint8_t sa[IEEE80211_ADDR_LEN],
                                   const uint8_t da[IEEE80211_ADDR_LEN],
                                   const uint8_t bssid[IEEE80211_ADDR_LEN],
                                   const uint8_t *ssid, size_t ssidlen);
uint32_t wlan_construct_reassocrsp(uint8_t *frm, uint32_t len,
                                   const uint8_t sa[IEEE80211_ADDR_LEN],
                                   const uint8_t da[IEEE80211_ADDR_LEN],
                                   const uint8_t bssid[IEEE80211_ADDR_LEN]);
uint32_t wlan_construct_disassocreq(uint8_t *frm, uint32_t len,
                                    const uint8_t sa[IEEE80211_ADDR_LEN],
                                    const uint8_t da[IEEE80211_ADDR_LEN],
                                    const uint8_t bssid[IEEE80211_ADDR_LEN]);
uint32_t wlan_construct_atim(uint8_t *frm, uint32_t len,
                             const uint8_t sa[IEEE80211_ADDR_LEN],
                             const uint8_t da[IEEE80211_ADDR_LEN],
                             const uint8_t bssid[IEEE80211_ADDR_LEN]);
uint32_t wlan_construct_auth(uint8_t *frm, uint32_t len,
                             const uint8_t sa[IEEE80211_ADDR_LEN],
                             const uint8_t da[IEEE80211_ADDR_LEN],
                             const uint8_t bssid[IEEE80211_ADDR_LEN]);
uint32_t wlan_construct_deauth(uint8_t *frm, uint32_t len,
                               const uint8_t sa[IEEE80211_ADDR_LEN],
                               const uint8_t da[IEEE80211_ADDR_LEN],
                               const uint8_t bssid[IEEE80211_ADDR_LEN]);
uint32_t wlan_construct_action(uint8_t *frm, uint32_t len,
                               const uint8_t sa[IEEE80211_ADDR_LEN],
                               const uint8_t da[IEEE80211_ADDR_LEN],
                               const uint8_t bssid[IEEE80211_ADDR_LEN]);
uint32_t wlan_construct_sa_query(uint8_t *frm, uint32_t len,
                                 const uint8_t sa[IEEE80211_ADDR_LEN],
                                 const uint8_t da[IEEE80211_ADDR_LEN],
                                 const uint8_t bssid[IEEE80211_ADDR_LEN]);
uint32_t wlan_construct_nulldata(uint8_t *frm, uint32_t len,
                                 const uint8_t sa[IEEE80211_ADDR_LEN],
                                 const uint8_t da[IEEE80211_ADDR_LEN],
                                 const uint8_t bssid[IEEE80211_ADDR_LEN]);
uint32_t wlan_construct_data(uint8_t *frm, uint32_t len,
                             const uint8_t sa[IEEE80211_ADDR_LEN],
                             const uint8_t da[IEEE80211_ADDR_LEN],
                             const uint8_t bssid[IEEE80211_ADDR_LEN]);
uint32_t wlan_construct_qosdata(uint8_t *frm, uint32_t len,
                                const uint8_t sa[IEEE80211_ADDR_LEN],
                                const uint8_t da[IEEE80211_ADDR_LEN],
                                const uint8_t bssid[IEEE80211_ADDR_LEN]);
uint32_t wlan_construct_arpreq(uint8_t *frm, uint32_t len,
                               const uint8_t sa[IEEE80211_ADDR_LEN],
                               const uint8_t da[IEEE80211_ADDR_LEN],
                               const uint8_t bssid[IEEE80211_ADDR_LEN],
                               const uint8_t *src_ip);

#ifdef __cplusplus
}
#endif

#endif /* _NET_WLAN_WLAN_FRAME_H_ */