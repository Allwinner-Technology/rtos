/*
 * Copyright (C) 2026 Allwinnertech Co., Ltd.
 * Author: chenji@allwinnertech.com
 *
 * standby_uart_parse.h - sys_config.fex-driven debug console UART config
 *                        for the E907 RTOS standby firmware
 *
 * This header is included by both platops.c (CPUX) and platops_ctrl.c (CPUS)
 * to provide the platops_parse_uart_cfg() helper, which reads the board's
 * debug console UART settings from sys_config.fex and stores them into
 * standby_head_t->uart_cfg so that standby.bin can use them.
 *
 * WHY the parse happens HERE and not in standby.bin:
 *   hal_cfg / script_parser are only linked into the RTOS main image
 *   (the standby firmware Makefile does not collect hal_cfg.c/script.c and
 *   the fex blob symbol blob_fexconfig_start lives in the main image too).
 *   The main image parses fex once at boot (pm_plat_platops_init, called from
 *   pm_init) and fills head->uart_cfg; the head is then copied to SRAM
 *   (memcpy to sram_head_start) on every suspend. standby.bin
 *   (drivers/standby_uart.c) only reads the result.
 *
 * The console port itself is CONFIG_CLI_UART_PORT (project defconfig), the
 * same value hal_uart.c uses to select the RTOS console. Because each board
 * defconfig pins a different port (perf2b=2, bga_ipc=3, mvipc=1, ...), the
 * debug print follows the board's console automatically with no code change.
 *
 * fex section layout ([uart2] on v821_e907_perf2b):
 *   [uart2]
 *   uart_tx = port:PC04<4><1><default><default>   -> gpio[0]
 *   uart_rx = port:PC05<4><1><default><default>   -> gpio[1]
 * uart_tx/uart_rx are GPIO_WORD typed, so hal_cfg_get_keyvalue() cannot read
 * them (it needs sizeof(user_gpio_set_t) bytes); the GPIO_WORD path is
 * hal_cfg_get_gpiosec_keycount()/hal_cfg_get_gpiosec_data(), which return
 * user_gpio_set_t[] in subkey definition order.
 */

#ifndef __STANDBY_UART_PARSE_H__
#define __STANDBY_UART_PARSE_H__

#include <head.h>
#include <script.h>
#include <hal_cfg.h>
#include <pm_plat.h>	/* plat_log() */

#ifdef __cplusplus
extern "C" {
#endif

/* Console UART index -> register / CCU mapping (sun300iw1p1):
 *   base      = 0x42500000 + port * 0x400
 *   gate bit  = 15 + port  (CCU_APP BUS_CLK_GATING0_REG, 0x0080)
 *   reset bit = 15 + port  (CCU_APP BUS_RESET0_REG, 0x0090)
 *   GPIO bank = port - 1   (user_gpio_set_t.port is 1-based, A=1)
 */
#define STANDBY_UART_MAX_PORT   (8)
#define STANDBY_UART_BASE_ADDR  (0x42500000U)
#define STANDBY_UART_BASE_STEP  (0x400U)

/**
 * platops_parse_uart_cfg - parse debug console UART from sys_config.fex
 * @head: pointer to standby_head_t whose uart_cfg is filled
 *
 * Reads CONFIG_CLI_UART_PORT (ignored when undefined or < 0, e.g. aiglass
 * where the console UART is disabled), looks up the [uart%d] section and
 * extracts uart_tx/uart_rx GPIO_WORD subkeys. On success sets
 * head->uart_cfg.valid = 1; on any failure it stays 0 so standby.bin falls
 * back to the compile-time defaults (UART2 / PC04 / PC05 / 115200).
 *
 * Called once at boot from pm_plat_platops_init() (via pm_init). The head is
 * copied to SRAM on every suspend, so the parsed config persists in the DRAM
 * head and is only re-parsed on the next boot/reboot.
 */
static inline void platops_parse_uart_cfg(standby_head_t *head)
{
	if (!head)
		return;

	/* Start "not configured": standby.bin keeps its defaults on failure. */
	head->uart_cfg.valid = 0;

#if defined(CONFIG_CLI_UART_PORT) && (CONFIG_CLI_UART_PORT >= 0) && \
    defined(CONFIG_DRIVER_SYSCONFIG)
	user_gpio_set_t gpio[2];
	int count;
	char sec[16];
	int port;

	port = CONFIG_CLI_UART_PORT;
	if (port >= STANDBY_UART_MAX_PORT)
		return;

	snprintf(sec, sizeof(sec), "uart%d", port);

	/* [uartX] carries at least uart_tx and uart_rx as GPIO_WORD subkeys. */
	count = hal_cfg_get_gpiosec_keycount(sec);
	if (count < 2)
		return;
	if (count > 2)
		count = 2;

	if (hal_cfg_get_gpiosec_data(sec, gpio, count) != SCRIPT_PARSER_OK)
		return;

	/* subkey definition order in the fex section: uart_tx, uart_rx. */
	head->uart_cfg.valid   = 1;
	head->uart_cfg.port    = port;
	head->uart_cfg.tx_bank = gpio[0].port - 1;	/* port is 1-based (A=0) */
	head->uart_cfg.tx_num  = gpio[0].port_num;
	head->uart_cfg.rx_bank = gpio[1].port - 1;
	head->uart_cfg.rx_num  = gpio[1].port_num;
	head->uart_cfg.mux     = gpio[0].mul_sel;
	head->uart_cfg.pull    = gpio[0].pull;

	/* fex carries no baud field; match the console exactly like
	 * rtos-hal/hal/source/uart/hal_uart.c does. */
#ifdef CONFIG_CLI_UART_BAUD_1500000
	head->uart_cfg.baud = 1500000U;
#else
	head->uart_cfg.baud = 115200U;
#endif

	plat_log("standby uart: port=%d tx=P%c%d rx=P%c%d, mux=%d pull=%d "
		 "baud=%u\n", port,
		 head->uart_cfg.tx_bank + 'A', head->uart_cfg.tx_num,
		 head->uart_cfg.rx_bank + 'A', head->uart_cfg.rx_num,
		 head->uart_cfg.mux, head->uart_cfg.pull, head->uart_cfg.baud);
#endif
}

#ifdef __cplusplus
}
#endif

#endif /* __STANDBY_UART_PARSE_H__ */
