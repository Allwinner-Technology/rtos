/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __PLATFORM_SPI_H__
#define __PLATFORM_SPI_H__

#include <hal_gpio.h>
#include <hal_clk.h>
#include <hal_reset.h>

#define SPI_MIN_GPIO_NUM (4)
#define SPI_MAX_GPIO_NUM (6)

struct sunxi_spi_params_t {
	uint8_t port;
	unsigned long reg_base;
	uint32_t irq_num;
	/* clock */
	hal_clk_type_t pclk_pll_type;
	hal_clk_id_t pclk_pll_id;
	hal_clk_type_t pclk_hosc_type;
	hal_clk_id_t pclk_hosc_id;
	hal_clk_type_t bus_type;
	hal_clk_id_t bus_id;
	hal_clk_type_t mclk_type;
	hal_clk_id_t mclk_id;
	hal_reset_type_t reset_type;
	u32 reset_id;
	/* gpio */
	uint8_t gpio_num;
	gpio_pin_t gpio_clk;
	gpio_pin_t gpio_mosi;
	gpio_pin_t gpio_miso;
	gpio_pin_t gpio_cs0;
	gpio_pin_t gpio_wp;
	gpio_pin_t gpio_hold;
	gpio_muxsel_t mux;
	gpio_driving_level_t driv_level;
	/* dma */
	uint32_t drq_tx;
	uint32_t drq_rx;
	/* hw data */
	struct sunxi_spi_hw_data *hw_data;
};

enum sunxi_spi_quirk_flags {
	DMA_FORCE_FIXED = BIT(0),	/* workaround for spi RX_FIFO underrun issue. fixed on sun8iw21 */
	INDEPENDENT_BSR = BIT(1),	/* identify SPI_BSR register exsit or not. addition on sun55iw3 */
	NEW_SAMPLE_MODE = BIT(2),	/* new mode of sample timing including maximum 3 cycle delay and delay chain control. */
	NEW_SAMPLE_MODE_RST = BIT(3),	/* workaround for invisible fifo under new sample mode synchronize issue. */
};

struct sunxi_spi_hw_data {
	u32 master_mode_extra;	/* flag to identify hardware controller slave mode extra support */
	u32 slave_mode_extra;	/* flag to identify hardware controller master mode extra support */
	u32 hw_bus_mode;		/* flag to identify hardware controller bus mode support */
	u32 quirk_flag;
	u8 rx_fifosize;
	u8 tx_fifosize;
#if defined(CONFIG_ARCH_SUN55IW3)
	unsigned long dma_sel_addr;
	unsigned long dma_sel_offset;
	u32 dma_sel_bit;
#endif
};

__attribute__((__unused__)) static struct sunxi_spi_hw_data sunxi_spi_data_v1_1 = {
	.hw_bus_mode = HAL_SPI_BUS_MASTER | HAL_SPI_BUS_SLAVE | HAL_SPI_BUS_BIT | HAL_SPI_BUS_FLASH,
	.master_mode_extra = SPI_TX_DUAL | SPI_TX_QUAD | SPI_RX_DUAL | SPI_RX_QUAD,
	.quirk_flag = NEW_SAMPLE_MODE | NEW_SAMPLE_MODE_RST,
	.rx_fifosize = 64,
	.tx_fifosize = 64,
};

__attribute__((__unused__)) static struct sunxi_spi_hw_data sunxi_spi_data_v1_3 = {
	.hw_bus_mode = HAL_SPI_BUS_MASTER | HAL_SPI_BUS_SLAVE | HAL_SPI_BUS_BIT | HAL_SPI_BUS_FLASH,
	.master_mode_extra = SPI_TX_DUAL | SPI_TX_QUAD | SPI_RX_DUAL | SPI_RX_QUAD,
	.quirk_flag = INDEPENDENT_BSR | NEW_SAMPLE_MODE | NEW_SAMPLE_MODE_RST,
	.rx_fifosize = 128,
	.tx_fifosize = 64,
#if defined(CONFIG_ARCH_SUN55IW3)
	.dma_sel_addr = 0x07010000,
	.dma_sel_offset = 0x370,
	.dma_sel_bit = 4,
#endif
};

__attribute__((__unused__)) static struct sunxi_spi_hw_data sunxi_spi_data_v1_5 = {
	.hw_bus_mode = HAL_SPI_BUS_MASTER | HAL_SPI_BUS_SLAVE | HAL_SPI_BUS_BIT | HAL_SPI_BUS_FLASH,
	.master_mode_extra = SPI_TX_DUAL | SPI_TX_QUAD | SPI_RX_DUAL | SPI_RX_QUAD,
	.slave_mode_extra = SPI_RX_DUAL | SPI_RX_QUAD,
	.quirk_flag = INDEPENDENT_BSR | NEW_SAMPLE_MODE,
	.rx_fifosize = 128,
	.tx_fifosize = 128,
};

#if defined(CONFIG_ARCH_SUN300IW1)
#include "platform/spi_sun300iw1.h"
#endif

#endif /* __PLATFORM_SPI_H__ */
