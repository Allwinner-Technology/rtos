/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _XBTC_UART_H_
#define _XBTC_UART_H_

#ifdef __cplusplus
extern "C" {
#endif
#include <hal_uart.h>

#define UART_DEFAULT            0xff

#define XBTC_UART_SUCCESS         (0)
#define XBTC_UART_FAIL            (-1)

typedef struct {
	_uart_config_t config;
	bool flow_control;
}xbtc_uart_config;

int xbtc_uart_init(int32_t id, xbtc_uart_config *config);
void xbtc_uart_deinit(void);
int xbtc_uart_test(const uint8_t *data, uint16_t len);

#ifdef __cplusplus
}
#endif

#endif /* _XBTC_UART_H_ */
