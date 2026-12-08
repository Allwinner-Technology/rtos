/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#include <stdio.h>
#include <string.h>
/* #include <init.h> */

#include <hal_gpio.h>
#include "../gpio.h"

static const unsigned int sun8iw18p1_irq_bank_base[] =
{
    SUNXI_PIO_BANK_BASE(PB_BASE, 0),
    SUNXI_PIO_BANK_BASE(PE_BASE, 1),
    SUNXI_PIO_BANK_BASE(PG_BASE, 2),
    SUNXI_PIO_BANK_BASE(PH_BASE, 3),
};

static const unsigned int sun8iw18p1_bank_base[] =
{
    SUNXI_PIO_BANK_BASE(PB_BASE, 0),
    SUNXI_PIO_BANK_BASE(PC_BASE, 1),
    SUNXI_PIO_BANK_BASE(PE_BASE, 2),
    SUNXI_PIO_BANK_BASE(PG_BASE, 3),
    SUNXI_PIO_BANK_BASE(PH_BASE, 4),
};

static const int sun8iw18p1_bank_irq_num[] =
{
    SUNXI_IRQ_GPIOB,
    SUNXI_IRQ_GPIOE,
    SUNXI_IRQ_GPIOG,
    SUNXI_IRQ_GPIOH,
};

static struct gpio_desc sun8iw18p1_gpio_desc =
{
    .membase = SUNXI_GPIO_PBASE,
    .virq_offset = 0,
    .irq_arry_size = ARRAY_SIZE(sun8iw18p1_bank_irq_num),
    .irq = (const uint32_t *)sun8iw18p1_bank_irq_num,
    .pin_base = PA_BASE,
    .banks = ARRAY_SIZE(sun8iw18p1_bank_base),
    .bank_base = (const uint32_t *)sun8iw18p1_bank_base,
    .irq_banks = ARRAY_SIZE(sun8iw18p1_irq_bank_base),
    .irq_bank_base = (const uint32_t *)sun8iw18p1_irq_bank_base,
};

static const struct gpio_desc *platform_gpio_desc[] =
{
    &sun8iw18p1_gpio_desc,
    NULL,
};

/*
 * Called by hal_gpio_init().
 */
const struct gpio_desc **gpio_get_platform_desc(void)
{
	return platform_gpio_desc;
}
