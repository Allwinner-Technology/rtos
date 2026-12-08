/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#include <stdio.h>
#include <string.h>

#include "xr_bt.h"
#include "xr_bt_main.h"
#include "xr_bt_device.h"

#include "xr_ble_mesh_defs.h"

#define TAG "EXAMPLE_INIT"
void ble_mesh_get_dev_uuid(uint8_t *dev_uuid)
{
	if (dev_uuid == NULL) {
		XR_LOGE(TAG, "%s, Invalid device uuid", __func__);
		return;
	}

	/* Copy device address to the device uuid with offset equals to 2 here.
	 * The first two bytes is used for matching device uuid by Provisioner.
	 * And using device address here is to avoid using the same device uuid
	 * by different unprovisioned devices.
	 */
	memcpy(dev_uuid + 2, xr_bt_dev_get_address(), BD_ADDR_LEN);
}

