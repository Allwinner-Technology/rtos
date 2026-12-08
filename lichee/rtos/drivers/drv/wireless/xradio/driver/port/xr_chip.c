/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#include <sunxi-chips.h>
#include "xr_chip.h"

enum xr_chip_type xr_get_chip_type(void)
{
	int ver = sunxi_chip_alter_version();

	if (ver == SUNXI_CHIP_ALTER_VERSION_V821)
		return XR_CHIP_TYPE_V821;
	else if (ver == SUNXI_CHIP_ALTER_VERSION_V821B)
		return XR_CHIP_TYPE_V821B;
	else
		return XR_CHIP_TYPE_NONE;
}

