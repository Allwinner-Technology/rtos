/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#include <stdio.h>
#include <string.h>

#include <hal_gpio.h>
#include "../gpio.h"

static const unsigned int sun50iw11p1_r_irq_bank_base[] =
{
    SUNXI_R_PIO_BANK_BASE(PL_BASE, 0),
    SUNXI_R_PIO_BANK_BASE(PM_BASE, 1),
    SUNXI_R_PIO_BANK_BASE(PN_BASE, 2),
};

static const unsigned int sun50iw11p1_r_bank_base[] =
{
    SUNXI_R_PIO_BANK_BASE(PL_BASE, 0),
    SUNXI_R_PIO_BANK_BASE(PM_BASE, 1),
    SUNXI_R_PIO_BANK_BASE(PN_BASE, 2),
};

static const int sun50iw11p1_r_bank_irq_num[] =
{
    SUNXI_IRQ_R_GPIOL,
    SUNXI_IRQ_R_GPIOM,
    SUNXI_IRQ_R_GPION,
};

static struct gpio_desc sun50iw11p1_r_gpio_desc =
{
    .membase = SUNXI_GPIO_R_PBASE,
    .virq_offset = BANK_BOUNDARY,
    .irq_arry_size = ARRAY_SIZE(sun50iw11p1_r_bank_irq_num),
    .irq = (const uint32_t *)sun50iw11p1_r_bank_irq_num,
    .pin_base = PL_BASE,
    .banks = ARRAY_SIZE(sun50iw11p1_r_bank_base),
    .bank_base = (const uint32_t *)sun50iw11p1_r_bank_base,
    .irq_banks = ARRAY_SIZE(sun50iw11p1_r_irq_bank_base),
    .irq_bank_base = (const uint32_t *)sun50iw11p1_r_irq_bank_base,
};

static const struct gpio_desc *platform_gpio_desc[] =
{
    /* FIXME: fake gpio desc for CPUX */
    &sun50iw11p1_r_gpio_desc,
    &sun50iw11p1_r_gpio_desc,
    NULL,
};

/*
 * Called by hal_gpio_init().
 */
const struct gpio_desc **gpio_get_platform_desc(void)
{
	return platform_gpio_desc;
}
