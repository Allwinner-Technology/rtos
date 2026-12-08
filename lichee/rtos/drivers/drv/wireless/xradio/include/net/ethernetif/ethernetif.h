/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _NET_ETHERNETIF_ETHERNETIF_H_
#define _NET_ETHERNETIF_ETHERNETIF_H_

#include "lwip/netif.h"
#include "sys/mbuf.h"

#ifdef __cplusplus
extern "C" {
#endif

#if defined(CONFIG_ARCH_SUN20IW2P1)
#define MBUF_FREE_BY_ETHERNETIF 0
#else
#define MBUF_FREE_BY_ETHERNETIF 1
#endif

enum wlan_mode {
  WLAN_MODE_STA = 0,   /* Infrastructure station */
  WLAN_MODE_HOSTAP,    /* Software Access Point */
  WLAN_MODE_MONITOR,   /* Monitor mode */
  WLAN_MODE_NUM,
  WLAN_MODE_INVALID = WLAN_MODE_NUM,
  WLAN_MODE_NONE = WLAN_MODE_NUM,
};

struct netif *ethernetif_create(enum wlan_mode mode);
void ethernetif_delete(struct netif *nif);
err_t ethernetif_input(struct netif *nif, struct pbuf *p);
#if (LWIP_MBUF_SUPPORT == 0)
#if MBUF_FREE_BY_ETHERNETIF
err_t ethernetif_raw_input(struct netif *nif, struct mbuf *m, u16_t len);
#else
err_t ethernetif_raw_input(struct netif *nif, uint8_t *data, u16_t len);
#endif /* MBUF_FREE_BY_ETHERNETIF */
#endif
enum wlan_mode ethernetif_get_mode(struct netif *nif);
void *ethernetif_get_state(struct netif *nif);
#ifdef CONFIG_STA_SOFTAP_COEXIST
int ethernetif_set_state(struct netif *nif, void *ifp);
#endif

#ifdef CONFIG_MUTIL_NET_STACK
struct mbuf *eth_raw_to_mbuf(uint8_t *buff, uint16_t len);
#ifdef CONFIG_STA_SOFTAP_COEXIST
int ethernetif_host_to_wlan(uint8_t *buff, uint16_t len, enum wlan_mode mode);
#else
int ethernetif_host_to_wlan(uint8_t *buff, uint16_t len);
#endif
#endif

struct netif *ethernetif_get_netif(enum wlan_mode mode);

#ifdef CONFIG_MUTIL_NET_STACK
#define CONFIG_HOST_PORT_RANGE_START CONFIG_COMPONENTS_LWIP_PORT_START
#define CONFIG_HOST_PORT_RANGE_END 65535
#define DHCP_PORT_CLIENT	67
#define DHCP_PORT_SERVER	68
#define DNS_PORT		53
#define SNTP_PORT		123
#endif

#ifdef __cplusplus
}
#endif

#endif /* _NET_ETHERNETIF_ETHERNETIF_H_ */
