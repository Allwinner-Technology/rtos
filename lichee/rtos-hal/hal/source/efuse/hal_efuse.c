/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#include <stdio.h>
#include <string.h>

#include <sunxi_hal_efuse.h>
#include <sunxi_hal_common.h>
#include <hal_mem.h>
#include "platform_efuse.h"

uint32_t efuse_dram_read_key(uint key_index)
{
	uint32_t *dram_data = (uint32_t *)EFUSE_DRAM;
	return dram_data[key_index / 4];
}

int hal_efuse_read_ext(uint32_t start_bit, uint32_t bit_num, uint8_t *data)
{
	printf("efuse base dram addr:0x%x\n", EFUSE_DRAM);

	if ((data == NULL) ||
		(start_bit >= EFUSE_BIT_NUM) ||
		(bit_num == 0) ||
		(bit_num > EFUSE_BIT_NUM) ||
		(start_bit + bit_num > EFUSE_BIT_NUM)) {
		printf("arg error: start bit %u, bit num %u, data 0x%p\n", start_bit, bit_num, data);
		return EFUSE_ERR_ARG;
	}

	uint32_t start_word = start_bit / 32;
	uint8_t word_shift = start_bit % 32;
	uint8_t word_cnt = (start_bit + bit_num) / 32 - start_word;
	if ((start_bit + bit_num) % 32)
		word_cnt ++;

	uint32_t *sid_data = hal_malloc(word_cnt * 4);
	if (!sid_data) {
		printf("efuse malloc %d bytes error\n", word_cnt * 4);
		return EFUSE_ERR_ARG;
	}
	int i;
	for (i = 0; i < word_cnt; i++) {
		sid_data[i] = efuse_dram_read_key((start_word + i) * 4);
	}
	if (word_shift) {
		for (i = 0; i < word_cnt - 1; i++) {
			sid_data[i] = (sid_data[i] >> word_shift) | (sid_data[i + 1] << (32 - word_shift));
		}
		sid_data[i] = (sid_data[i] >> word_shift);
	}

	((uint8_t*)sid_data)[(bit_num - 1) / 8] &= ((1 << (bit_num % 8 == 0 ? 8 : bit_num % 8)) - 1);
	memcpy(data, (uint8_t*)sid_data, (bit_num + 7) / 8);

	hal_free(sid_data);

	return 0;
}

int hal_efuse_get_chipid(unsigned char *buffer)
{
	return hal_efuse_read_ext(CHIPID_OFFSET, CHIPID_BIT_LEN, buffer);
}

#if CONFIG_ARCH_SUN300IW1
int hal_efuse_get_pmc_enable(unsigned char *buffer)
{
	return hal_efuse_read_ext(PMC_ENABLE_OFFSET, PMC_ENABLE_BIT_LEN, buffer);
}
#endif
