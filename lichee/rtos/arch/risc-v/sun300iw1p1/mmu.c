/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#include <stdio.h>

struct vaddr_range {
	unsigned long vstart;
	unsigned long vend;
	unsigned long offset;
};

/*
 * It's a fake mmu, just a e906 perspective translation.
 * 0x3ffc0000~0x3fffffff  --> 0x07280000~0x072bffff
 * 0x40000000~0x4003ffff  --> 0x072c0000~0x072fffff
 * offset = 0x3ffc0000 - 0x07280000 = 0x38d40000
 */
static struct vaddr_range addr_mapping[] = {
	{ 0x3ffc0000, 0x3fffffff, 0x38d40000 },
	{ 0x40000000, 0x4003ffff, 0x38d40000 },
};

unsigned long __va_to_pa(unsigned long vaddr)
{
	unsigned long paddr = vaddr;
	int i;
	int size = sizeof(addr_mapping) / sizeof(struct vaddr_range);

	for (i = 0; i < size; i++) {
		if (vaddr >= addr_mapping[i].vstart
				&& vaddr <= addr_mapping[i].vend) {
			paddr -= addr_mapping[i].offset;
			break;
		}
	}

	return paddr;
}

unsigned long __pa_to_va(unsigned long paddr)
{
	/* TODO: not implement yet */
	return paddr;
}
