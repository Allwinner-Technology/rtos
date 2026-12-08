/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#include <stdint.h>
#include <stddef.h>

#define MEM_UNALIGNED(addr)	((uint32_t)(unsigned long)(addr) & 0x3)

__attribute__ ((__optimize__ ("-O2")))
__attribute__ ((__optimize__ ("-fno-tree-loop-distribute-patterns")))
void *memset(void *s, int c, size_t n)
{
	uint8_t *ptr = (uint8_t *)s;

	while (MEM_UNALIGNED(ptr)) {
		if (n--) {
			*ptr++ = (uint8_t)c;
		} else {
			return s;
		}
	}

	if (n >= 4) {
		uint32_t *ptr_aligned = (uint32_t *)ptr;
		uint32_t val = c & 0xff;

		val |= (val << 8);
		val |= (val << 16);

		while (n >= 4 * 4) {
			*ptr_aligned++ = val;
			*ptr_aligned++ = val;
			*ptr_aligned++ = val;
			*ptr_aligned++ = val;
			n -= 4 * 4;
		}

		while (n >= 4) {
			*ptr_aligned++ = val;
			n -= 4;
		}

		ptr = (uint8_t *)ptr_aligned;
	}

	while (n--) {
		*ptr++ = (uint8_t)c;
	}

	return s;
}
