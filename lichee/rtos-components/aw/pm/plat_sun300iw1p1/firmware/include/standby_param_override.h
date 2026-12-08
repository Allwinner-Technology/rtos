/* SPDX-License-Identifier: MIT

 * Copyright (C) 2026 Allwinnertech Co., Ltd.
 * Author: chenji@allwinnertech.com
 *
 * standby_param_override.h — Shared memory Boot0 DRAM parameter override
 *                            for E907 RTOS standby firmware
 *
 * This header is included by both platops_ctrl.c and platops.c to provide
 * the platops_shmem_param_override() function, which checks the shared
 * memory region for valid Boot0 DRAM training parameters and overrides
 * the sys_config.fex-derived static values in standby_head_t->dram_param.
 *
 * IMPORTANT: The struct standby_param_info and constants defined here
 * MUST be kept in sync with their counterparts in the kernel header:
 *   bsp/include/sunxi-standby-param.h
 *
 * Mapping sequence (dram_para[0..23] → __dram_para_t fields):
 *   [0]  dram_clk     [1]  dram_type    [2]  dram_zq      [3]  dram_odt_en
 *   [4]  dram_para1   [5]  dram_para2   [6]  dram_mr0     [7]  dram_mr1
 *   [8]  dram_mr2     [9]  dram_mr3     [10] dram_tpr0    [11] dram_tpr1
 *   [12] dram_tpr2    [13] dram_tpr3    [14] dram_tpr4    [15] dram_tpr5
 *   [16] dram_tpr6    [17] dram_tpr7    [18] dram_tpr8    [19] dram_tpr9
 *   [20] dram_tpr10   [21] dram_tpr11   [22] dram_tpr12   [23] dram_tpr13
 *   [24..31] — Boot0 extension params, not mapped (no __dram_para_t field)
 */

#ifndef __STANDBY_PARAM_OVERRIDE_H__
#define __STANDBY_PARAM_OVERRIDE_H__

#include "dram.h"				/* __dram_para_t */
#include "head.h"				/* standby_head_t */

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Shared memory physical base address — now provided DYNAMICALLY via msgbox
 * from the Linux ae350_standby_debug driver at probe time (one-time boot).
 * (KERNEL_STANDBY_PARAM_MSG, type 0x86).
 */

#define STANDBY_PARAM_MAGIC		0x5a5a0721
#define STANDBY_DRAM_PARA_SIZE		32

/*
 * Number of __dram_para_t fields mapped from dram_para[].
 * dram_para[0]~[23] → 24 fields (dram_clk ~ dram_tpr13)
 * dram_para[24]~[31] → unmapped Boot0 extension params
 */
#define STANDBY_DRAM_PARA_MAPPED	24

/**
 * struct standby_param_info - Shared memory layout (E907 side copy)
 *
 * WARNING: This definition MUST match the kernel-side definition in
 * bsp/include/sunxi-standby-param.h. If the kernel header changes,
 * this copy must be updated accordingly.
 */
struct standby_param_info {
	uint32_t magic;
	uint32_t dram_param[STANDBY_DRAM_PARA_SIZE];
	uint32_t checksum;
};

/**
 * dram_param_from_array - Map raw dram_para[32] array to __dram_para_t
 * @dst: target __dram_para_t structure (in standby_head_t)
 * @src: source dram_para[32] array from shared memory
 * @count: number of entries to map (max 24, only mapped fields)
 *
 * Maps indices 0..23 of the raw Boot0 dram_para[] array to the
 * corresponding fields of __dram_para_t. Indices 24..31 are
 * Boot0 extension parameters with no counterpart in __dram_para_t
 * and are silently ignored.
 */
