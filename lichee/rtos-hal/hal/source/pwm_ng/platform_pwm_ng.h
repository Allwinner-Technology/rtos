/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __PLATFORM_PWM_NG_H__
#define __PLATFORM_PWM_NG_H__

#include <hal_gpio.h>
#include <hal_clk.h>
#include <hal_reset.h>

struct sunxi_pwm_params_t {
	uint8_t port;
	unsigned long reg_base;
	uint16_t irq_num;
	hal_clk_type_t clk_type;
	hal_clk_id_t bus_clk_id;
	hal_clk_id_t clk_id;
	hal_reset_type_t reset_type;
	u32 bus_reset_id;
	u32 reset_id;
	uint8_t gpio_num;
};

#if defined(CONFIG_ARCH_SUN55IW3)
#include "platform/pwm_sun55iw3.h"
#endif

#if defined(CONFIG_ARCH_SUN55IW6)
#include "platform/pwm_sun55iw6.h"
#endif

#if defined(CONFIG_ARCH_SUN300IW1)
#include "platform/pwm_sun300iw1.h"
#endif

#endif /* __PLATFORM_PWM_H__ */

