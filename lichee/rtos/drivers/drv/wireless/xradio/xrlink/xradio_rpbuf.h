/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _XRADIO_RPBUF_H_
#define _XRADIO_RPBUF_H_

#include "xrlink.h"

#define RPBUF_BUFFER_NAME_XRADIO_MTX    "xradio_mtx" // Master TX, Linux -> RTOS
#define RPBUF_BUFFER_NAME_XRADIO_MRX    "xradio_mrx" // Master RX, Linux <- RTOS
#define RPBUF_BUFFER_LENGTH_XRADIO_MTX (12 * 1024)//(12 * 1024)
#define RPBUF_BUFFER_LENGTH_XRADIO_MRX (20 * 1024)//(12 * 1024)
#define RPBUF_BUFFER_MRX_AGG_MAX        24

//#define RPBUF_NO_CHECK_RSP

enum xrlink_rpbuf_op {
	XR_TXBUS_OP_AUTO = 0,
	XR_TXBUS_OP_FORCE_TX,
	XR_TXBUS_OP_TX_RETRY,
	XR_TXBUS_OP_RESET_BUF,
	XR_TXBUS_OP_FLUSH_BUF
};

enum xrlink_rpbuf_status {
	XR_TXD_ST_SUCESS = 0,
	XR_TXD_ST_NO_MEM = 1,
	XR_TXD_ST_NO_QUEUE = 2,
	XR_TXD_ST_DATA_ERR = 3,
	XR_TXD_ST_NO_RSP = 4,
	XR_TXD_ST_BUS_TX_FAIL = 5,
};

int rpbuf_xradio_init(void);
int rpbuf_xradio_deinit(void);
int rpbuf_xradio_send(struct xradio_hdr hdr, void *data, int len, enum xrlink_rpbuf_op op);
#endif
