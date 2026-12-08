/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#include "pal_efpg.h"
#include "sunxi_hal_efuse.h"

#ifdef CONFIG_DRIVERS_EFUSE

int PalEfpgReadAll(uint32_t start, uint32_t num, uint8_t *data)
{
	return hal_efuse_read_ext(start, num, data);
}

#else

int PalEfpgReadAll(uint32_t start, uint32_t num, uint8_t *data)
{
	return -1;
}

#endif

