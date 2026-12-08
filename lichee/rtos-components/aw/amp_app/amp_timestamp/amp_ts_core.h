/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __AMP_TIMESTAMP_CORE_H__
#define __AMP_TIMESTAMP_CORE_H__

#include <stdint.h>

struct amp_counter_ops;

typedef struct amp_counter {
	uint32_t type;
	uint32_t count_freq;
	struct amp_counter_ops *ops;
	unsigned long reg_base_addr;
	void *priv;
} amp_counter_t;

typedef struct amp_counter_ops {
	int (*init)(amp_counter_t *);
	uint64_t (*read_counter)(const amp_counter_t *);
} amp_counter_ops_t;

extern amp_counter_ops_t g_arm_arch_counter_ops;
extern amp_counter_ops_t g_thead_riscv_arch_counter_ops;

#endif /* __AMP_TIMESTAMP_CORE_H__ */
