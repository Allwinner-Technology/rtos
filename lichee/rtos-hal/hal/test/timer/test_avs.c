/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <hal_log.h>
#include <sunxi_hal_avs.h>

int cmd_test_hal_avs(int argc, char **argv)
{
    int c, ret;
    hal_avs_id_t id = 0;

    if (argc < 2)
    {
        hal_log_info("hal_avs [-i id]");
	return -1;
    }

    while ((c = getopt(argc, (char *const *)argv, "i:")) != -1)
    {
	switch(c)
	{
	    case 'i':
		id = (hal_avs_id_t)atoi(optarg);
		hal_log_info("id: %d", id);
		break;
	}
    }
    ret = hal_avs_init(id);
    if (ret) {
	hal_log_info("init avs id %d failed", id);
	return -1;
    }

    hal_avs_enable(id);
    hal_avs_pause(id);
    hal_avs_continue(id);
    return 0;
}

FINSH_FUNCTION_EXPORT_CMD(cmd_test_hal_avs, hal_avs, avs hal APIs tests)
