/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#include <stdio.h>
#include <string.h>

#include <hal_gpio.h>
#include "../gpio.h"
#ifdef CONFIG_COMPONENTS_PM
#include <pm_wakesrc.h>
#endif
#ifdef CONFIG_PM_STANDBY_MEMORY
#include <pm_mem.h>
#endif

#ifdef CONFIG_PM_STANDBY_MEMORY
__standby_unsaved_data struct sunxi_gpio_hw_info sunxi_gpio_hw_info[SUNXI_PCTL_HW_TYPE_CNT] = {
#else
struct sunxi_gpio_hw_info sunxi_gpio_hw_info[SUNXI_PCTL_HW_TYPE_CNT] = {
#endif
	{
		.initial_bank_offset	= 0x0,
		.mux_regs_offset		= 0x0,
		.data_regs_offset		= 0x10,
		.dlevel_regs_offset		= 0x14,
		.bank_mem_size			= 0x30,
		.pull_regs_offset		= 0x24,
		.dlevel_pins_per_reg	= 8,
		.dlevel_pins_bits		= 4,
		.dlevel_pins_mask		= 0xF,
		.irq_mux_val			= 0xE,
		.irq_cfg_reg			= 0x200,
		.irq_ctrl_reg			= 0x210,
		.irq_status_reg			= 0x214,
		.irq_debounce_reg		= 0x218,
		.irq_mem_base			= 0x200,
		.irq_mem_size			= 0x20,
		.irq_mem_used			= 0x20,
		.power_mode_val_reg		= 0x348,
		.pio_pow_ctrl_reg		= 0x350,
	},
	{
		.initial_bank_offset	= 0x0,
		.mux_regs_offset		= 0x0,
		.data_regs_offset		= 0x10,
		.data_reg_irregular		= true,
		.data_mem_size			= 0x10,
		.bank_mem_size			= 0x30,
		.pull_regs_offset		= 0x24,
		.irq_mux_val			= 0xE,
		.irq_cfg_reg			= 0x40,
		.irq_ctrl_reg			= 0x50,
		.irq_status_reg			= 0x54,
		.irq_debounce_reg		= 0x58,
		.irq_mem_base			= 0x40,
		.irq_mem_size			= 0x20,
		.irq_mem_used			= 0x20,
		.power_mode_val_reg		= 0x348,
		.pio_pow_ctrl_reg		= 0x350,
	},
};

static const unsigned int sun300iw1p1_irq_bank_base[] =
{
	SUNXI_PIO_BANK_BASE(PA_BASE, 0),
	SUNXI_PIO_BANK_BASE(PC_BASE, 1),
	SUNXI_PIO_BANK_BASE(PD_BASE, 2),
};

static const unsigned int sun300iw1p1_bank_base[] =
{
	SUNXI_PIO_BANK_BASE(PA_BASE, 0),
	SUNXI_PIO_BANK_BASE(PC_BASE, 1),
	SUNXI_PIO_BANK_BASE(PD_BASE, 2),
};

static const int sun300iw1p1_bank_irq_num[] =
{
	SUNXI_IRQ_GPIOA,
	SUNXI_IRQ_GPIOC,
	SUNXI_IRQ_GPIOD,
};

#ifdef CONFIG_COMPONENTS_PM
static pm_wakesrc_t *sun300iw1p1_bank_wakesrc[ARRAY_SIZE(sun300iw1p1_bank_irq_num)];
#endif

static struct gpio_desc sun300iw1p1_gpio_desc =
{
    .membase = SUNXI_GPIO_PBASE,
    .resource_size = SUNXI_GPIO_RES_SIZE,
    .virq_offset = 0,
    .irq_arry_size = ARRAY_SIZE(sun300iw1p1_bank_irq_num),
    .irq = (const uint32_t *)sun300iw1p1_bank_irq_num,
    .pin_base = PA_BASE,
    .banks = ARRAY_SIZE(sun300iw1p1_bank_base),
    .bank_base = (const uint32_t *)sun300iw1p1_bank_base,
    .irq_banks = ARRAY_SIZE(sun300iw1p1_irq_bank_base),
    .irq_bank_base = (const uint32_t *)sun300iw1p1_irq_bank_base,
    .hw_type = SUNXI_PCTL_HW_TYPE_0,
#ifdef CONFIG_COMPONENTS_PM
    .ws = sun300iw1p1_bank_wakesrc,
#endif
};

static const unsigned sun300iw1p1_r_irq_bank_base[] =
{
    SUNXI_R_PIO_BANK_BASE(PL_BASE, 0),
};

static const unsigned sun300iw1p1_r_bank_base[] =
{
    SUNXI_R_PIO_BANK_BASE(PL_BASE, 0),
};

static const int sun300iw1p1_r_bank_irq_num[] =
{
    SUNXI_IRQ_R_GPIOL,
};

#ifdef CONFIG_COMPONENTS_PM
static pm_wakesrc_t *sun300iw1p1_r_bank_wakesrc[ARRAY_SIZE(sun300iw1p1_r_bank_irq_num)];
#endif

static struct gpio_desc sun300iw1p1_r_gpio_desc =
{
    .membase = SUNXI_GPIO_R_PBASE,
    .resource_size = SUNXI_R_GPIO_RES_SIZE,
    .virq_offset = BANK_BOUNDARY,
    .irq_arry_size = ARRAY_SIZE(sun300iw1p1_r_bank_irq_num),
    .irq = (const uint32_t *)sun300iw1p1_r_bank_irq_num,
    .pin_base = PL_BASE,
    .banks = ARRAY_SIZE(sun300iw1p1_r_bank_base),
    .bank_base = (const uint32_t *)sun300iw1p1_r_bank_base,
    .irq_banks = ARRAY_SIZE(sun300iw1p1_r_irq_bank_base),
    .irq_bank_base = (const uint32_t *)sun300iw1p1_r_irq_bank_base,
    .hw_type = SUNXI_PCTL_HW_TYPE_1,
#ifdef CONFIG_COMPONENTS_PM
    .ws = sun300iw1p1_r_bank_wakesrc,
#endif
};

static const struct gpio_desc *platform_gpio_desc[] =
{
    &sun300iw1p1_gpio_desc,
    &sun300iw1p1_r_gpio_desc,
    NULL,
};

/*
 * Called by hal_gpio_init().
 */
const struct gpio_desc **gpio_get_platform_desc(void)
{
	return platform_gpio_desc;
}
