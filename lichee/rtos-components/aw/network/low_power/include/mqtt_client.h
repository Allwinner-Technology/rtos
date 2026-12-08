/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef __MQTT_CLIENT__H__
#define __MQTT_CLIENT__H__

#include "core_mqtt.h"
#include "core_mqtt_state.h"
#include "port_network.h"

#define CONNECT_WITH_TLS 0

#define BROKER_ENDPOINT                               "rtpeer.allwinnertech.com"
#define BROKER_ENDPOINT_LENGTH                        ( ( uint16_t ) ( sizeof( BROKER_ENDPOINT ) - 1 ) )

#if CONNECT_WITH_TLS
#define BROKER_PORT    ( 8883 )
#else
#define BROKER_PORT    ( 1883 )
#endif

#define KEEPALIVE_INTERVAL_MS		              ( 60U )
#define MQTT_RECONNECT_INTERVAL                       ( 300U )
#define MQTT_MAX_RECONNECT_ATTEMPTS                   ( 5U )
#define MQTT_KEEP_ALIVE_INTERVAL_SECONDS_SERVER       ( 60U )
#define CONNACK_RECV_TIMEOUT_MS                       ( 1000U )
#define OUTGOING_PUBLISH_RECORD_LEN                   ( 10U )
#define INCOMING_PUBLISH_RECORD_LEN                   ( 10U )

int mqtt_low_power_keepalive_demo(void);
int mqtt_low_power_keepalive_demo_deinit(void);

#endif
