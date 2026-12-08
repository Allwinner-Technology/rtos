/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __XR_LINK_H__
#define __XR_LINK_H__

#include "bt_command.h"

#define XRLINK_TX_QUEUE_SIZE                    512
#define XRLINK_RX_QUEUE_SIZE                    256

#define XRLINK_RX_DATA_PAUSE_FLAG_XRLINK_RXQ    (1 << 0)
#define XRLINK_RX_DATA_PAUSE_FLAG_MBUF_LIMIT    (1 << 1)
#define XRLINK_RX_DATA_PAUSE_FLAG_WIFI_DRV_TXQ  (1 << 2)

typedef void(*xrlink_recv_cb)(uint8_t *data, uint32_t len);

int bt_xradio_link_send_raw_data(uint8_t *data, uint32_t len, void *info);

int bt_xradio_link_reg_recv_cb(xrlink_recv_cb cb);

int bt_xradio_link_init(int is_ultra_standby);

void bt_xradio_link_deinit(int is_ultra_standby);

int bt_xrlink_net_to_host(uint8_t *buff, uint16_t len);

int bt_xradio_link_rx_data_pause(uint32_t flag);
int bt_xradio_link_rx_data_resume(uint32_t flag);
int bt_xradio_link_wifi_drv_txq_lock(void);

void bt_xradio_link_rx_buf_status_ind(uint8_t req,
		uint32_t mem_sum, uint32_t mem_max);

int bt_xradio_link_request_firmware(struct param_wlan_bin *param, void *data, protocol_cmd_dev_op_t type);
void bt_xradio_link_release_firmware(uint8_t type);

#endif
