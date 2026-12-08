/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __SPI_SUN300IW1_H__
#define __SPI_SUN300IW1_H__

#define SUNXI_SPI0_PBASE         (0x44025000ul) /* 4K */
#define SUNXI_SPI1_PBASE         (0x44026000ul) /* 4K */
#define SUNXI_SPI2_PBASE         (0x44027000ul) /* 4K */

#define SUNXI_IRQ_SPI0          MAKE_IRQn(31, 0)
#define SUNXI_IRQ_SPI1          MAKE_IRQn(32, 0)
#define SUNXI_IRQ_SPI2          MAKE_IRQn(33, 0)

__attribute__((__unused__)) static struct sunxi_spi_params_t g_sunxi_spi_params[] = {
	/* SPI0 */
	{   .port = 0,
		.reg_base = SUNXI_SPI0_PBASE, .irq_num = SUNXI_IRQ_SPI0, .gpio_num = 6,
		.pclk_pll_type = AW_AON_CCU, .pclk_pll_id = CLK_AON_PERI_PLL_307M_FIXED_DIV,
		.pclk_hosc_type = AW_AON_CCU, .pclk_hosc_id = CLK_AON_HOSC_FAKE_MUX,
		.bus_type = AW_APP_CCU, .bus_id = CLK_APP_BUS_SPI_GATE,
		.mclk_type = AW_APP_CCU, .mclk_id = CLK_APP_SPI,
		.reset_type = AW_APP_CCU, .reset_id = RST_APP_BUS_SPI,
		.gpio_clk = GPIOC(9), .gpio_cs0 = GPIOC(10), .gpio_mosi = GPIOC(8),
		.gpio_miso = GPIOC(11), .gpio_wp = GPIOC(6), .gpio_hold = GPIOC(7),
		.mux = 3, .driv_level = GPIO_DRIVING_LEVEL3,
	#ifdef CONFIG_DRIVERS_DMA
		.drq_tx = DRQDST_SPI0_TX, .drq_rx = DRQSRC_SPI0_RX,
	#endif
		.hw_data = &sunxi_spi_data_v1_1,
	},
	/* SPI1 */
	{   .port = 1,
		.reg_base = SUNXI_SPI1_PBASE, .irq_num = SUNXI_IRQ_SPI1, .gpio_num = 4,
		.pclk_pll_type = AW_AON_CCU, .pclk_pll_id = CLK_AON_PERI_PLL_307M_FIXED_DIV,
		.pclk_hosc_type = AW_AON_CCU, .pclk_hosc_id = CLK_AON_HOSC_FAKE_MUX,
		.bus_type = AW_APP_CCU, .bus_id = CLK_APP_BUS_SPI1_GATE,
		.mclk_type = AW_APP_CCU, .mclk_id = CLK_APP_SPI1,
		.reset_type = AW_APP_CCU, .reset_id = RST_APP_BUS_SPI1,
		.gpio_cs0 = GPIOD(1), .gpio_clk = GPIOD(2), .gpio_mosi = GPIOD(3),
		.gpio_miso = GPIOD(4),
		.mux = 8, .driv_level = GPIO_DRIVING_LEVEL3,
	#ifdef CONFIG_DRIVERS_DMA
		.drq_tx = DRQDST_SPI1_TX, .drq_rx = DRQSRC_SPI1_RX,
	#endif
		.hw_data = &sunxi_spi_data_v1_1,
	},
	/* SPI2 */
	{   .port = 2,
		.reg_base = SUNXI_SPI2_PBASE, .irq_num = SUNXI_IRQ_SPI2, .gpio_num = 6,
		.pclk_pll_type = AW_AON_CCU, .pclk_pll_id = CLK_AON_PERI_PLL_307M_FIXED_DIV,
		.pclk_hosc_type = AW_AON_CCU, .pclk_hosc_id = CLK_AON_HOSC_FAKE_MUX,
		.bus_type = AW_APP_CCU, .bus_id = CLK_APP_BUS_SPI2_GATE,
		.mclk_type = AW_APP_CCU, .mclk_id = CLK_APP_SPI2,
		.reset_type = AW_APP_CCU, .reset_id = RST_APP_BUS_SPI2,
		.gpio_clk = GPIOA(5), .gpio_mosi = GPIOA(6), .gpio_miso = GPIOA(8),
		.gpio_miso = GPIOA(7), .gpio_hold = GPIOD(9), .gpio_wp = GPIOD(10),
		.mux = 7, .driv_level = GPIO_DRIVING_LEVEL3,
	#ifdef CONFIG_DRIVERS_DMA
		.drq_tx = DRQDST_SPI2_TX, .drq_rx = DRQSRC_SPI2_RX,
	#endif
		.hw_data = &sunxi_spi_data_v1_1,
	},
};

#define SPI_MAX_NUM ARRAY_SIZE(g_sunxi_spi_params)

#endif /*__SPI_SUN300IW1_H__  */
