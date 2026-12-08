/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <hal_log.h>
#include <hal_cmd.h>
#include <hal_timer.h>
#include <hal_lpuart.h>

#define LPUART LPUART_1
#define LPUART_TRANSFER_DATA_LEN 10
#define LPUART_WAIT_FOREVER      0xffffffffU
#define LPUART_RDR (0x0014)
static lpuart_priv_t g_lpuart_info;
static void cmd_usage(void)
{
	printf("Usage:\n"
		"\t hal_lpuart <port> <baudrate>\n");
}

static int lpuart_transfer_data_test(lpuart_port_t port)
{
//	const unsigned long lpuart_base = sunxi_lpuart_port[port];
//	hal_writeb(0, lpuart_base + LPUART_RDR);
	return 0;
}

static int lpuart_compare_data_test(lpuart_port_t port)
{
	/* compare register */
	printf("compare data test begin\n");
	return 0;
}

int cmd_test_lpuart(int argc, char **argv)
{
	if (argc != 3) {
		cmd_usage();
		return -1;
	}

	lpuart_port_t port;
	uint32_t baudrate;

	port = strtol(argv[1], NULL, 0);
	baudrate = strtol(argv[2], NULL, 0);
	baudrate = 9600;

	if (hal_lpuart_init(port) != SUNXI_HAL_OK) {
		printf("Fail to init lpuart\n");
		return -1;
	}

	lpuart_transfer_data_test(port);
	lpuart_compare_data_test(port);

	return 0;
}

FINSH_FUNCTION_EXPORT_CMD(cmd_test_lpuart, hal_lpuart, lpuart hal APIs tests)
