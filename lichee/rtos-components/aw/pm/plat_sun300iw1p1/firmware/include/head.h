/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _STANDBY_HEAD_H_
#define _STANDBY_HEAD_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <load_image.h>
#include <dram.h>
#include <heap_backup.h>

/*
 * Debug console UART configuration for the standby firmware.
 *
 * Filled by platops.c / platops_ctrl.c BEFORE the head is copied to SRAM
 * (memcpy to sram_head_start), by parsing the board's sys_config.fex
 * [uartX] section (X = CONFIG_CLI_UART_PORT) through
 * hal_cfg_get_gpiosec_keycount()/hal_cfg_get_gpiosec_data().
 *
 * standby.bin reads these values through drivers/standby_uart.c and derives
 * the 16550 base address, CCU_APP bus gate/reset bits and GPIO pin numbers
 * at runtime. If parsing failed (valid == 0), the standby firmware falls
 * back to its compile-time defaults (UART2 / PC04 / PC05 / 115200).
 */
typedef struct {
	uint32_t valid;    /* 1 = parsed from sys_config.fex, fields below valid */
	uint32_t port;     /* console UART index, e.g. 2 for [uart2] */
	uint32_t tx_bank;  /* TX GPIO bank, 0-based (A=0, B=1, C=2, ...) */
	uint32_t tx_num;   /* TX GPIO number inside the bank (PC04 -> 4) */
	uint32_t rx_bank;  /* RX GPIO bank, 0-based */
	uint32_t rx_num;   /* RX GPIO number inside the bank (PC05 -> 5) */
	uint32_t mux;      /* GPIO alternate function of the UART pins (mul_sel) */
	uint32_t pull;     /* GPIO pull setting from fex (<4><1>: 1 = pull-up) */
	uint32_t baud;     /* console baud rate (CONFIG_CLI_UART_BAUD_...) */
} standby_uart_cfg_t;

typedef struct {
	int(*standby_main)(void);
	void *sram_head_start;
	void *sram_head_end;
	void *sram_code_start;
	void *sram_code_end;
	void *sram_bss_start;
	void *sram_bss_end;
	void *sram_stack_top;
	void *sram_stack_btm;
	void *rtos_data_start;
	void *rtos_data_end;
	void *rtos_bss_start;
	void *rtos_bss_end;
	void *rtos_heap_start;
	void *rtos_heap_end;
	void *rtos_data_saved_start;
	void *rtos_data_saved_end;
	void *rtos_bss_saved_start;
	void *rtos_bss_saved_end;
	void *flash_driver_start;
	void *flash_driver_end;
	void *efuse_start;
	uint32_t efuse_size;
	uint32_t pm_mode;
	uint32_t standby_mode;
#ifdef CONFIG_LOW_POWER_SOLUTION_MAIN_CORE_CPUX
	uint32_t wuptimer_ms;
	uint32_t wdg_suggest_period;
#endif
	uint32_t pwr_cfg;
	uint32_t *time_record;
	uint32_t boot_param_sector_start;
	__dram_para_t dram_param;
	standby_uart_cfg_t uart_cfg;
	struct heap_backup_info heap_info;
	elf_info rtos_info;
#ifdef CONFIG_PM_STANDBY_COMPRESS
	void *compress_buf;
	void *compress_wrkmem;
	uint32_t backup_compressed_size;
	uint32_t backup_uncompressed_size;
	uint32_t compress_us;
	uint32_t decompress_us;
#endif
	uint8_t chip_is_v821b;
	int8_t err;
	uint32_t wlan_keepalive_time;
} standby_head_t;

standby_head_t *get_standby_head(void);

#ifdef __cplusplus
}
#endif
#endif /* _STANDBY_HEAD_H_ */

