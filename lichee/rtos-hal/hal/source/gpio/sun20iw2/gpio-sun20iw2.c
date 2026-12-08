/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#include <stdio.h>
#include <string.h>
/* #include <init.h> */

#include <hal_gpio.h>
#include "../gpio.h"

#define SUNXI_BNAK_REG_SIZE 0x218

static const unsigned int sun20iw2p1_irq_bank_base[] =
{
    SUNXI_PIO_BANK_BASE(PA_BASE, 0),
    SUNXI_PIO_BANK_BASE(PB_BASE, 1),
    SUNXI_PIO_BANK_BASE(PC_BASE, 2),
};

static const unsigned int sun20iw2p1_bank_base[] =
{
    SUNXI_PIO_BANK_BASE(PA_BASE, 0),
    SUNXI_PIO_BANK_BASE(PB_BASE, 1),
    SUNXI_PIO_BANK_BASE(PC_BASE, 2),
};

static const int sun20iw2p1_bank_irq_num[] =
{
    SUNXI_IRQ_GPIOA,
    SUNXI_IRQ_GPIOB,
    SUNXI_IRQ_GPIOC,
};

static struct gpio_desc sun20iw2p1_gpio_desc =
{
    .membase = SUNXI_GPIO_PBASE,
    .resource_size = SUNXI_BNAK_REG_SIZE,
    .virq_offset = 0,
    .irq_arry_size = ARRAY_SIZE(sun20iw2p1_bank_irq_num),
    .irq = (const uint32_t *)sun20iw2p1_bank_irq_num,
    .pin_base = PA_BASE,
    .banks = ARRAY_SIZE(sun20iw2p1_bank_base),
    .bank_base = (const uint32_t *)sun20iw2p1_bank_base,
    .irq_banks = ARRAY_SIZE(sun20iw2p1_irq_bank_base),
    .irq_bank_base = (const uint32_t *)sun20iw2p1_irq_bank_base,
};

static const struct gpio_desc *platform_gpio_desc[] =
{
    &sun20iw2p1_gpio_desc,
    NULL,
};

/*
 * Called by hal_gpio_init().
 */
const struct gpio_desc **gpio_get_platform_desc(void)
{
	return platform_gpio_desc;
}
