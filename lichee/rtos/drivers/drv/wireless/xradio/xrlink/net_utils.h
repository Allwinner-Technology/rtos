/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __NET_UTIS_H__
#define __NET_UTIS_H__

void net_parse_frame(const char *func, uint8_t *eth_data, uint16_t len,
		uint8_t tx, uint32_t flags);
#endif
