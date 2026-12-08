/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _RISCV_PMP_H
#define _RISCV_PMP_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#define PMP_R					0x01
#define PMP_W					0x02
#define PMP_X					0x04

int pmp_add_region(unsigned long start, unsigned long end,
				unsigned long prot);
void pmp_enable(void);

int pmp_check_addr_permission(unsigned long addr, int pmp_permission);

void dump_pmp_config_record(void);
#endif
