/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#include <stdio.h>
#include "bt_ctrl.h"

#ifdef CONFIG_ARCH_RISCV_RV64

#define BT_EVENT_ID_MAX    (2)

static bt_event_cb_func bt_event_profile[BT_EVENT_ID_MAX] = {0};

int bt_event_register(uint8_t event, bt_event_cb_func cb)
{
	if (event >= BT_EVENT_ID_MAX)
		return -1;
	bt_event_profile[event] = cb;
	return 0;
}

int bt_event_notify(uint8_t event, uint8_t value, const uint8_t * pBuffStart, uint32_t buffOffset, uint32_t buffLen)
{
	if (event >= BT_EVENT_ID_MAX)
		return -1;

	if (bt_event_profile[event])
		bt_event_profile[event](value, pBuffStart, buffOffset, buffLen);
	return 0;
}
#endif
