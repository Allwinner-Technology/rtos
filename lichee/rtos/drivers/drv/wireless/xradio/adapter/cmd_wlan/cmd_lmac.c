/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#include <console.h>

extern void xradio_drv_cmd(int argc, const char **arg);

static int cmd_lmac_exec(int argc, char *argv[])
{
	if (argc > 1) {
		xradio_drv_cmd(argc - 1, (const char **)&argv[1]);
	}

	return 0;
}

FINSH_FUNCTION_EXPORT_CMD(cmd_lmac_exec, lmac, lmac testcmd);
