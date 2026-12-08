/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2020-2026 Allwinner Technology Co., Ltd.
 */
 
/*
 * SUNXI SPI Controller Calibrate Driver
 *
 */

#include "spi-sunxi-calibrate.h"
#include "../spi-sunxi-debug.h"

static const u32 sunxi_spi_sample_mode[] = {
	0x100, /* HAL_SPI_SAMP_DELAY_CYCLE_0_0 */
	0x000, /* HAL_SPI_SAMP_DELAY_CYCLE_0_5 */
	0x010, /* HAL_SPI_SAMP_DELAY_CYCLE_1_0 */
	0x110, /* HAL_SPI_SAMP_DELAY_CYCLE_1_5 */
	0x101, /* HAL_SPI_SAMP_DELAY_CYCLE_2_0 */
	0x001, /* HAL_SPI_SAMP_DELAY_CYCLE_2_5 */
	0x011  /* HAL_SPI_SAMP_DELAY_CYCLE_3_0 */
};

static void sunxi_spi_bus_sample_mode(struct sunxi_spi *sspi, hal_spi_master_bus_sample_mode_t mode)
{
	u32 reg_val = readl(sspi->base_addr + SUNXI_SPI_GC_REG);
	u32 reg_old = reg_val;

	switch (mode) {
	case SUNXI_SPI_SAMP_TYPE_OLD:
		reg_val &= ~SUNXI_SPI_GC_MODE_SEL;
		break;
	case SUNXI_SPI_SAMP_TYPE_NEW:
		reg_val |= SUNXI_SPI_GC_MODE_SEL;
		break;
	}
	if (reg_val != reg_old)
		writel(reg_val, sspi->base_addr + SUNXI_SPI_GC_REG);
}

static void sunxi_spi_set_sample_delay_sw(struct sunxi_spi *sspi, u32 status)
{
	u32 reg_val = readl(sspi->base_addr + SUNXI_SPI_SAMP_DL_REG);
	u32 reg_old = reg_val;

	if (status)
		reg_val |= SUNXI_SPI_SAMP_DL_SW_EN;
	else
		reg_val &= ~SUNXI_SPI_SAMP_DL_SW_EN;

	if (reg_val != reg_old)
		writel(reg_val, sspi->base_addr + SUNXI_SPI_SAMP_DL_REG);
}

static void sunxi_spi_set_sample_mode(struct sunxi_spi *sspi, hal_spi_master_spi_sample_mode_t mode)
{
	u32 reg_old, reg_new;
	u32 sdm, sdc, sdc1;

	reg_new = reg_old = readl(sspi->base_addr + SUNXI_SPI_TC_REG);

	sdm = (sunxi_spi_sample_mode[mode] >> 8) & 0xf;
	sdc = (sunxi_spi_sample_mode[mode] >> 4) & 0xf;
	sdc1 = (sunxi_spi_sample_mode[mode] >> 0) & 0xf;

	if (sdm)
		reg_new |= SUNXI_SPI_TC_SDM;
	else
		reg_new &= ~SUNXI_SPI_TC_SDM;

	if (sdc)
		reg_new |= SUNXI_SPI_TC_SDC;
	else
		reg_new &= ~SUNXI_SPI_TC_SDC;

	if (sdc1)
		reg_new |= SUNXI_SPI_TC_SDC1;
	else
		reg_new &= ~SUNXI_SPI_TC_SDC1;

	if (reg_new != reg_old)
		writel(reg_new, sspi->base_addr + SUNXI_SPI_TC_REG);
}

static void sunxi_spi_set_sample_delay(struct sunxi_spi *sspi, u32 sample_delay)
{
	u32 reg_val = readl(sspi->base_addr + SUNXI_SPI_SAMP_DL_REG);
	u32 reg_old = reg_val;
	reg_val &= ~SUNXI_SPI_SAMP_DL_SW;
	reg_val |= (sample_delay & SUNXI_SPI_SAMP_DL_SW);
	if (reg_val != reg_old)
		writel(reg_val, sspi->base_addr + SUNXI_SPI_SAMP_DL_REG);
}

