/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <compiler.h>

#if 1
#define MEM_OPT_UNALIGNED_ACCESS	1
#else
#define MEM_OPT_UNALIGNED_ACCESS	0
#endif

#define MEM_ALIGN_MOD(addr)	((uint32_t)(unsigned long)(addr) & 0x3)
#define MEM_UNALIGNED(addr)	MEM_ALIGN_MOD(addr)

static __always_inline
void *memcpy_backward(void *dst0, const void *src0, size_t len)
{
	uint8_t *dst = (uint8_t *)dst0 + len;
	const uint8_t *src = (const uint8_t *)src0 + len;

#if MEM_OPT_UNALIGNED_ACCESS
	if (len < 8) {
		goto byte_copy;
	}

	if (MEM_UNALIGNED(src)) {
		while (MEM_UNALIGNED(dst)) {
			*(--dst) = *(--src);
			--len;
		}
	}
#else /* MEM_OPT_UNALIGNED_ACCESS */
	if (len < 12) {
		goto byte_copy;
	}

	if (MEM_ALIGN_MOD(dst) != MEM_ALIGN_MOD(src)) {
		/* cannot be aligned */
		goto byte_copy;
	} else {
		/* can be aligned */
		while (MEM_UNALIGNED(dst)) {
			*(--dst) = *(--src);
			--len;
		}
	}
#endif /* MEM_OPT_UNALIGNED_ACCESS */

	uint32_t *dst_aligned = (uint32_t *)dst;
	const uint32_t *src_aligned = (const uint32_t *)src;

	while (len >= 4 * 16) {
		*(--dst_aligned) = *(--src_aligned);
		*(--dst_aligned) = *(--src_aligned);
		*(--dst_aligned) = *(--src_aligned);
		*(--dst_aligned) = *(--src_aligned);
		*(--dst_aligned) = *(--src_aligned);
		*(--dst_aligned) = *(--src_aligned);
		*(--dst_aligned) = *(--src_aligned);
		*(--dst_aligned) = *(--src_aligned);
		*(--dst_aligned) = *(--src_aligned);
		*(--dst_aligned) = *(--src_aligned);
		*(--dst_aligned) = *(--src_aligned);
		*(--dst_aligned) = *(--src_aligned);
		*(--dst_aligned) = *(--src_aligned);
		*(--dst_aligned) = *(--src_aligned);
		*(--dst_aligned) = *(--src_aligned);
		*(--dst_aligned) = *(--src_aligned);
		len -= 4 * 16;
	}

	while (len >= 4 * 4) {
		*(--dst_aligned) = *(--src_aligned);
		*(--dst_aligned) = *(--src_aligned);
		*(--dst_aligned) = *(--src_aligned);
		*(--dst_aligned) = *(--src_aligned);
		len -= 4 * 4;
	}

	while (len >= 4) {
		*(--dst_aligned) = *(--src_aligned);
		len -= 4;
	}

	dst = (uint8_t *)dst_aligned;
	src = (const uint8_t *)src_aligned;

byte_copy:
	while (len) {
		*(--dst) = *(--src);
		--len;
	}

	return dst0;
}

__attribute__ ((__optimize__ ("-O2")))
void *memmove(void *dst0, const void *src0, size_t len)
{
	uint8_t *dst = (uint8_t *)dst0;
	const uint8_t *src = (const uint8_t *)src0;

	if (dst > src && dst < src + len) {
		/* copy backwards */
		return memcpy_backward(dst, src, len);
	} else {
		/* copy forwards */
		return memcpy(dst, src, len);
	}
}
