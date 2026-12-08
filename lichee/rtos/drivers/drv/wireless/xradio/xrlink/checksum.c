/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */

#include "stdio.h"
#include "checksum.h"
#include "kernel/os/os_stby.h"


xr_unsaved_bss
static uint16_t crc_tab16[256];
xr_unsaved_bss
static uint8_t crc_init = 0;

static void xradio_init_crc16_tab(void)
{
	uint16_t i;
	uint16_t j;
	uint16_t crc;
	uint16_t c;

	for (i = 0; i < 256; i++) {
		crc = 0;
		c   = i;

		for (j = 0; j < 8; j++) {
			if ((crc ^ c) & 0x0001)
				crc = (crc >> 1)  ^ CRC_POLY_16;
			else
				crc = crc >> 1;
			c = c >> 1;
		}

		crc_tab16[i] = crc;
	}
	crc_init = 1;
}

uint16_t xradio_crc_16(const uint8_t *input_str, uint32_t num_bytes)
{
	uint16_t crc;
	const unsigned char *ptr;
	uint32_t a;

	if (!crc_init)
		xradio_init_crc16_tab();

	crc = CRC_START_16;
	ptr = input_str;

//	printf("num_bytes=%d\n",num_bytes);
	if (ptr != NULL) {
		for (a = 0; a < num_bytes; a++) {
			crc = (crc >> 8) ^ crc_tab16[(crc ^ (uint16_t) *ptr++) & 0x00FF];
//			if (num_bytes < 800)
//				printf("a=%d,crc=%d\n",a,crc);
		}
	}
	return crc;
}
