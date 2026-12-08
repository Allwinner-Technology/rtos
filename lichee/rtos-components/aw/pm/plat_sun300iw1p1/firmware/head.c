/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */

#include <head.h>

extern uint32_t _sram_standby_head_start;
extern uint32_t _sram_standby_head_end;
extern uint32_t _sram_standby_code_start;
extern uint32_t _sram_standby_code_end;
extern uint32_t _sram_standby_bss_start;
extern uint32_t _sram_standby_bss_end;
extern uint32_t _standby_stack_top;
extern uint32_t _standby_stack_bottom;

extern int standby_main(void);

__attribute__((section(".standby_head"))) standby_head_t g_standby_head = {
	.standby_main = standby_main,
	.sram_head_start = &_sram_standby_head_start,
	.sram_head_end = &_sram_standby_head_end,
	.sram_code_start = &_sram_standby_code_start,
	.sram_code_end = &_sram_standby_code_end,
	.sram_bss_start = &_sram_standby_bss_start,
	.sram_bss_end = &_sram_standby_bss_end,
	.sram_stack_top = &_standby_stack_top,
	.sram_stack_btm = &_standby_stack_bottom,
};

standby_head_t *get_standby_head(void)
{
	return &g_standby_head;
}

