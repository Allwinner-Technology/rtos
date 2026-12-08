/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __XRADIO_TXRX_H__
#define __XRADIO_TXRX_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "xrlink.h"
#include "xrlink_debug.h"

int xrlink_get_data_tx_queued_num(void);
int xrlink_send_data2host(uint8_t type, void *data, uint16_t len, uint8_t force_tx, uint8_t mbuf);
int xrlink_flush_send_data2host(void);
int xrlink_send_cmd_ack(void *data, uint16_t data_len);
int xrlink_rx_com_process(struct xradio_hdr *xr_hdr, void *cfm, uint16_t cfm_len, uint8_t data_buf, uint8_t force_tx);
int xrlink_rx_data_process(void *data, uint16_t len, uint8_t type, uint8_t force_tx, uint8_t flag);
int xrlink_tx_com_cb(void *data, int data_len, int buf_sz);
int xrlink_data_tx_callback(void *data, int data_len, int buf_sz);
int xrlink_master_rx_ready_set(uint8_t ready);

int xrlink_tranc_early_init(void);
void xrlink_tranc_early_deinit(void);
int xrlink_tranc_init(void);
void xrlink_tranc_deinit(void);

#ifdef __cplusplus
}
#endif
#endif
