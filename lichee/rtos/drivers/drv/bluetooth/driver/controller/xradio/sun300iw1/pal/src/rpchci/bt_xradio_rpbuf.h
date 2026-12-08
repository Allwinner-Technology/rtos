/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _XRADIO_RPBUF_H_
#define _XRADIO_RPBUF_H_

#define BT_RPBUF_BUFFER_LENGTH_XRADIO_TX (12 * 1024)
#define BT_RPBUF_BUFFER_LENGTH_XRADIO_RX (12 * 1024)

int bt_rpbuf_xradio_init(void);
int bt_rpbuf_xradio_deinit(void);
int bt_rpbuf_xradio_txdata(void *data_send, int data_len, uint8_t force);

int bt_rpmsg_xradio_init(void);
void bt_rpmsg_xradio_deinit(void);
int bt_rpmsg_xradio_transmit(void *data, uint32_t len);

//int xradio_hwio_read(uint8_t *buf, uint16_t len);
//int xradio_hwio_read_cancel(void);
//int xradio_hwio_tx_ind(uint8_t level);
#endif
