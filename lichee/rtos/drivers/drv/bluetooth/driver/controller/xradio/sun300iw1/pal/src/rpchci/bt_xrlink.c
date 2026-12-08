/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bt_xrlink.h"
#include "bt_xradio_rpbuf.h"
#include "kernel/os/os.h"


static uint8_t bt_xr_link_enable;
int bt_xradio_link_init(int is_ultra_standby)
{
	bt_rpmsg_xradio_init();
	//bt_rpbuf_xradio_init();
	bt_xr_link_enable = 1;
	return 0;
}

void bt_xradio_link_deinit(int is_ultra_standby)
{
	if (!bt_xr_link_enable) {
		printf("xrlink aready deinit\n");
		return ;
	}
	bt_xr_link_enable = 0;
	//bt_rpbuf_xradio_deinit();
	bt_rpmsg_xradio_deinit();
}
