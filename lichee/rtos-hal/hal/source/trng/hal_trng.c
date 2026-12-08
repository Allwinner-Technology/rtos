/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#include "stdio.h"
#include <hal_mutex.h>
#include "sunxi_hal_trng.h"
#include "drv_trng.h"

static hal_mutex_t trng_mutex = NULL;

#define HAL_TRNG_JITTER_TEST_ENABLE 0
HAL_TRNG_Status HAL_TRNG_Extract(uint8_t type, uint32_t random[4])
{
	HAL_TRNG_Status ret = HAL_TRNG_STATUS_OK;
	uint64_t actime = 0;
	uint64_t access_time = 0;

	if (!trng_mutex)
		trng_mutex = hal_mutex_create();

	hal_mutex_lock(trng_mutex);

	DRV_Trng_Init(&actime);
	#if HAL_TRNG_JITTER_TEST_ENABLE
	if(DRV_Trng_Jitter_Test(&actime) != 0) {
		printf("HAL TRNG: jitter test failed\n");
		ret = HAL_TRNG_STATUS_ERROR;
		goto out;
	}
	#endif
	if(DRV_Trng_Extract(type, random, &actime) != 0) {
		printf("HAL TRNG: jitter extract failed\n");
		ret = HAL_TRNG_STATUS_ERROR;
		goto out;
	}
	access_time = DRV_Trng_Reg_Access_Time();
	if(access_time != actime) {
		printf("HAL TRNG: actually time(%lu) != trng_reg_access_time(%lu)\n", (unsigned long)actime, (unsigned long)access_time);
		ret = HAL_TRNG_STATUS_ERROR;
		goto out;
	}

out:
	DRV_Trng_Deinit();
	hal_mutex_unlock(trng_mutex);
	return ret;
}

