/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#include <console.h>
#include "cmd_util.h"

extern int xrbtc_cmd_exec(uint8_t * pCmd);

#define BTC_CMD_BUF_SIZE    128

static char btc_cmd_buf[BTC_CMD_BUF_SIZE];

static void btc_exec(int argc, char *argv[])
{
	int i, len;
	int left = BTC_CMD_BUF_SIZE;
	char *ptr = btc_cmd_buf;

	*ptr = '\0';
	for (i = 1; i < argc && left >= 2; ++i) {
		len = cmd_strlcpy(ptr, argv[i], left);
		ptr += len;
		left -= len;
		if (i < argc - 1 && left >= 2) {
			*ptr++ = ' ';
			*ptr = '\0';
			left -= 1;
		}
	}
	*ptr = '\0';

	xrbtc_cmd_exec((unsigned char *)btc_cmd_buf);
}

FINSH_FUNCTION_EXPORT_CMD(btc_exec, xbtc, bluetooth controller command);