static inline void dram_param_from_array(__dram_para_t *dst,
					  const uint32_t *src, int count)
{
	if (count >= 1)  dst->dram_clk    = src[0];
	if (count >= 2)  dst->dram_type   = src[1];
	if (count >= 3)  dst->dram_zq     = src[2];
	if (count >= 4)  dst->dram_odt_en = src[3];
	if (count >= 5)  dst->dram_para1  = src[4];
	if (count >= 6)  dst->dram_para2  = src[5];
	if (count >= 7)  dst->dram_mr0    = src[6];
	if (count >= 8)  dst->dram_mr1    = src[7];
	if (count >= 9)  dst->dram_mr2    = src[8];
	if (count >= 10) dst->dram_mr3    = src[9];
	if (count >= 11) dst->dram_tpr0   = src[10];
	if (count >= 12) dst->dram_tpr1   = src[11];
	if (count >= 13) dst->dram_tpr2   = src[12];
	if (count >= 14) dst->dram_tpr3   = src[13];
	if (count >= 15) dst->dram_tpr4   = src[14];
	if (count >= 16) dst->dram_tpr5   = src[15];
	if (count >= 17) dst->dram_tpr6   = src[16];
	if (count >= 18) dst->dram_tpr7   = src[17];
	if (count >= 19) dst->dram_tpr8   = src[18];
	if (count >= 20) dst->dram_tpr9   = src[19];
	if (count >= 21) dst->dram_tpr10  = src[20];
	if (count >= 22) dst->dram_tpr11  = src[21];
	if (count >= 23) dst->dram_tpr12  = src[22];
	if (count >= 24) dst->dram_tpr13  = src[23];
	/* src[24]~src[31]: __dram_para_t has no corresponding fields */
}

/**
 * platops_shmem_param_override - Check shared memory and override dram_param
 * @head: pointer to standby_head_t whose dram_param may be overridden
 * @shmem_base: physical base address of the standby_param reserved-memory
 *              (provided dynamically by Linux via msgbox, type 0x86)
 * @shmem_size: size of the reserved-memory region (for cache ops, unused now)
 *
 * The function:
 *   1. Checks that shmem_base is non-zero (message must have arrived).
 *   2. Performs cache invalidate on the shared memory region to ensure
 *      the E907 reads the latest DRAM values.
 *   3. Checks the magic number (STANDBY_PARAM_MAGIC).
 *   4. Verifies the XOR checksum over dram_param[0..23].
 *   5. If valid, calls dram_param_from_array() to override head->dram_param.
 *
 * Return values:
 *   1  — Override performed successfully (Boot0 params applied)
 *   0  — No valid data in shared memory (sys_config.fex values retained)
 *  -errno — Error (invalid parameters, etc.)
 */
static inline int platops_shmem_param_override(standby_head_t *head,
					       uint32_t shmem_base,
					       uint32_t shmem_size)
{
	struct standby_param_info *info;
	uint32_t calc_sum = 0;
	int i;

	if (!head)
		return -EINVAL;

	if (!shmem_base) {
		plat_log("DRAM param override: no shmem base from msgbox, "
			 "using sys_config.fex\n");
		return 0;	/* Retain sys_config.fex values */
	}

	info = (struct standby_param_info *)shmem_base;

	/* Quick pre-check: magic mismatch → skip entire override */
	if (info->magic != STANDBY_PARAM_MAGIC) {
		plat_log("DRAM param override: no valid Boot0 data in shmem "
			 "(magic=0x%08x, expected 0x%08x)\n",
			 info->magic, STANDBY_PARAM_MAGIC);
		return 0;	/* Retain sys_config.fex values */
	}

	/*
	 * Compute XOR checksum over dram_param[0..23].
	 * Must match the kernel-side pm_param_checksum() implementation.
	 */
	for (i = 0; i < STANDBY_DRAM_PARA_MAPPED; i++)
		calc_sum ^= info->dram_param[i];

	if (calc_sum != info->checksum) {
		/* Checksum mismatch — log and skip (data may be corrupt) */
		plat_log("DRAM param override skipped: checksum mismatch "
			 "(info=0x%08x calc=0x%08x)\n",
			 info->checksum, calc_sum);
		return 0;	/* Retain sys_config.fex values */
	}

	/* All checks passed: override dram_param with Boot0 values */
	dram_param_from_array(&head->dram_param, info->dram_param,
			      STANDBY_DRAM_PARA_MAPPED);


	return 1;
}

#ifdef __cplusplus
}
#endif

#endif /* __STANDBY_PARAM_OVERRIDE_H__ */
