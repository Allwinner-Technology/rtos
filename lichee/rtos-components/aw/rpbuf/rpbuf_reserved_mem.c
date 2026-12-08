/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#include <stdint.h>
#include <pmp.h>

#if 0
#define debug(fmt, args...) printf(fmt, ##args)
#else
#define debug(fmt, args...)
#endif

int set_pmp_for_rpbuf_reserved_mem(void)
{
	int ret;
	uint32_t reserved_mem_start, reserved_mem_end;

	reserved_mem_start = CONFIG_COMPONENTS_RPBUF_RESERVED_MEM_ADDR;
	reserved_mem_end = reserved_mem_start + CONFIG_COMPONENTS_RPBUF_RESERVED_MEM_SIZE;
	debug("add PMP config for rpbuf reserved mem, start: 0x%08x, end: 0x%08x, size: 0x%08x\n",
			reserved_mem_start, reserved_mem_end - 1, reserved_mem_end - reserved_mem_start);
	ret = pmp_add_region(reserved_mem_start, reserved_mem_end, PMP_R | PMP_W);
	if (ret) {
		debug("add PMP config for rpbuf reserved mem failed, ret: %d\n", ret);
		return ret;
	}

	return 0;
}
