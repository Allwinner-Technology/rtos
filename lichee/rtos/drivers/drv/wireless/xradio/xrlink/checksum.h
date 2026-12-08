/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __XR_CHECKSUM_H__
#define __XR_CHECKSUM_H__

#define	CRC_POLY_16		0xA001
#define	CRC_START_16	0x0000

uint16_t xradio_crc_16(const uint8_t *input_str, uint32_t num_bytes);

#endif
