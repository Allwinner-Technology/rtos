/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#include <stdio.h>
#include <string.h>
#include <init.h>

#include <hal_gpio.h>
#include "../gpio.h"

static const unsigned int sun8iw19p1_irq_bank_base[] =
{
    SUNXI_PIO_BANK_BASE(PC_BASE, 0),
    SUNXI_PIO_BANK_BASE(PD_BASE, 1),
    SUNXI_PIO_BANK_BASE(PE_BASE, 2),
    SUNXI_PIO_BANK_BASE(PF_BASE, 3),
    SUNXI_PIO_BANK_BASE(PG_BASE, 4),
    SUNXI_PIO_BANK_BASE(PH_BASE, 5),
    SUNXI_PIO_BANK_BASE(PI_BASE, 6),
};

static const unsigned int sun8iw19p1_bank_base[] =
{
    SUNXI_PIO_BANK_BASE(PC_BASE, 0),
    SUNXI_PIO_BANK_BASE(PD_BASE, 1),
    SUNXI_PIO_BANK_BASE(PE_BASE, 2),
    SUNXI_PIO_BANK_BASE(PF_BASE, 3),
    SUNXI_PIO_BANK_BASE(PG_BASE, 4),
    SUNXI_PIO_BANK_BASE(PH_BASE, 5),
    SUNXI_PIO_BANK_BASE(PI_BASE, 6),
};

static const int sun8iw19p1_bank_irq_num[] =
{
    SUNXI_IRQ_GPIOC,
    SUNXI_IRQ_GPIOD,
    SUNXI_IRQ_GPIOE,
    SUNXI_IRQ_GPIOF,
    SUNXI_IRQ_GPIOG,
    SUNXI_IRQ_GPIOH,
    SUNXI_IRQ_GPIOI,
};

static struct gpio_desc sun8iw19p1_gpio_desc =
{
    .membase = SUNXI_GPIO_PBASE,
    .virq_offset = 0,
    .irq_arry_size = ARRAY_SIZE(sun8iw19p1_bank_irq_num),
    .irq = (const uint32_t *)sun8iw19p1_bank_irq_num,
    .pin_base = PA_BASE,
    .banks = ARRAY_SIZE(sun8iw19p1_bank_base),
    .bank_base = (const uint32_t *)sun8iw19p1_bank_base,
    .irq_banks = ARRAY_SIZE(sun8iw19p1_irq_bank_base),
    .irq_bank_base = (const uint32_t *)sun8iw19p1_irq_bank_base,
};

static const unsigned sun8iw19p1_r_irq_bank_base[] =
{
    SUNXI_R_PIO_BANK_BASE(PL_BASE, 0),
};

static const unsigned sun8iw19p1_r_bank_base[] =
{
    SUNXI_PIO_BANK_BASE(PL_BASE, 0),
};

static const int sun8iw19p1_r_bank_irq_num[] =
{
    SUNXI_IRQ_R_GPIOL,
};

static struct gpio_desc sun8iw19p1_r_gpio_desc =
{
    .membase = SUXNI_GPIO_R_PBASE,
    .virq_offset = BANK_BOUNDARY,
    .irq_arry_size = ARRAY_SIZE(sun8iw19p1_r_bank_irq_num),
    .irq = (const uint32_t *)sun8iw19p1_r_bank_irq_num,
    .pin_base = PL_BASE,
    .banks = ARRAY_SIZE(sun8iw19p1_r_bank_base),
    .bank_base = (const uint32_t *)sun8iw19p1_r_bank_base,
    .irq_banks = ARRAY_SIZE(sun8iw19p1_r_irq_bank_base),
    .irq_bank_base = (const uint32_t *)sun8iw19p1_r_irq_bank_base,
};

static const struct gpio_desc *platform_gpio_desc[] =
{
    &sun8iw19p1_gpio_desc,
    &sun8iw19p1_r_gpio_desc,
    NULL,
};

/*
 * Called by hal_gpio_init().
 */
const struct gpio_desc **gpio_get_platform_desc(void)
{
	return platform_gpio_desc;
}