void sunxi_spi_delay_chain_init(struct sunxi_spi *sspi)
{
	if ((sspi->bus_mode & (HAL_SPI_BUS_MASTER | HAL_SPI_BUS_FLASH)) &&
		(sspi->para->hw_data->quirk_flag & NEW_SAMPLE_MODE)) {
		sunxi_spi_bus_sample_mode(sspi, SUNXI_SPI_SAMP_TYPE_NEW);
		if (sspi->bus_sample_mode == HAL_SPI_SAMP_MODE_MANUAL) {
			sunxi_spi_set_sample_mode(sspi, sspi->spi_sample_mode);
			if (sspi->spi_sample_delay > 0) {
				sunxi_spi_set_sample_delay_sw(sspi, true);
				sunxi_spi_set_sample_delay(sspi, sspi->spi_sample_delay);
			}
		}
	} else {
		sunxi_spi_bus_sample_mode(sspi, SUNXI_SPI_SAMP_TYPE_OLD);
		if (sspi->bus_sample_mode == HAL_SPI_SAMP_MODE_MANUAL)
			sunxi_spi_set_sample_mode(sspi, sspi->spi_sample_mode);
	}
}

void sunxi_spi_set_delay_chain(struct sunxi_spi *sspi, u32 clk)
{
	u32 spi_sample_mode;

	switch (sspi->bus_sample_mode) {
	case HAL_SPI_SAMP_MODE_AUTO:
		if ((sspi->bus_mode & (HAL_SPI_BUS_MASTER | HAL_SPI_BUS_FLASH)) &&
			(sspi->para->hw_data->quirk_flag & NEW_SAMPLE_MODE)) {
			if (clk >= SUNXI_SPI_SAMP_HIGH_FREQ)
				spi_sample_mode = HAL_SPI_SAMP_DELAY_CYCLE_0_5;
			else
				spi_sample_mode = HAL_SPI_SAMP_DELAY_CYCLE_0_0;
		} else {
			if (clk >= SUNXI_SPI_SAMP_HIGH_FREQ)
				spi_sample_mode = HAL_SPI_SAMP_DELAY_CYCLE_1_0;
			else if (clk <= SUNXI_SPI_SAMP_LOW_FREQ)
				spi_sample_mode = HAL_SPI_SAMP_DELAY_CYCLE_0_0;
			else
				spi_sample_mode = HAL_SPI_SAMP_DELAY_CYCLE_0_5;
		}
		if (sspi->spi_sample_mode != spi_sample_mode) {
			sunxi_spi_set_sample_mode(sspi, spi_sample_mode);
			sspi->spi_sample_mode = spi_sample_mode;
		}
		break;
	case HAL_SPI_SAMP_MODE_MANUAL:
		break;
	default:
		SPI_ERR(sspi, "unsupport sample mode %d\n", sspi->bus_sample_mode);
	}
}

void sunxi_spi_resource_get_calibrate(struct sunxi_spi *sspi, hal_spi_master_config_t *cfg)
{
	sspi->bus_sample_mode = cfg->bus_sample_mode;
	sspi->spi_sample_mode = cfg->spi_sample_mode;
	sspi->spi_sample_delay = cfg->spi_sample_delay;

	if (sspi->bus_sample_mode == HAL_SPI_SAMP_MODE_AUTO) {
		/* no need to init sspi->spi_sample_mode value, it will be update when spi_setup() */
		sspi->spi_sample_delay = 0;
	} else if (sspi->bus_sample_mode == HAL_SPI_SAMP_MODE_MANUAL) {
		if ((sspi->bus_mode & (HAL_SPI_BUS_MASTER | HAL_SPI_BUS_FLASH)) &&
			(sspi->para->hw_data->quirk_flag & NEW_SAMPLE_MODE)) {
			if (sspi->spi_sample_mode > HAL_SPI_SAMP_DELAY_CYCLE_3_0) {
				SPI_WARN(sspi, "sample mode %d over new delay cycle\n", sspi->spi_sample_mode);
				sspi->spi_sample_mode = HAL_SPI_SAMP_DELAY_CYCLE_0_0;
			}
			if (sspi->spi_sample_delay > HAL_SPI_SAMPLE_DELAY_CHAIN_MAX) {
				SPI_WARN(sspi, "sample delay %d over new delay chain\n", sspi->spi_sample_delay);
				sspi->spi_sample_delay = HAL_SPI_SAMPLE_DELAY_CHAIN_MIN;
			}
		} else {
			if (sspi->spi_sample_mode > HAL_SPI_SAMP_DELAY_CYCLE_1_0) {
				SPI_WARN(sspi, "sample mode %d over old delay cycle\n", sspi->spi_sample_mode);
				sspi->spi_sample_mode = HAL_SPI_SAMP_DELAY_CYCLE_0_0;
			}
			sspi->spi_sample_delay = 0;
		}
	}

	if (sspi->bus_sample_mode == HAL_SPI_SAMP_MODE_MANUAL)
		SPI_INFO(sspi, "spi manual set sample mode_%d, delay_%d\n", sspi->spi_sample_mode, sspi->spi_sample_delay);
}