/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _XRADIO_RPMSG_H_
#define _XRADIO_RPMSG_H_

int rpmsg_xradio_transmit(void *data, uint32_t len);
int rpmsg_xradio_init(void);
void rpmsg_xradio_deinit(void);

#endif
