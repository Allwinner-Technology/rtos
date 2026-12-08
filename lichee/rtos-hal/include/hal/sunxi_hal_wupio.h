/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef _SUNXI_HAL_WUPIO_H
#define _SUNXI_HAL_WUPIO_H

#include <sunxi_hal_common.h>
#include <wupio/platform_wupio.h>

typedef enum {
	WUPIO_PIN_PL0 = 0,
	WUPIO_PIN_PL1 = 1,
	WUPIO_PIN_PL2 = 2,
	WUPIO_PIN_PL3 = 3,
	WUPIO_PIN_PL4 = 4,
	WUPIO_PIN_PL5 = 5,
	WUPIO_PIN_PL6 = 6,
	WUPIO_PIN_PL7 = 7,
	WUPIO_PIN_MAX,
} wupio_pin_t;

typedef enum {
	WUPIO_MODE_NEGATIVE_EDGE = 0,
	WUPIO_MODE_POSITIVE_EDGE = 1,
	WUPIO_MODE_MAX,
} wupio_mode_t;

typedef enum {
	WUPIO_DEBSEL_0 = 0,
	WUPIO_DEBSEL_1 = 1,
	WUPIO_DEBSEL_MAX,
}wupio_debsel_t;

typedef int (*wupio_callback_t)(wupio_pin_t pin);

typedef struct {
	uint8_t clk_sel_0;
	uint8_t clk_sel_1;
	wupio_callback_t callback;
}wupio_init_t;

typedef struct {
	wupio_mode_t mode;
	wupio_debsel_t deb_sel;
	uint8_t deb_cyc_h;
	uint8_t deb_cyc_l;
}wupio_config_t;


void hal_wupio_init(wupio_init_t *init);
void hal_wupio_deinit(void);
void hal_wupio_config(wupio_pin_t pin, wupio_config_t *config);
void hal_wupio_set_hold(wupio_pin_t pin, uint32_t en);
void hal_wupio_enable(wupio_pin_t pin, uint32_t en);

#endif /* _SUNXI_HAL_WUPIO_H */


