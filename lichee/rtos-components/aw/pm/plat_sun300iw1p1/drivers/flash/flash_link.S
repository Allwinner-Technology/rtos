/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

OUTPUT_ARCH("riscv")
OUTPUT_FORMAT("elf32-littleriscv","elf32-littleriscv","elf32-littleriscv")
ENTRY(g_flash_head)

MEMORY
{
	SRAM : ORIGIN = CONFIG_ARCH_START_ADDRESS, LENGTH = CONFIG_ARCH_MEM_LENGTH
}

REGION_ALIAS("REGION_PARAM", SRAM);
REGION_ALIAS("REGION_TEXT",  SRAM);
REGION_ALIAS("REGION_DATA",  SRAM);
REGION_ALIAS("REGION_BSS",   SRAM);

SECTIONS
{
	.param : {
		*(.flash_head)
	} > REGION_PARAM

	.text : ALIGN(4) {
		*(.text)
		*(.text*)
		*(.rodata.*)
	} > REGION_TEXT
	.data : ALIGN(4) {
		*(.data)
		*(.data*)
		/* place bss to data, because bss can be init during loading flash.bin */
		*(.bss)
		*(.bss*)
	} > REGION_DATA
}
