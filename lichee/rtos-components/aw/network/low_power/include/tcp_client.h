/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef __TCP_CLIENT__H__
#define __TCP_CLIENT__H__

#include "lwip/arch.h"
#include "lwip/api.h"
#include "lwip/netdb.h"

// #define TCP_SERVER_IP                  "rtpeer.allwinnertech.com" //"221.4.213.86"
// #define TCP_SERVER_PORT                ( 3001U )
#define TCP_HEART_INTERVAL             ( 60U )
#define TCP_RECONNECT_INTERVAL         ( 300U )
#define TCP_MAX_RECONNECT_ATTEMPTS     ( 5U )

#define TCP_SELECT_TIMEOUT             (10)  //总时长10s
#define TCP_SELECT_PER_TIMEOUT_US      (5*1000)  //每次5ms
#define TCP_SELECT_PER_TIMEOUT_MAX     (TCP_SELECT_TIMEOUT*1000*1000/TCP_SELECT_PER_TIMEOUT_US) //超时次数

int tcp_low_power_keepalive_demo(void);
int tcp_low_power_keepalive_demo_deinit(void);

#endif
