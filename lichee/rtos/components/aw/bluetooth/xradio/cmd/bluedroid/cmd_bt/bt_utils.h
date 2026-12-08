/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _BT_UTILS_H_
#define _BT_UTILS_H_

#include <string.h>
#include <stdlib.h>
#include <stdio.h>

static inline int str2bda(char * strmac, xr_bd_addr_t bda)
{
	uint8_t i;
	uint8_t *p;
	char *str, *next;

	if (strmac == NULL)
		return -1;

	p = bda;
	str = strmac;

	for (i = 0; i < 6; ++i) {
		p[i] = str ? strtoul(str, &next, 16) : 0;
		if (str)
			str = (*next) ? (next + 1) : next;
	}
	return 0;
}

static inline void bda2str(xr_bd_addr_t bda, char *bda_str)
{
	if (bda == NULL || bda_str == NULL) {
		return;
	}

	uint8_t *p = bda;
	sprintf(bda_str, "%02x:%02x:%02x:%02x:%02x:%02x",
	        p[0], p[1], p[2], p[3], p[4], p[5]);
}

static inline void bda2str_dump(char *prefex, xr_bd_addr_t bda)
{
	if (bda == NULL) {
		return;
	}

	uint8_t *p = bda;
	printf("%s %02x:%02x:%02x:%02x:%02x:%02x\n", prefex,
			p[0], p[1], p[2], p[3], p[4], p[5]);
}

#endif