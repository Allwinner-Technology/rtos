/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2020-2026 Allwinner Technology Co., Ltd.
 */

/*
 * SUNXI SPI Controller Driver
 *
 */

#include <hal_cache.h>
#include <hal_mem.h>
#include <hal_osal.h>
#include <script.h>
#ifdef CONFIG_DRIVER_SYSCONFIG
#include <hal_cfg.h>
#endif

#include "spi-sunxi.h"
#include "spi-sunxi-debug.h"

// #define SPI_DATA_LEVEL
// #define SPI_DUMPREG_LEVEL

static struct sunxi_spi g_sunxi_spi[SPI_MAX_NUM];
extern struct sunxi_spi_params_t g_sunxi_spi_params[SPI_MAX_NUM];
#ifdef SUNXI_SPI_SIP_PARAMS
extern struct sunxi_spi_params_t g_sunxi_spi_params_sip[SPI_SIP_MAX_NUM];
#endif

static struct sunxi_spi *sunxi_get_spi(int port)
{
	struct sunxi_spi *sspi = NULL;

	if (port >= 0 && port < SPI_MAX_NUM)
		sspi = &g_sunxi_spi[port];

	return sspi;
}

inline bool sunxi_spi_is_slave(struct sunxi_spi *sspi)
{
	return (sspi->bus_mode == HAL_SPI_BUS_SLAVE);
}

/* SPI Controller Hardware Register Operation Start */

static void sunxi_spi_enable_tp(struct sunxi_spi *sspi)
{
	u32 reg_val = readl(sspi->base_addr + SUNXI_SPI_GC_REG);
	reg_val |= SUNXI_SPI_GC_TP_EN;
	writel(reg_val, sspi->base_addr + SUNXI_SPI_GC_REG);
}

static void sunxi_spi_disable_tp(struct sunxi_spi *sspi)
{
	u32 reg_val = readl(sspi->base_addr + SUNXI_SPI_GC_REG);
	reg_val &= ~SUNXI_SPI_GC_TP_EN;
	writel(reg_val, sspi->base_addr + SUNXI_SPI_GC_REG);
}

static void sunxi_spi_set_master(struct sunxi_spi *sspi)
{
	u32 reg_val = readl(sspi->base_addr + SUNXI_SPI_GC_REG);
	reg_val |= SUNXI_SPI_GC_MODE;
	writel(reg_val, sspi->base_addr + SUNXI_SPI_GC_REG);
}

static void sunxi_spi_set_slave(struct sunxi_spi *sspi)
{
	u32 reg_val = readl(sspi->base_addr + SUNXI_SPI_GC_REG);
	reg_val &= ~SUNXI_SPI_GC_MODE;
	writel(reg_val, sspi->base_addr + SUNXI_SPI_GC_REG);
}

static void sunxi_spi_enable_bus(struct sunxi_spi *sspi)
{
	u32 reg_val = readl(sspi->base_addr + SUNXI_SPI_GC_REG);
	reg_val |= SUNXI_SPI_GC_EN;
	writel(reg_val, sspi->base_addr + SUNXI_SPI_GC_REG);
}

static void sunxi_spi_disable_bus(struct sunxi_spi *sspi)
{
	u32 reg_val = readl(sspi->base_addr + SUNXI_SPI_GC_REG);
	reg_val &= ~SUNXI_SPI_GC_EN;
	writel(reg_val, sspi->base_addr + SUNXI_SPI_GC_REG);
}

static void sunxi_spi_start_xfer(struct sunxi_spi *sspi)
{
	u32 reg_val = readl(sspi->base_addr + SUNXI_SPI_TC_REG);
	reg_val |= SUNXI_SPI_TC_XCH;
	writel(reg_val, sspi->base_addr + SUNXI_SPI_TC_REG);
}

static void sunxi_spi_set_dummy_type(struct sunxi_spi *sspi, bool ddb)
{
	u32 reg_val = readl(sspi->base_addr + SUNXI_SPI_TC_REG);

	if (ddb)
		reg_val |= SUNXI_SPI_TC_DDB;
	else
		reg_val &= ~SUNXI_SPI_TC_DDB;

	writel(reg_val, sspi->base_addr + SUNXI_SPI_TC_REG);
}

static void sunxi_spi_set_discard_burst(struct sunxi_spi *sspi, bool dhb)
{
	u32 reg_old, reg_new;

	reg_new = reg_old = readl(sspi->base_addr + SUNXI_SPI_TC_REG);

	if (dhb)
		reg_new |= SUNXI_SPI_TC_DHB;
	else
		reg_new &= ~SUNXI_SPI_TC_DHB;

	if (reg_new != reg_old)
		writel(reg_new, sspi->base_addr + SUNXI_SPI_TC_REG);
}

static void sunxi_spi_ss_level(struct sunxi_spi *sspi, bool status)
{
	u32 reg_val = readl(sspi->base_addr + SUNXI_SPI_TC_REG);

	if (status)
		reg_val |= SUNXI_SPI_TC_SS_LEVEL;
	else
		reg_val &= ~SUNXI_SPI_TC_SS_LEVEL;

	writel(reg_val, sspi->base_addr + SUNXI_SPI_TC_REG);
}

static void sunxi_spi_ss_owner(struct sunxi_spi *sspi, u32 owner)
{
	u32 reg_val = readl(sspi->base_addr + SUNXI_SPI_TC_REG);

	switch (owner) {
	case HAL_SPI_CS_AUTO:
		reg_val &= ~SUNXI_SPI_TC_SS_OWNER;
		break;
	case HAL_SPI_CS_SOFT:
		reg_val |= SUNXI_SPI_TC_SS_OWNER;
		break;
	}

	writel(reg_val, sspi->base_addr + SUNXI_SPI_TC_REG);
}

static int sunxi_spi_ss_select(struct sunxi_spi *sspi, u8 cs)
{
	u32 reg_old, reg_new;
	int ret = 0;

	if (cs < SUNXI_SPI_CS_MAX) {
		reg_new = reg_old = readl(sspi->base_addr + SUNXI_SPI_TC_REG);
		reg_new &= ~SUNXI_SPI_TC_SS_SEL;
		reg_new |= (cs << SUNXI_SPI_TC_SS_SEL_POS) & SUNXI_SPI_TC_SS_SEL;
		if (reg_new != reg_old)
		writel(reg_new, sspi->base_addr + SUNXI_SPI_TC_REG);
		ret = HAL_SPI_MASTER_OK;
	} else {
		ret = HAL_SPI_MASTER_ERROR;
	}

	return ret;
}

static void sunxi_spi_ss_ctrl(struct sunxi_spi *sspi, bool ssctl)
{
	u32 reg_val = readl(sspi->base_addr + SUNXI_SPI_TC_REG);

	if (ssctl)
		reg_val |= SUNXI_SPI_TC_SSCTL;
	else
		reg_val &= ~SUNXI_SPI_TC_SSCTL;

	writel(reg_val, sspi->base_addr + SUNXI_SPI_TC_REG);
}

static void sunxi_spi_ss_polarity(struct sunxi_spi *sspi, bool pol)
{
	u32 reg_old, reg_new;

	reg_new = reg_old = readl(sspi->base_addr + SUNXI_SPI_TC_REG);

	if (pol)
		reg_new |= SUNXI_SPI_TC_SPOL;
	else
		reg_new &= ~SUNXI_SPI_TC_SPOL;

	if (reg_new != reg_old)
		writel(reg_new, sspi->base_addr + SUNXI_SPI_TC_REG);
}

static void sunxi_spi_config_tc(struct sunxi_spi *sspi, u32 config)
{
	u32 reg_old, reg_new;

	reg_new = reg_old = readl(sspi->base_addr + SUNXI_SPI_TC_REG);

	if (config & SPI_CPOL)
		reg_new |= SUNXI_SPI_TC_CPOL;
	else
		reg_new &= ~SUNXI_SPI_TC_CPOL;

	if (config & SPI_CPHA)
		reg_new |= SUNXI_SPI_TC_CPHA;
	else
		reg_new &= ~SUNXI_SPI_TC_CPHA;

	if (config & SPI_LSB_FIRST)
		reg_new |= SUNXI_SPI_TC_FBS;
	else
		reg_new &= ~SUNXI_SPI_TC_FBS;

	if (reg_new != reg_old)
		writel(reg_new, sspi->base_addr + SUNXI_SPI_TC_REG);
}

static void sunxi_spi_enable_irq(struct sunxi_spi *sspi, u32 bitmap)
{
	u32 reg_val = readl(sspi->base_addr + SUNXI_SPI_INT_CTL_REG);
	bitmap &= SUNXI_SPI_INT_CTL_MASK;
	reg_val |= bitmap;
	writel(reg_val, sspi->base_addr + SUNXI_SPI_INT_CTL_REG);
}

static void sunxi_spi_disable_irq(struct sunxi_spi *sspi, u32 bitmap)
{
	u32 reg_val = readl(sspi->base_addr + SUNXI_SPI_INT_CTL_REG);
	bitmap &= SUNXI_SPI_INT_CTL_MASK;
	reg_val &= ~bitmap;
	writel(reg_val, sspi->base_addr + SUNXI_SPI_INT_CTL_REG);
}

static inline u32 sunxi_spi_qry_irq_enable(struct sunxi_spi *sspi)
{
	return (SUNXI_SPI_INT_CTL_MASK & readl(sspi->base_addr + SUNXI_SPI_INT_CTL_REG));
}

static inline u32 sunxi_spi_qry_irq_pending(struct sunxi_spi *sspi)
{
	return (SUNXI_SPI_INT_STA_MASK & readl(sspi->base_addr + SUNXI_SPI_INT_STA_REG));
}

static void sunxi_spi_clr_irq_pending(struct sunxi_spi *sspi, u32 bitmap)
{
	bitmap &= SUNXI_SPI_INT_STA_MASK;
	writel(bitmap, sspi->base_addr + SUNXI_SPI_INT_STA_REG);
}

static void sunxi_spi_reset_txfifo(struct sunxi_spi *sspi)
{
	u32 reg_val = readl(sspi->base_addr + SUNXI_SPI_FIFO_CTL_REG);

	reg_val |= SUNXI_SPI_FIFO_CTL_TX_RST;
	writel(reg_val, sspi->base_addr + SUNXI_SPI_FIFO_CTL_REG);

	/* Hardware will auto clear this bit when fifo reset
	 * Before return, driver must wait reset opertion complete
	 */
	SPI_DBG(sspi, "wait for fifo reset\n");
	while (readl(sspi->base_addr + SUNXI_SPI_FIFO_CTL_REG) & SUNXI_SPI_FIFO_CTL_TX_RST)
		;
	SPI_DBG(sspi, "fifo reset completed\n");
}

static void sunxi_spi_reset_rxfifo(struct sunxi_spi *sspi)
{
	u32 reg_val = readl(sspi->base_addr + SUNXI_SPI_FIFO_CTL_REG);

	reg_val |= SUNXI_SPI_FIFO_CTL_RX_RST;
	writel(reg_val, sspi->base_addr + SUNXI_SPI_FIFO_CTL_REG);

	/* Hardware will auto clear this bit when fifo reset
	 * Before return, driver must wait reset opertion complete
	 */
	SPI_DBG(sspi, "wait for fifo reset\n");
	while (readl(sspi->base_addr + SUNXI_SPI_FIFO_CTL_REG) & SUNXI_SPI_FIFO_CTL_RX_RST)
		;
	SPI_DBG(sspi, "fifo reset completed\n");
}

static inline void sunxi_spi_reset_fifo(struct sunxi_spi *sspi)
{
	sunxi_spi_reset_txfifo(sspi);
	sunxi_spi_reset_rxfifo(sspi);
}

static void sunxi_spi_enable_dma_irq(struct sunxi_spi *sspi, u32 bitmap)
{
	u32 reg_old, reg_new;
	reg_new = reg_old = readl(sspi->base_addr + SUNXI_SPI_FIFO_CTL_REG);
	bitmap &= SUNXI_SPI_FIFO_CTL_DRQ_EN;
	reg_new |= bitmap;
	if (reg_new != reg_old)
		writel(reg_new, sspi->base_addr + SUNXI_SPI_FIFO_CTL_REG);
}

static void sunxi_spi_disable_dma_irq(struct sunxi_spi *sspi, u32 bitmap)
{
	u32 reg_old, reg_new;
	reg_new = reg_old = readl(sspi->base_addr + SUNXI_SPI_FIFO_CTL_REG);
	bitmap &= SUNXI_SPI_FIFO_CTL_DRQ_EN;
	reg_new &= ~bitmap;
	if (reg_new != reg_old)
		writel(reg_new, sspi->base_addr + SUNXI_SPI_FIFO_CTL_REG);
}

static void sunxi_spi_set_fifo_trig_level_rx(struct sunxi_spi *sspi, u32 level)
{
	u32 reg_old, reg_new;
	reg_new = reg_old = readl(sspi->base_addr + SUNXI_SPI_FIFO_CTL_REG);
	level &= (SUNXI_SPI_FIFO_CTL_RX_TRIG_LEVEL >> SUNXI_SPI_FIFO_CTL_RX_TRIG_LEVEL_POS);
	reg_new &= ~SUNXI_SPI_FIFO_CTL_RX_TRIG_LEVEL;
	reg_new |= (level << SUNXI_SPI_FIFO_CTL_RX_TRIG_LEVEL_POS);
	if (reg_new != reg_old)
		writel(reg_new, sspi->base_addr + SUNXI_SPI_FIFO_CTL_REG);
}

static void sunxi_spi_set_fifo_trig_level_tx(struct sunxi_spi *sspi, u32 level)
{
	u32 reg_old, reg_new;
	reg_new = reg_old = readl(sspi->base_addr + SUNXI_SPI_FIFO_CTL_REG);
	level &= (SUNXI_SPI_FIFO_CTL_TX_TRIG_LEVEL >> SUNXI_SPI_FIFO_CTL_TX_TRIG_LEVEL_POS);
	reg_new &= ~SUNXI_SPI_FIFO_CTL_TX_TRIG_LEVEL;
	reg_new |= (level << SUNXI_SPI_FIFO_CTL_TX_TRIG_LEVEL_POS);
	if (reg_new != reg_old)
		writel(reg_new, sspi->base_addr + SUNXI_SPI_FIFO_CTL_REG);
}

static u32 sunxi_spi_get_txfifo_cnt(struct sunxi_spi *sspi)
{
	u32 reg_val = readl(sspi->base_addr + SUNXI_SPI_FIFO_STA_REG) & SUNXI_SPI_FIFO_STA_TX_CNT;
	return (reg_val >> SUNXI_SPI_FIFO_STA_TX_CNT_POS);
}

static u32 sunxi_spi_get_rxfifo_cnt(struct sunxi_spi *sspi)
{
	u32 reg_val = readl(sspi->base_addr + SUNXI_SPI_FIFO_STA_REG) & SUNXI_SPI_FIFO_STA_RX_CNT;
	return (reg_val >> SUNXI_SPI_FIFO_STA_RX_CNT_POS);
}

static void sunxi_spi_set_bc_tc_stc(struct sunxi_spi *sspi, u32 tx_len, u32 rx_len, u32 stc_len, u32 dummy_cnt)
{
	u32 reg_val;

	/* set total burst number into MBC register */
	reg_val = readl(sspi->base_addr + SUNXI_SPI_MBC_REG);
	reg_val &= ~SUNXI_SPI_MBC;
	reg_val |= ((tx_len + rx_len + dummy_cnt) & SUNXI_SPI_MBC);
	writel(reg_val, sspi->base_addr + SUNXI_SPI_MBC_REG);

	/* set write transmit counter into MTC register */
	reg_val = readl(sspi->base_addr + SUNXI_SPI_MTC_REG);
	reg_val &= ~SUNXI_SPI_MWTC;
	reg_val |= (tx_len & SUNXI_SPI_MWTC);
	writel(reg_val, sspi->base_addr + SUNXI_SPI_MTC_REG);

	/* set dummy burst counter and single mode transmit counter into BCC register */
	reg_val = readl(sspi->base_addr + SUNXI_SPI_BCC_REG);
	reg_val &= ~SUNXI_SPI_BCC_STC;
	reg_val |= (stc_len & SUNXI_SPI_BCC_STC);
	reg_val &= ~SUNXI_SPI_BCC_DBC;
	reg_val |= (dummy_cnt << SUNXI_SPI_BCC_DBC_POS) & SUNXI_SPI_BCC_DBC;
	writel(reg_val, sspi->base_addr + SUNXI_SPI_BCC_REG);
}

static void sunxi_spi_enable_dual(struct sunxi_spi *sspi)
{
	u32 reg_new, reg_old;
	reg_new = reg_old = readl(sspi->base_addr + SUNXI_SPI_BCC_REG);
	reg_new |= SUNXI_SPI_BCC_DRM;
	if (reg_new != reg_old)
		writel(reg_new, sspi->base_addr + SUNXI_SPI_BCC_REG);
}

static void sunxi_spi_disable_dual(struct sunxi_spi *sspi)
{
	u32 reg_new, reg_old;
	reg_new = reg_old = readl(sspi->base_addr + SUNXI_SPI_BCC_REG);
	reg_new &= ~SUNXI_SPI_BCC_DRM;
	if (reg_new != reg_old)
		writel(reg_new, sspi->base_addr + SUNXI_SPI_BCC_REG);
}

static void sunxi_spi_enable_quad(struct sunxi_spi *sspi)
{
	u32 reg_new, reg_old;
	reg_new = reg_old = readl(sspi->base_addr + SUNXI_SPI_BCC_REG);
	reg_new |= SUNXI_SPI_BCC_QUAD_EN;
	if (reg_new != reg_old)
		writel(reg_new, sspi->base_addr + SUNXI_SPI_BCC_REG);
}

static void sunxi_spi_disable_quad(struct sunxi_spi *sspi)
{
	u32 reg_new, reg_old;
	reg_new = reg_old = readl(sspi->base_addr + SUNXI_SPI_BCC_REG);
	reg_new &= ~SUNXI_SPI_BCC_QUAD_EN;
	if (reg_new != reg_old)
		writel(reg_new, sspi->base_addr + SUNXI_SPI_BCC_REG);
}

static void sunxi_spi_soft_reset(struct sunxi_spi *sspi)
{
	u32 reg_val = readl(sspi->base_addr + SUNXI_SPI_GC_REG);

	reg_val |= SUNXI_SPI_GC_SRST;
	writel(reg_val, sspi->base_addr + SUNXI_SPI_GC_REG);

	/* Hardware will auto clear this bit when soft reset
	 * Before return, driver must wait reset opertion complete */
	SPI_DBG(sspi, "wait for soft reset\n");
	while (readl(sspi->base_addr + SUNXI_SPI_GC_REG) & SUNXI_SPI_GC_SRST)
		;
	SPI_DBG(sspi, "soft reset completed\n");
}
/* SPI Controller Hardware Register Operation End */

static hal_spi_master_status_t sunxi_spi_xfer_setup(struct sunxi_spi *sspi, hal_spi_master_transfer_t *t)
{
	hal_spi_master_status_t ret = 0;

	if (sspi->bus_mode == HAL_SPI_BUS_FLASH) {
		if (sspi->xfer_setup)
			return ret;
		else
			sspi->xfer_setup = true;
	}

	switch (sspi->bus_mode) {
	case HAL_SPI_BUS_MASTER:
	case HAL_SPI_BUS_FLASH:
	case HAL_SPI_BUS_SLAVE:
		sunxi_spi_config_tc(sspi, sspi->spi_mode);
		break;
	case HAL_SPI_BUS_BIT:
		sunxi_spi_bit_config_tc(sspi, sspi->spi_mode);
		break;
	default:
		SPI_ERR(sspi, "setup bus mode %d unsupport\n", sspi->bus_mode);
		ret = HAL_SPI_MASTER_INVALID_PARAMETER;
	}

	return ret;
}

static void sunxi_spi_bus_set_cs(struct sunxi_spi *sspi, bool status)
{
	int ret = 0;

	ret = sunxi_spi_ss_select(sspi, sspi->spi_cs);
	if (ret < 0) {
		SPI_ERR(sspi, "failed to select cs %d\n", sspi->spi_cs);
		return ;
	}

	sunxi_spi_ss_polarity(sspi, !(sspi->spi_mode & SPI_CS_HIGH));

	if (sspi->cs_mode == HAL_SPI_CS_SOFT)
		sunxi_spi_ss_level(sspi, status);
}

static void sunxi_spi_set_cs(struct sunxi_spi *sspi, bool status)
{
	switch (sspi->bus_mode) {
	case HAL_SPI_BUS_BIT:
		sunxi_spi_bit_set_cs(sspi, status);
		break;
	default:
		sunxi_spi_bus_set_cs(sspi, status);
	}
}

static bool sunxi_spi_can_dma(struct sunxi_spi *sspi, u32 len)
{
	return (sspi->use_dma && len >= min(sspi->para->hw_data->rx_fifosize, sspi->para->hw_data->tx_fifosize));
}

static int sunxi_spi_mode_check_master(struct sunxi_spi *sspi, hal_spi_master_transfer_t *t)
{
	int ret = 0;

	/* full duplex */
	if (t->tx_buf && t->rx_buf) {
		if (sspi->bus_mode == HAL_SPI_BUS_FLASH) { /* fake full duplex for flash read/write */
			sunxi_spi_set_discard_burst(sspi, true);
			sunxi_spi_set_bc_tc_stc(sspi, t->tx_len, t->rx_len, t->tx_single_len, t->dummy_byte);
			sspi->mode_type = FULL_DUPLEX_TX_RX;

			switch (t->rx_nbits) {
			case SPI_NBITS_QUAD:
				sunxi_spi_disable_dual(sspi);
				sunxi_spi_enable_quad(sspi);
				break;
			case SPI_NBITS_DUAL:
				sunxi_spi_disable_quad(sspi);
				sunxi_spi_enable_dual(sspi);
				break;
			default:
				sunxi_spi_disable_quad(sspi);
				sunxi_spi_disable_dual(sspi);
			}
		} else { /* real full duplex transmit by single mode */
			sunxi_spi_set_discard_burst(sspi, false);
			sunxi_spi_disable_quad(sspi);
			sunxi_spi_disable_dual(sspi);
			sunxi_spi_set_bc_tc_stc(sspi, t->tx_len, 0, t->tx_single_len, 0);
			sspi->mode_type = SINGLE_FULL_DUPLEX_TX_RX;
		}
	} else {
		/* half duplex transmit */
		sunxi_spi_set_discard_burst(sspi, true);
		if (t->tx_buf) {
			switch (t->tx_nbits) {
			case SPI_NBITS_QUAD:
				sunxi_spi_disable_dual(sspi);
				sunxi_spi_enable_quad(sspi);
				sunxi_spi_set_bc_tc_stc(sspi, t->tx_len, 0, t->tx_single_len, t->dummy_byte);
				sspi->mode_type = QUAD_HALF_DUPLEX_TX;
				break;
			case SPI_NBITS_DUAL:
				sunxi_spi_disable_quad(sspi);
				sunxi_spi_enable_dual(sspi);
				sunxi_spi_set_bc_tc_stc(sspi, t->tx_len, 0, t->tx_single_len, t->dummy_byte);
				sspi->mode_type = DUAL_HALF_DUPLEX_TX;
				break;
			default:
				sunxi_spi_disable_quad(sspi);
				sunxi_spi_disable_dual(sspi);
				sunxi_spi_set_bc_tc_stc(sspi, t->tx_len, 0, t->tx_len, t->dummy_byte);
				sspi->mode_type = SINGLE_HALF_DUPLEX_TX;
			}
		} else if (t->rx_buf) {
			switch (t->rx_nbits) {
			case SPI_NBITS_QUAD:
				sunxi_spi_disable_dual(sspi);
				sunxi_spi_enable_quad(sspi);
				sunxi_spi_set_bc_tc_stc(sspi, 0, t->rx_len, 0, t->dummy_byte);
				sspi->mode_type = QUAD_HALF_DUPLEX_RX;
				break;
			case SPI_NBITS_DUAL:
				sunxi_spi_disable_quad(sspi);
				sunxi_spi_enable_dual(sspi);
				sunxi_spi_set_bc_tc_stc(sspi, 0, t->rx_len, 0, t->dummy_byte);
				sspi->mode_type = DUAL_HALF_DUPLEX_RX;
				break;
			default:
				sunxi_spi_disable_quad(sspi);
				sunxi_spi_disable_dual(sspi);
				sunxi_spi_set_bc_tc_stc(sspi, 0, t->rx_len, 0, t->dummy_byte);
				sspi->mode_type = SINGLE_HALF_DUPLEX_RX;
			}
		}
	}

	SPI_DBG(sspi, "master mode type %d\n", sspi->mode_type);

	return ret;
}

static int sunxi_spi_mode_check_slave(struct sunxi_spi *sspi, hal_spi_master_transfer_t *t)
{
	int ret = 0;

	if (t->tx_buf && t->rx_buf) {
		SPI_ERR(sspi, "slave mode not support full duplex mode\n");
		ret = HAL_SPI_MASTER_INVALID_PARAMETER;
	} else {
		sunxi_spi_set_discard_burst(sspi, true);
		sunxi_spi_disable_quad(sspi);
		sunxi_spi_disable_dual(sspi);
		sunxi_spi_set_bc_tc_stc(sspi, 0, 0, 0, 0);
		if (t->tx_buf)
			sspi->mode_type = SINGLE_HALF_DUPLEX_TX;
		else if (t->rx_buf)
			sspi->mode_type = SINGLE_HALF_DUPLEX_RX;
		SPI_DBG(sspi, "slave mode type %d\n", sspi->mode_type);
	}

	return ret;
}

static int sunxi_spi_mode_check(struct sunxi_spi *sspi, hal_spi_master_transfer_t *t)
{
	int ret = 0;

	switch (sspi->bus_mode) {
	case HAL_SPI_BUS_MASTER:
	case HAL_SPI_BUS_FLASH:
		ret = sunxi_spi_mode_check_master(sspi, t);
		break;
	case HAL_SPI_BUS_SLAVE:
		ret = sunxi_spi_mode_check_slave(sspi, t);
		break;
	case HAL_SPI_BUS_BIT:
		ret = sunxi_spi_mode_check_bit(sspi, t);
		break;
	default:
		SPI_ERR(sspi, "mode check bus mode %d unsupport\n", sspi->bus_mode);
		ret = HAL_SPI_MASTER_INVALID_PARAMETER;
	}

	return ret;
}

static hal_spi_master_status_t sunxi_spi_cpu_rx(struct sunxi_spi *sspi, hal_spi_master_transfer_t *t)
{
	u32 len = t->rx_len;
	u8 *buf = t->rx_buf;
	int poll_time = SUNXI_SPI_POLL_TIMEOUT;

	while (len && poll_time) {
		/* rxFIFO counter */
		if (sunxi_spi_get_rxfifo_cnt(sspi)) {
			*buf++ = readb(sspi->base_addr + SUNXI_SPI_RXDATA_REG);
			--len;
			poll_time = SUNXI_SPI_POLL_TIMEOUT;
		} else {
			--poll_time;
		}
	}

	if (poll_time <= 0) {
		SPI_ERR(sspi, "cpu rx time out with left len %d\n", len);
		sspi->result = SPI_XFER_FAILED;
		return HAL_SPI_MASTER_ERROR_TIMEOUT;
	}

	return HAL_SPI_MASTER_OK;
}

static hal_spi_master_status_t sunxi_spi_cpu_tx(struct sunxi_spi *sspi, hal_spi_master_transfer_t *t)
{
	u32 len = t->tx_len;
	const u8 *buf = t->tx_buf;
	int poll_time = SUNXI_SPI_POLL_TIMEOUT;

	while (len && poll_time) {
		if (sunxi_spi_get_txfifo_cnt(sspi) >= sspi->para->hw_data->tx_fifosize) {
			--poll_time;
		} else {
			writeb(*buf++, sspi->base_addr + SUNXI_SPI_TXDATA_REG);
			--len;
			poll_time = SUNXI_SPI_POLL_TIMEOUT;
		}
	}

	if (poll_time <= 0) {
		SPI_ERR(sspi, "cpu tx time out with left len %d\n\n", len);
		sspi->result = SPI_XFER_FAILED;
		return HAL_SPI_MASTER_ERROR_TIMEOUT;
	}

	return HAL_SPI_MASTER_OK;
}

static hal_spi_master_status_t sunxi_spi_cpu_tx_rx(struct sunxi_spi *sspi, hal_spi_master_transfer_t *t)
{
	u32 len = t->tx_len;
	const u8 *tx_buf = t->tx_buf;
	u8 *rx_buf = t->rx_buf;
	u32 align_loop, left_loop;
	int i = 0;
	u8 fifosize;
	hal_spi_master_status_t ret = 0;

	fifosize = min(sspi->para->hw_data->rx_fifosize, sspi->para->hw_data->tx_fifosize);

	align_loop = len / fifosize;
	left_loop = len % fifosize;

	if (align_loop > 0) {
		for (i = 0; i < align_loop; i++) {
			sspi->transfer->tx_len = fifosize;
			sspi->transfer->rx_len = fifosize;
			ret = sunxi_spi_cpu_tx(sspi, t);
			if (ret < 0)
				goto err0;
			ret = sunxi_spi_cpu_rx(sspi, t);
			if (ret < 0)
				goto err0;
			sspi->transfer->tx_buf += fifosize;
			sspi->transfer->rx_buf += fifosize;
		}
	}

	if (left_loop) {
		sspi->transfer->tx_len = left_loop;
		sspi->transfer->rx_len = left_loop;
		ret = sunxi_spi_cpu_tx(sspi, t);
		if (ret < 0)
			goto err0;
		ret = sunxi_spi_cpu_rx(sspi, t);
		if (ret < 0)
			goto err0;
	}

err0:
	sspi->transfer->tx_len = len;
	sspi->transfer->rx_len = len;
	sspi->transfer->tx_buf = tx_buf;
	sspi->transfer->rx_buf = rx_buf;
	if (ret < 0)
		SPI_ERR(sspi, "cpu tx rx error with align_%d left_%d i_%d ret_%d\n", align_loop, left_loop, i, ret);

	return ret;
}

#ifdef CONFIG_DRIVERS_DMA
static void sunxi_spi_dma_cb_rx(void *data)
{
	struct sunxi_spi *sspi = (struct sunxi_spi *)data;
	hal_spi_master_transfer_t *t = sspi->transfer;
	u32 cnt = sunxi_spi_get_rxfifo_cnt(sspi);

	SPI_DBG(sspi, "dma rx callback\n");

	if (cnt) {
		SPI_ERR(sspi, "dma done but rxfifo not empty %d\n", cnt);
		sspi->result = SPI_XFER_FAILED;
	}

	hal_dcache_invalidate((unsigned long)sspi->align_dma_rx_buf, ALIGN_UP(t->rx_len, 64));
	memcpy(t->rx_buf, sspi->align_dma_rx_buf, t->rx_len);

	hal_sem_post(sspi->done);
}

static void sunxi_spi_dma_cb_tx(void *data)
{
	__attribute__((__unused__)) struct sunxi_spi *sspi = (struct sunxi_spi *)data;

	SPI_DBG(sspi, "dma tx callback\n");
}

static void sunxi_spi_config_dma(struct dma_slave_config *config, int len, u32 triglevel, bool dma_force_fixed)
{
	int width, burst;

#ifdef CONFIG_DRIVERS_NDMA
	/* NDMA only supports burst 1 and 4 */
	if (len % DMA_SLAVE_BUSWIDTH_4_BYTES == 0) {
		width = DMA_SLAVE_BUSWIDTH_4_BYTES;
		burst = 4;
	} else if (len % DMA_SLAVE_BUSWIDTH_2_BYTES == 0) {
		width = DMA_SLAVE_BUSWIDTH_2_BYTES;
		burst = 4;
	} else {
		width = DMA_SLAVE_BUSWIDTH_1_BYTE;
		burst = 1;
	}
#else
	if (dma_force_fixed) {
		/* if dma is force fixed, use old configuration to make sure the stability and compatibility */
		if (len % DMA_SLAVE_BUSWIDTH_4_BYTES == 0)
			width = DMA_SLAVE_BUSWIDTH_4_BYTES;
		else
			width = DMA_SLAVE_BUSWIDTH_1_BYTE;
		burst = 4;
	} else {
		if (len % DMA_SLAVE_BUSWIDTH_4_BYTES == 0) {
			width = DMA_SLAVE_BUSWIDTH_4_BYTES;
			if (triglevel < SUNXI_SPI_FIFO_DEFAULT)
				burst = 8;
			else
				burst = 16;
		} else if (len % DMA_SLAVE_BUSWIDTH_2_BYTES == 0) {
			width = DMA_SLAVE_BUSWIDTH_2_BYTES;
			burst = 16;
		} else {
			width = DMA_SLAVE_BUSWIDTH_1_BYTE;
			burst = 16;
		}
	}
#endif

	config->src_addr_width = width;
	config->dst_addr_width = width;
	config->src_maxburst = burst;
	config->dst_maxburst = burst;
}

static hal_spi_master_status_t sunxi_spi_config_dma_rx(struct sunxi_spi *sspi, hal_spi_master_transfer_t *t)
{
	hal_dma_chan_status_t ret;
	struct dma_slave_config *config = &sspi->dma_rx.config;

	if (t->rx_len > ALIGN_DMA_BUF_SIZE) {
		SPI_ERR(sspi, "rx len is over dma align buf size %d\n", ALIGN_DMA_BUF_SIZE);
		return HAL_SPI_MASTER_INVALID_PARAMETER;
	}

	memset(sspi->align_dma_rx_buf, 0, t->rx_len);
	hal_dcache_invalidate((unsigned long)sspi->align_dma_rx_buf, ALIGN_UP(t->rx_len, 64));

	config->direction = DMA_DEV_TO_MEM;
	config->dst_addr = (unsigned long)sspi->align_dma_rx_buf;
	config->src_addr = sspi->base_addr + SUNXI_SPI_RXDATA_REG;
#if defined(CONFIG_DRIVERS_NDMA)
	/* NDMA requires burst=1 for SPI slave mode to ensure all data is transferred */
	if (sunxi_spi_is_slave(sspi)) {
		config->src_addr_width = DMA_SLAVE_BUSWIDTH_1_BYTE;
		config->dst_addr_width = DMA_SLAVE_BUSWIDTH_1_BYTE;
		config->dst_maxburst = DMA_SLAVE_BURST_1;
		config->src_maxburst = DMA_SLAVE_BURST_1;
	} else {
		sunxi_spi_config_dma(config, t->rx_len, sspi->rx_triglevel, sspi->para->hw_data->quirk_flag & DMA_FORCE_FIXED);
	}
#else
	if (sunxi_spi_is_slave(sspi) && sspi->para->hw_data->quirk_flag & DMA_FORCE_FIXED) {
		config->src_addr_width = DMA_SLAVE_BUSWIDTH_1_BYTE;
		config->dst_addr_width = DMA_SLAVE_BUSWIDTH_1_BYTE;
		config->dst_maxburst = DMA_SLAVE_BURST_1;
		config->src_maxburst = DMA_SLAVE_BURST_1;
	} else {
		sunxi_spi_config_dma(config, t->rx_len, sspi->rx_triglevel, sspi->para->hw_data->quirk_flag & DMA_FORCE_FIXED);
	}
#endif
	config->slave_id = sunxi_slave_id(DRQDST_SDRAM, sspi->para->drq_rx);

	SPI_DBG(sspi, "config:\n"
				"  direction: %d\n"
				"  src_addr: 0x%08lx,"
				"  dst_addr: 0x%08lx\n"
				"  src_addr_width: %d,"
				"  dst_addr_width: %d\n"
				"  src_maxburst: %u,"
				"  dst_maxburst: %u\n"
				"  slave_id: 0x%08x\n",
				config->direction, config->src_addr,
				config->dst_addr, config->src_addr_width,
				config->dst_addr_width, config->src_maxburst,
				config->dst_maxburst, config->slave_id);

	ret = hal_dma_slave_config(sspi->dma_rx.chan, config);
	if (ret) {
		SPI_ERR(sspi, "dma rx slave config failed %d\n", ret);
		return HAL_SPI_MASTER_ERROR;
	}

	ret = hal_dma_prep_device(sspi->dma_rx.chan, config->dst_addr, config->src_addr, t->rx_len, config->direction);
	if (ret) {
		SPI_ERR(sspi, "dma rx prep device failed %d\n", ret);
		return HAL_SPI_MASTER_ERROR;
	}

	sspi->dma_rx.chan->callback = sunxi_spi_dma_cb_rx;
	sspi->dma_rx.chan->callback_param = (void *)sspi;

	return HAL_SPI_MASTER_OK;
}

static hal_spi_master_status_t sunxi_spi_config_dma_tx(struct sunxi_spi *sspi, hal_spi_master_transfer_t *t)
{
	hal_dma_chan_status_t ret;
	struct dma_slave_config *config = &sspi->dma_tx.config;

	if (t->tx_len > ALIGN_DMA_BUF_SIZE) {
		SPI_ERR(sspi, "tx len is over dma align buf size %d\n", ALIGN_DMA_BUF_SIZE);
		return HAL_SPI_MASTER_INVALID_PARAMETER;
	}

	memcpy(sspi->align_dma_tx_buf, t->tx_buf, t->tx_len);
	hal_dcache_clean((unsigned long)sspi->align_dma_tx_buf, ALIGN_UP(t->tx_len, 64));

	config->direction = DMA_MEM_TO_DEV;
	config->dst_addr = sspi->base_addr + SUNXI_SPI_TXDATA_REG;
	config->src_addr = (unsigned long)sspi->align_dma_tx_buf;
#if defined(CONFIG_DRIVERS_NDMA)
	/* NDMA requires burst=1 for SPI slave mode to ensure all data is transferred */
	if (sunxi_spi_is_slave(sspi)) {
		config->src_addr_width = DMA_SLAVE_BUSWIDTH_1_BYTE;
		config->dst_addr_width = DMA_SLAVE_BUSWIDTH_1_BYTE;
		config->dst_maxburst = DMA_SLAVE_BURST_1;
		config->src_maxburst = DMA_SLAVE_BURST_1;
	} else {
		sunxi_spi_config_dma(config, t->tx_len, sspi->tx_triglevel, sspi->para->hw_data->quirk_flag & DMA_FORCE_FIXED);
	}
#else
	sunxi_spi_config_dma(config, t->tx_len, sspi->tx_triglevel, sspi->para->hw_data->quirk_flag & DMA_FORCE_FIXED);
#endif
	config->slave_id = sunxi_slave_id(sspi->para->drq_tx, DRQDST_SDRAM);

	SPI_DBG(sspi, "config:\n"
				"  direction: %d\n"
				"  src_addr: 0x%08lx,"
				"  dst_addr: 0x%08lx\n"
				"  src_addr_width: %d,"
				"  dst_addr_width: %d\n"
				"  src_maxburst: %u,"
				"  dst_maxburst: %u\n"
				"  slave_id: 0x%08x\n",
				config->direction, config->src_addr,
				config->dst_addr, config->src_addr_width,
				config->dst_addr_width, config->src_maxburst,
				config->dst_maxburst, config->slave_id);

	ret = hal_dma_slave_config(sspi->dma_tx.chan, config);
	if (ret) {
		SPI_ERR(sspi, "dma tx slave config failed %d\n", ret);
		return HAL_SPI_MASTER_ERROR;
	}

	ret = hal_dma_prep_device(sspi->dma_tx.chan, config->dst_addr, config->src_addr, t->tx_len, config->direction);
	if (ret) {
		SPI_ERR(sspi, "dma tx prep device failed %d\n", ret);
		return HAL_SPI_MASTER_ERROR;
	}

	sspi->dma_tx.chan->callback = sunxi_spi_dma_cb_tx;
	sspi->dma_tx.chan->callback_param = (void *)sspi;

	return HAL_SPI_MASTER_OK;
}

static hal_spi_master_status_t sunxi_spi_dma_rx(struct sunxi_spi *sspi, hal_spi_master_transfer_t *t)
{
	hal_dma_chan_status_t ret;

	sunxi_spi_enable_dma_irq(sspi, SUNXI_SPI_FIFO_CTL_RX_DRQ_EN);
	sunxi_spi_config_dma_rx(sspi, t);
	ret = hal_dma_start(sspi->dma_rx.chan);
	if (ret) {
		SPI_ERR(sspi, "dma rx start error %d\n", ret);
		return HAL_SPI_MASTER_ERROR;
	}

	return HAL_SPI_MASTER_OK;
}

static hal_spi_master_status_t sunxi_spi_dma_tx(struct sunxi_spi *sspi, hal_spi_master_transfer_t *t)
{
	hal_dma_chan_status_t ret;

	sunxi_spi_enable_dma_irq(sspi, SUNXI_SPI_FIFO_CTL_TX_DRQ_EN);
	sunxi_spi_config_dma_tx(sspi, t);
	ret = hal_dma_start(sspi->dma_tx.chan);
	if (ret) {
		SPI_ERR(sspi, "dma tx start error %d\n", ret);
		return HAL_SPI_MASTER_ERROR;
	}

	return HAL_SPI_MASTER_OK;
}
#else
static hal_spi_master_status_t sunxi_spi_dma_rx(struct sunxi_spi *sspi, hal_spi_master_transfer_t *t)
{
	return HAL_SPI_MASTER_ERROR;
}

static hal_spi_master_status_t sunxi_spi_dma_tx(struct sunxi_spi *sspi, hal_spi_master_transfer_t *t)
{
	return HAL_SPI_MASTER_ERROR;
}
#endif

static hal_spi_master_status_t sunxi_spi_xfer_master(struct sunxi_spi *sspi, hal_spi_master_transfer_t *t)
{
	bool can_dma = sunxi_spi_can_dma(sspi, t->tx_len) || sunxi_spi_can_dma(sspi, t->rx_len);
	int timeout;
	hal_spi_master_status_t ret = 0;

	sunxi_spi_enable_irq(sspi, SUNXI_SPI_INT_CTL_TC_EN);

	switch (sspi->mode_type) {
	case SINGLE_HALF_DUPLEX_RX:
	case DUAL_HALF_DUPLEX_RX:
	case QUAD_HALF_DUPLEX_RX:
		if (can_dma) {
			SPI_DBG(sspi, "master xfer rx by dma %d\n", t->rx_len);
			sunxi_spi_disable_irq(sspi, SUNXI_SPI_INT_CTL_TC_EN);
			ret = sunxi_spi_dma_rx(sspi, t);
			if (ret < 0)
				goto out;
			sunxi_spi_start_xfer(sspi);
		} else {
			SPI_DBG(sspi, "master xfer rx by cpu %d\n", t->rx_len);
			sunxi_spi_start_xfer(sspi);
			ret = sunxi_spi_cpu_rx(sspi, t);
			if (ret < 0)
				goto out;
		}
		break;
	case SINGLE_HALF_DUPLEX_TX:
	case DUAL_HALF_DUPLEX_TX:
	case QUAD_HALF_DUPLEX_TX:
		if (can_dma) {
			SPI_DBG(sspi, "master xfer tx by dma %d\n", t->tx_len);
			ret = sunxi_spi_dma_tx(sspi, t);
			if (ret < 0)
				goto out;
			sunxi_spi_start_xfer(sspi);
		} else {
			SPI_DBG(sspi, "master xfer tx by cpu %d\n", t->tx_len);
			sunxi_spi_start_xfer(sspi);
			ret = sunxi_spi_cpu_tx(sspi, t);
			if (ret < 0)
				goto out;
		}
		break;
	case SINGLE_FULL_DUPLEX_TX_RX:
		if (can_dma) {
			SPI_DBG(sspi, "master xfer rx & tx by dma %d\n", t->tx_len);
			sunxi_spi_disable_irq(sspi, SUNXI_SPI_INT_CTL_TC_EN);
			ret = sunxi_spi_dma_rx(sspi, t);
			if (ret < 0)
				goto out;
			ret = sunxi_spi_dma_tx(sspi, t);
			if (ret < 0)
				goto out;
			sunxi_spi_start_xfer(sspi);
		} else {
			SPI_DBG(sspi, "master xfer rx & tx by cpu %d\n", t->tx_len);
			sunxi_spi_start_xfer(sspi);
			ret = sunxi_spi_cpu_tx_rx(sspi, t);
			if (ret < 0)
				goto out;
		}
		break;
	case FULL_DUPLEX_TX_RX:
		if (can_dma) {
			SPI_DBG(sspi, "master xfer tx %d then rx %d by dma\n", t->tx_len, t->rx_len);
			sunxi_spi_disable_irq(sspi, SUNXI_SPI_INT_CTL_TC_EN);
			ret = sunxi_spi_dma_tx(sspi, t);
			if (ret < 0)
				goto out;
			ret = sunxi_spi_dma_rx(sspi, t);
			if (ret < 0)
				goto out;
			sunxi_spi_start_xfer(sspi);
		} else {
			SPI_DBG(sspi, "master xfer tx %d then rx %d by cpu\n", t->tx_len, t->rx_len);
			sunxi_spi_start_xfer(sspi);
			ret = sunxi_spi_cpu_tx(sspi, t);
			if (ret < 0)
				goto out;
			ret = sunxi_spi_cpu_rx(sspi, t);
			if (ret < 0)
				goto out;
		}
		break;
	default:
		SPI_ERR(sspi, "unknown master transfer mode type %d\n", sspi->mode_type);
		ret = HAL_SPI_MASTER_INVALID_PARAMETER;
		goto out;
	}

	timeout = hal_sem_timedwait(sspi->done, SUNXI_SPI_XFER_TIMEOUT);
	if (timeout != 0) {
		SPI_ERR(sspi, "master transfer timeout type(%d)\n", sspi->mode_type);
		sspi->result = SPI_XFER_FAILED;
		ret = HAL_SPI_MASTER_ERROR_TIMEOUT;
		goto out;
	} else if (sspi->result < 0) {
		SPI_ERR(sspi, "master transfer failed %d\n", sspi->result);
		ret = HAL_SPI_MASTER_ERROR;
		goto out;
	}

out:
#ifdef CONFIG_DRIVERS_DMA
	if (can_dma) {
		hal_dma_stop(sspi->dma_rx.chan);
		hal_dma_stop(sspi->dma_tx.chan);
		hal_dma_chan_desc_free(sspi->dma_rx.chan);
		hal_dma_chan_desc_free(sspi->dma_tx.chan);
	}
#endif

	return ret;
}

hal_spi_master_status_t sunxi_spi_xfer_slave(struct sunxi_spi *sspi, hal_spi_master_transfer_t *t)
{
	bool can_dma = sunxi_spi_can_dma(sspi, t->tx_len) || sunxi_spi_can_dma(sspi, t->rx_len);
	int poll_time = SUNXI_SPI_POLL_TIMEOUT;
	hal_spi_master_status_t ret = 0;

	sspi->slave_aborted = false;

	sunxi_spi_disable_irq(sspi, SUNXI_SPI_INT_CTL_TX_OVF_EN | SUNXI_SPI_INT_CTL_RX_OVF_EN);

	switch (sspi->mode_type) {
	case SINGLE_HALF_DUPLEX_RX:
		if (can_dma) {
			SPI_DBG(sspi, "slave xfer rx by dma %d\n", t->rx_len);
#if defined(CONFIG_DRIVERS_NDMA)
			/* NDMA requires FIFO trigger level 1 for SPI slave mode */
			sunxi_spi_set_fifo_trig_level_rx(sspi, 1);
#else
			if (sspi->para->hw_data->quirk_flag & DMA_FORCE_FIXED)
				sunxi_spi_set_fifo_trig_level_rx(sspi, 1);
#endif
			ret = sunxi_spi_dma_rx(sspi, t);
			if (ret < 0)
				goto out;
		} else {
			SPI_DBG(sspi, "slave xfer rx by cpu %d\n",t->rx_len);
			sunxi_spi_set_fifo_trig_level_rx(sspi, t->rx_len - 1);
			sunxi_spi_clr_irq_pending(sspi, SUNXI_SPI_INT_STA_RX_RDY);
			sunxi_spi_enable_irq(sspi, SUNXI_SPI_INT_CTL_RX_RDY_EN);
			goto wait;
		}
		break;
	case SINGLE_HALF_DUPLEX_TX:
		if (can_dma) {
			SPI_DBG(sspi, "slave xfer tx by dma %d\n", t->tx_len);
			ret = sunxi_spi_dma_tx(sspi, t);
			if (ret < 0)
				goto out;
			/* Waiting for DMA fill data into fifo */
			while (!sunxi_spi_get_txfifo_cnt(sspi) && poll_time--)
				;
			if (poll_time <= 0) {
				SPI_ERR(sspi, "timeout for waiting fill data into fifo\n");
				ret = HAL_SPI_MASTER_ERROR_TIMEOUT;
				goto out;
			}
		} else {
			SPI_DBG(sspi, "slave xfer tx by cpu %d\n", t->tx_len);
			ret = sunxi_spi_cpu_tx(sspi, t);
			if (ret < 0)
				goto out;
		}
		sunxi_spi_clr_irq_pending(sspi, SUNXI_SPI_INT_STA_TX_EMP);
		sunxi_spi_enable_irq(sspi, SUNXI_SPI_INT_CTL_TX_EMP_EN);
		break;
	default:
		SPI_ERR(sspi, "unknown slave transfer mode type %d\n", sspi->mode_type);
		ret = HAL_SPI_MASTER_INVALID_PARAMETER;
		goto out;
	}

wait:
	if (hal_sem_wait(sspi->done) || sspi->slave_aborted) {
		SPI_WARN(sspi, "slave xfer aborted\n");
		sspi->result = SPI_XFER_FAILED;
		ret = HAL_SPI_MASTER_ERROR;
		goto out;
	}

out:
	if (sspi->result < 0) {
		SPI_ERR(sspi, "slave transfer failed %d\n", sspi->result);
		ret = HAL_SPI_MASTER_ERROR;
	} else if (ret >= 0) {
		switch (sspi->mode_type) {
		case SINGLE_HALF_DUPLEX_RX:
		case DUAL_HALF_DUPLEX_RX:
		case QUAD_HALF_DUPLEX_RX:
		case SINGLE_FULL_DUPLEX_TX_RX:
			if (!can_dma)
				ret = sunxi_spi_cpu_rx(sspi, t);
			break;
		default:
			break;
		}
	}

#ifdef CONFIG_DRIVERS_DMA
	if (can_dma) {
		hal_dma_stop(sspi->dma_rx.chan);
		hal_dma_stop(sspi->dma_tx.chan);
		hal_dma_chan_desc_free(sspi->dma_rx.chan);
		hal_dma_chan_desc_free(sspi->dma_tx.chan);
	}
#endif

	return ret;
}

static void sunxi_spi_bus_handler(struct sunxi_spi *sspi)
{
	u32 status = 0, enable = 0, irq = 0;
	bool compelte = false;

	enable = sunxi_spi_qry_irq_enable(sspi);
	status = sunxi_spi_qry_irq_pending(sspi);
	sunxi_spi_clr_irq_pending(sspi, status);
	SPI_DBG(sspi, "spi irq handler enable(%"PRIx32") status(%"PRIx32")\n", enable, status);

	if ((enable & SUNXI_SPI_INT_CTL_SS_EN) && (status & SUNXI_SPI_INT_STA_SSI)) {
		SPI_DBG(sspi, "irq bus cs invalid detect\n");
		irq |= SUNXI_SPI_INT_CTL_SS_EN;
		sspi->result = SPI_XFER_FAILED;
		compelte = true;
	}
	if ((enable & SUNXI_SPI_INT_CTL_TC_EN) && (status & SUNXI_SPI_INT_STA_TC)) {
		SPI_DBG(sspi, "irq bus tc comes\n");
		irq |= SUNXI_SPI_INT_CTL_TC_EN;
		compelte = true;
	}
	if ((enable & SUNXI_SPI_INT_CTL_TX_UDR_EN) && (status & SUNXI_SPI_INT_STA_TX_UDR)) {
		SPI_ERR(sspi, "irq bus txfifo underrun\n");
		irq |= SUNXI_SPI_INT_CTL_TX_UDR_EN;
		sspi->result = SPI_XFER_FAILED;
		compelte = true;
	}
	if ((enable & SUNXI_SPI_INT_CTL_TX_OVF_EN) && (status & SUNXI_SPI_INT_STA_TX_OVF)) {
		SPI_ERR(sspi, "irq bus txfifo overflow\n");
		irq |= SUNXI_SPI_INT_CTL_TX_OVF_EN;
		sunxi_spi_reset_txfifo(sspi);
		sspi->result = SPI_XFER_FAILED;
		compelte = true;
	}
	if ((enable & SUNXI_SPI_INT_CTL_RX_UDR_EN) && (status & SUNXI_SPI_INT_STA_RX_UDR)) {
		SPI_ERR(sspi, "irq bus rxfifo underrun\n");
		irq |= SUNXI_SPI_INT_CTL_RX_UDR_EN;
		sspi->result = SPI_XFER_FAILED;
		compelte = true;
	}
	if ((enable & SUNXI_SPI_INT_CTL_RX_OVF_EN) && (status & SUNXI_SPI_INT_STA_RX_OVF)) {
		SPI_ERR(sspi, "irq bus rxfifo overflow\n");
		irq |= SUNXI_SPI_INT_CTL_RX_OVF_EN;
		sunxi_spi_reset_rxfifo(sspi);
		sspi->result = SPI_XFER_FAILED;
		compelte = true;
	}
	if ((enable & SUNXI_SPI_INT_CTL_TX_FUL_EN) && (status & SUNXI_SPI_INT_STA_TX_FULL)) {
		SPI_DBG(sspi, "irq bus txfifo full\n");
		irq |= SUNXI_SPI_INT_CTL_TX_FUL_EN;
	}
	if ((enable & SUNXI_SPI_INT_CTL_TX_EMP_EN) && (status & SUNXI_SPI_INT_STA_TX_EMP)) {
		SPI_DBG(sspi, "irq bus txfifo empty\n");
		irq |= SUNXI_SPI_INT_CTL_TX_EMP_EN;
		compelte = true;
	}
	if ((enable & SUNXI_SPI_INT_CTL_TX_ERQ_EN) && (status & SUNXI_SPI_INT_STA_TX_RDY)) {
		SPI_DBG(sspi, "irq bus txfifo ready\n");
		irq |= SUNXI_SPI_INT_CTL_TX_ERQ_EN;
	}
	if ((enable & SUNXI_SPI_INT_CTL_RX_FUL_EN) && (status & SUNXI_SPI_INT_STA_RX_FULL)) {
		SPI_DBG(sspi, "irq bus rxfifo full\n");
		irq |= SUNXI_SPI_INT_CTL_RX_FUL_EN;
	}
	if ((enable & SUNXI_SPI_INT_CTL_RX_EMP_EN) && (status & SUNXI_SPI_INT_STA_RX_EMP)) {
		SPI_DBG(sspi, "irq bus rxfifo empty\n");
		irq |= SUNXI_SPI_INT_CTL_RX_EMP_EN;
	}
	if ((enable & SUNXI_SPI_INT_CTL_RX_RDY_EN) && (status & SUNXI_SPI_INT_STA_RX_RDY)) {
		SPI_DBG(sspi, "irq bus rxfifo ready\n");
		irq |= SUNXI_SPI_INT_CTL_RX_RDY_EN;
		compelte = true;
	}

	sunxi_spi_disable_irq(sspi, irq);
	if (compelte)
		hal_sem_post(sspi->done);
}

/* wake up the sleep thread, and give the result code */
static hal_irqreturn_t sunxi_spi_handler(void *ptr)
{
	struct sunxi_spi *sspi = (struct sunxi_spi *)ptr;

	switch (sspi->bus_mode) {
	case HAL_SPI_BUS_MASTER:
	case HAL_SPI_BUS_FLASH:
	case HAL_SPI_BUS_SLAVE:
		sunxi_spi_bus_handler(sspi);
		break;
	case HAL_SPI_BUS_BIT:
		sunxi_spi_bit_handler(sspi);
		break;
	default:
		SPI_ERR(sspi, "irq bus mode %d unsupport\n", sspi->bus_mode);
	}

	return 0;
}

static hal_spi_master_status_t sunxi_spi_clk_init(struct sunxi_spi *sspi, u32 mod_clk)
{
	unsigned long rate;
	struct sunxi_spi_params_t *para = sspi->para;
	int rate_pll = 0, rate_hosc = 0;
	hal_clk_status_t ret_clk;
	hal_clk_t pclk_pll, pclk_hosc;
	hal_spi_master_status_t ret_spi = 0;

	sspi->reset = hal_reset_control_get(para->reset_type, para->reset_id);
	hal_reset_control_deassert(sspi->reset);

	sspi->mclk = hal_clock_get(para->mclk_type, para->mclk_id);
	sspi->bus_clk = hal_clock_get(para->bus_type, para->bus_id);
	pclk_pll = hal_clock_get(para->pclk_pll_type, para->pclk_pll_id);
	pclk_hosc = hal_clock_get(para->pclk_hosc_type, para->pclk_hosc_id);

	SPI_DBG(sspi, "get pclk_pll %d\n", hal_clk_get_rate(pclk_pll));
	SPI_DBG(sspi, "get pclk_hosc %d\n", hal_clk_get_rate(pclk_hosc));
	SPI_DBG(sspi, "get mod rate %d\n", mod_clk);

	if (hal_clk_get_rate(pclk_pll) >= mod_clk) {
		if (!hal_clk_set_parent(sspi->mclk, pclk_pll))
			rate_pll = hal_clk_round_rate(sspi->mclk, mod_clk);
	}
	if (hal_clk_get_rate(pclk_hosc) >= mod_clk) {
		if (!hal_clk_set_parent(sspi->mclk, pclk_hosc))
			rate_hosc = hal_clk_round_rate(sspi->mclk, mod_clk);
	}

	if (abs(rate_pll - mod_clk) < abs(rate_hosc - mod_clk)) {
		sspi->pclk = pclk_pll;
		SPI_DBG(sspi, "choose pll clk mod rate %d\n", rate_pll);
	} else {
		sspi->pclk = pclk_hosc;
		SPI_DBG(sspi, "choose hosc clk mod rate %d\n", rate_hosc);
	}

	ret_clk = hal_clk_set_parent(sspi->mclk, sspi->pclk);
	if (ret_clk) {
		SPI_ERR(sspi, "failed set mclk parent to pclk %d\n", ret_clk);
		ret_spi = HAL_SPI_MASTER_ERROR;
		goto out;
	}

	rate = hal_clk_round_rate(sspi->mclk, mod_clk);
	ret_clk = hal_clk_set_rate(sspi->mclk, rate);
	if (ret_clk) {
		SPI_ERR(sspi, "failed set mclk %lu rate %d\n", rate, ret_clk);
		ret_spi = HAL_SPI_MASTER_ERROR;
		goto out;
	}

	sspi->bus_freq = rate;

	ret_clk = hal_clock_enable(sspi->bus_clk);
	if (ret_clk) {
		SPI_ERR(sspi, "failed to enable bus_clk %d\n", ret_clk);
		ret_spi = HAL_SPI_MASTER_ERROR;
		goto out;
	}

	ret_clk = hal_clock_enable(sspi->mclk);
	if (ret_clk) {
		SPI_ERR(sspi, "failed to enable mclk %d\n", ret_clk);
		ret_spi = HAL_SPI_MASTER_ERROR;
		goto out;
	}

	SPI_INFO(sspi, "init clock rate %lu success\n", rate);

out:
	return ret_spi;
}

static hal_spi_master_status_t sunxi_spi_clk_exit(struct sunxi_spi *sspi)
{
	hal_clock_disable(sspi->bus_clk);
	hal_clock_disable(sspi->mclk);

	hal_clock_put(sspi->bus_clk);
	hal_clock_put(sspi->mclk);

	hal_reset_control_assert(sspi->reset);
	hal_reset_control_put(sspi->reset);

	return HAL_SPI_MASTER_OK;
}

static hal_spi_master_status_t sunxi_spi_pinctrl_init(struct sunxi_spi *sspi)
{
#ifdef CONFIG_DRIVER_SYSCONFIG
	char spi_name[16];
	user_gpio_set_t gpio_cfg[SPI_MAX_GPIO_NUM];
#endif
	gpio_pin_t spi_pin[SPI_MAX_GPIO_NUM];
	gpio_muxsel_t spi_muxsel[SPI_MAX_GPIO_NUM];
	gpio_driving_level_t spi_drv_level[SPI_MAX_GPIO_NUM];
	struct sunxi_spi_params_t *para = sspi->para;
	int use_syscfg = false;
	int count, i;
	hal_spi_master_status_t ret = 0;

	memset(spi_pin, 0, sizeof(spi_pin));
	memset(spi_muxsel, 0, sizeof(spi_muxsel));
	memset(spi_drv_level, 0, sizeof(spi_drv_level));

#ifdef CONFIG_DRIVER_SYSCONFIG
	memset(spi_name, 0, sizeof(spi_name));
	memset(gpio_cfg, 0, sizeof(gpio_cfg));
	sprintf(spi_name, "spi%d", sspi->bus_num);
	count = hal_cfg_get_gpiosec_keycount(spi_name);
	if (count >= SPI_MIN_GPIO_NUM) {
		SPI_INFO(sspi, "use pinctrl in sys_config\n");
		hal_cfg_get_gpiosec_data(spi_name, gpio_cfg, count);
		for (i = 0; i < count; i++) {
			spi_pin[i] = (gpio_cfg[i].port - 1) * 32 + gpio_cfg[i].port_num;
			spi_muxsel[i] = gpio_cfg[i].mul_sel;
			spi_drv_level[i] = gpio_cfg[i].drv_level;
		}
		use_syscfg = true;
		goto pin_setting;
	} else {
		SPI_ERR(sspi, "count %d not support in sys_config\n", count);
		/* go fallthrough, use platform header config */
	}
#endif

	spi_pin[0] = para->gpio_clk;
	spi_pin[1] = para->gpio_mosi;
	spi_pin[2] = para->gpio_cs0;
	spi_pin[3] = para->gpio_miso;
	spi_pin[4] = para->gpio_wp;
	spi_pin[5] = para->gpio_hold;
	count = para->gpio_num;
	for (i = 0; i < count; i++) {
		spi_muxsel[i] = para->mux;
		spi_drv_level[i] = para->driv_level;
	}

	if (count >= SPI_MIN_GPIO_NUM) {
		SPI_INFO(sspi, "use pinctrl in platform header\n");
		goto pin_setting;
	} else {
		SPI_ERR(sspi, "count %d not support in platform header\n", count);
		return HAL_SPI_MASTER_INVALID_PARAMETER;
	}

pin_setting:
	for (i = 0; i < count; i++) {
		ret = hal_gpio_pinmux_set_function(spi_pin[i], spi_muxsel[i]);
		if (ret) {
			SPI_ERR(sspi, "PIN%u set function failed! return %d\n", spi_pin[i], ret);
			ret = HAL_SPI_MASTER_ERROR;
			goto exit;
		}

		ret = hal_gpio_set_driving_level(spi_pin[i], spi_drv_level[i]);
		if (ret) {
			SPI_ERR(sspi, "PIN%u set driving level failed! return %d\n", spi_pin[i], ret);
			ret = HAL_SPI_MASTER_ERROR;
			goto exit;
		}

		if (use_syscfg) {
#ifdef CONFIG_DRIVER_SYSCONFIG
			if (gpio_cfg[i].pull)
				ret = hal_gpio_set_pull(spi_pin[i], gpio_cfg[i].pull);
#endif
		} else {
			if (i == 2 || i == 4 || i == 5) /* cs/wp/hold */
				ret = hal_gpio_set_pull(spi_pin[i], GPIO_PULL_UP);
			else
				ret = hal_gpio_set_pull(spi_pin[i], GPIO_PULL_DOWN_DISABLED);
		}
	}

exit:
	return ret;
}

static hal_spi_master_status_t sunxi_spi_request_dma(struct sunxi_spi *sspi)
{
#ifdef CONFIG_DRIVERS_DMA
	hal_dma_chan_status_t ret_dma = HAL_DMA_CHAN_STATUS_FREE;
	hal_spi_master_status_t ret_spi = HAL_SPI_MASTER_OK;

#if defined(CONFIG_ARCH_SUN55IW3)
	/* For SUN55IW3 platform, R_SPI default select DSP_DMA port.
	 * If need use R_SPI under SYS_DMA, pls. change select port.
	 * Other SPI port can only use SYS_DMA, no need to select.
	 */
	if (sspi->bus_num == 3) {
		sspi->dma_sel_base = sspi->para->hw_data->dma_sel_addr + sspi->para->hw_data->dma_sel_offset;
		/* R_SPI DMA SEL : 0-DSP_DMA(default) 1-SYS_DMA */
#if defined(CONFIG_ARCH_RISCV)
	writel(readl(sspi->dma_sel_base) | (1 << sspi->para->hw_data->dma_sel_bit), sspi->dma_sel_base);
#elif defined(CONFIG_ARCH_DSP)
	writel(readl(sspi->dma_sel_base) & ~(1 << sspi->para->hw_data->dma_sel_bit), sspi->dma_sel_base);
#endif
	}
#endif

	if (sspi->para->drq_tx && sspi->para->drq_rx) {
		ret_dma = hal_dma_chan_request(&sspi->dma_tx.chan);
		if (ret_dma == HAL_DMA_CHAN_STATUS_BUSY) {
			SPI_ERR(sspi, "failed to request dma tx channel\n");
			ret_spi = HAL_SPI_MASTER_ERROR;
			goto exit;
		}

		ret_dma = hal_dma_chan_request(&sspi->dma_rx.chan);
		if (ret_dma == HAL_DMA_CHAN_STATUS_BUSY) {
			SPI_ERR(sspi, "failed to request dma rx channel\n");
			ret_spi = HAL_SPI_MASTER_ERROR;
			goto exit_dma_rx;
		}

		SPI_INFO(sspi, "request dma channel tx(%d) and rx(%d)\n",
					sspi->dma_tx.chan->chan_count, sspi->dma_rx.chan->chan_count);
	} else {
		SPI_ERR(sspi, "dma drq rx_%d tx_%d error\n", sspi->para->drq_tx, sspi->para->drq_rx);
	}

	return ret_spi;

exit_dma_rx:
	hal_dma_chan_free(sspi->dma_tx.chan);
exit:
	return ret_spi;

#else
	return HAL_SPI_MASTER_ERROR;
#endif
}

static hal_spi_master_status_t sunxi_spi_release_dma(struct sunxi_spi *sspi)
{
	hal_spi_master_status_t ret = 0;
	if (!sspi->use_dma)
		goto exit;

#ifdef CONFIG_DRIVERS_DMA
	hal_dma_status_t ret_dma;

	ret_dma = hal_dma_stop(sspi->dma_tx.chan);
	if (ret_dma) {
		SPI_ERR(sspi, "failed stop dma tx %d\n", ret_dma);
		ret = HAL_SPI_MASTER_ERROR;
		goto exit;
	}

	ret_dma = hal_dma_stop(sspi->dma_rx.chan);
	if (ret_dma) {
		SPI_ERR(sspi, "failed stop dma rx %d\n", ret_dma);
		ret = HAL_SPI_MASTER_ERROR;
		goto exit;
	}

	ret_dma = hal_dma_chan_free(sspi->dma_tx.chan);
	if (ret_dma) {
		SPI_ERR(sspi, "failed free dma tx channel %d\n", ret_dma);
		ret = HAL_SPI_MASTER_ERROR;
		goto exit;
	}

	ret_dma = hal_dma_chan_free(sspi->dma_rx.chan);
	if (ret_dma) {
		SPI_ERR(sspi, "failed free dma rx channel %d\n", ret_dma);
		ret = HAL_SPI_MASTER_ERROR;
		goto exit;
	}
#endif

exit:
	return ret;
}

static hal_spi_master_status_t sunxi_spi_request_irq(struct sunxi_spi *sspi)
{
	char irqname[32];

	snprintf(irqname, 32, "sspi%d", sspi->bus_num);
	if (hal_request_irq(sspi->irq, sunxi_spi_handler, irqname, sspi) < 0)
		return HAL_SPI_MASTER_ERROR;
	hal_enable_irq(sspi->irq);

	return HAL_SPI_MASTER_OK;
}

static void sunxi_spi_release_irq(struct sunxi_spi *sspi)
{
	hal_disable_irq(sspi->irq);
	hal_free_irq(sspi->irq);
}

static hal_spi_master_status_t sunxi_spi_hw_init(struct sunxi_spi *sspi)
{
	hal_spi_master_status_t ret = 0;

	if (sspi->bus_freq < SUNXI_SPI_MIN_FREQUENCY || sspi->bus_freq > SUNXI_SPI_MAX_FREQUENCY) {
		sspi->bus_freq = SUNXI_SPI_MAX_FREQUENCY;
		SPI_ERR(sspi, "frequency no in range, use default value %d\n", sspi->bus_freq);
	}

	if (sunxi_spi_clk_init(sspi, sspi->bus_freq)) {
		SPI_ERR(sspi, "init clk rate %d failed\n", sspi->bus_freq);
		ret = HAL_SPI_MASTER_ERROR;
		goto exit;
	}

	if (sunxi_spi_pinctrl_init(sspi)) {
		SPI_ERR(sspi, "init pinctrl failed\n");
		ret = HAL_SPI_MASTER_ERROR;
		goto exit_clk;
	}

	sunxi_spi_soft_reset(sspi);

	switch (sspi->bus_mode) {
	case HAL_SPI_BUS_MASTER:
	case HAL_SPI_BUS_FLASH:
		sunxi_spi_enable_bus(sspi);
		sunxi_spi_set_master(sspi);
		sunxi_spi_set_dummy_type(sspi, false);
		sunxi_spi_ss_ctrl(sspi, false);
		sunxi_spi_enable_tp(sspi);
		sunxi_spi_ss_owner(sspi, sspi->cs_mode);
		sunxi_spi_delay_chain_init(sspi);
		sunxi_spi_set_delay_chain(sspi, sspi->bus_freq);
		break;
	case HAL_SPI_BUS_SLAVE:
		sunxi_spi_enable_bus(sspi);
		sunxi_spi_set_slave(sspi);
		sunxi_spi_disable_tp(sspi);
		sunxi_spi_delay_chain_init(sspi);
		sunxi_spi_set_delay_chain(sspi, sspi->bus_freq);
		break;
	case HAL_SPI_BUS_BIT:
		/* set SUNXI_SPI_GC_EN 0 to enter the SPI Bit-Aligned mode */
		sunxi_spi_disable_bus(sspi);
		sunxi_spi_bit_ss_owner(sspi, sspi->cs_mode);
		sunxi_spi_bit_sample_delay(sspi, sspi->bus_freq);
		break;
	default:
		SPI_ERR(sspi, "init bus mode %d unsupport\n", sspi->bus_mode);
		ret = HAL_SPI_MASTER_INVALID_PARAMETER;
		goto exit;
	}

	/* reset fifo */
	sunxi_spi_reset_fifo(sspi);
	sunxi_spi_set_fifo_trig_level_rx(sspi, sspi->rx_triglevel);
	sunxi_spi_set_fifo_trig_level_tx(sspi, sspi->tx_triglevel);

	return ret;

exit_clk:
	sunxi_spi_clk_exit(sspi);
exit:
	return ret;
}

static hal_spi_master_status_t sunxi_spi_hw_exit(struct sunxi_spi *sspi)
{
	switch (sspi->bus_mode) {
	case HAL_SPI_BUS_MASTER:
	case HAL_SPI_BUS_FLASH:
		sunxi_spi_disable_bus(sspi);
		sunxi_spi_disable_tp(sspi);
		break;
	case HAL_SPI_BUS_SLAVE:
		sunxi_spi_disable_bus(sspi);
		sunxi_spi_set_master(sspi);
		sunxi_spi_disable_tp(sspi);
		break;
	case HAL_SPI_BUS_BIT:
		break;
	default:
		SPI_ERR(sspi, "exit bus mode %d unsupport\n", sspi->bus_mode);
	}

	sunxi_spi_clk_exit(sspi);

	return HAL_SPI_MASTER_OK;
}

#ifdef CONFIG_COMPONENTS_PM
static int sunxi_spi_dev_suspend(struct pm_device *dev, suspend_mode_t mode)
{
	struct sunxi_spi *sspi = (struct sunxi_spi *)dev->data;

	hal_disable_irq(sspi->irq);
	sunxi_spi_hw_exit(sspi);

	SPI_INFO(sspi, "suspend success\n");

	return 0;
}

static int sunxi_spi_dev_resume(struct pm_device *dev, suspend_mode_t mode)
{
	struct sunxi_spi *sspi = (struct sunxi_spi *)dev->data;

	sunxi_spi_hw_init(sspi);
	hal_enable_irq(sspi->irq);

	SPI_INFO(sspi, "resume success\n");

	return 0;
}

static struct pm_devops spi_dev_devops = {
	.suspend = sunxi_spi_dev_suspend,
	.resume = sunxi_spi_dev_resume,
};
#endif

hal_spi_master_status_t hal_spi_init(int port, hal_spi_master_config_t *cfg)
{
	struct sunxi_spi *sspi = sunxi_get_spi(port);
	hal_spi_master_status_t ret;
#ifdef CONFIG_COMPONENTS_PM
	char *devicename;
	char *wlname;
#endif

	if (!sspi)
		return HAL_SPI_MASTER_ERROR_PORT;

	if (!cfg)
		return HAL_SPI_MASTER_INVALID_PARAMETER;

	if (sspi->used != HAL_SPI_MASTER_IDLE) {
		SPI_ERR(sspi, "port %d is using, cannot init\n", port);
		return HAL_SPI_MASTER_ERROR_BUSY;
	}

#ifdef SUNXI_SPI_SIP_PARAMS
	if (cfg->sip)
		sspi->para = &g_sunxi_spi_params_sip[port];
	else
#endif
		sspi->para = &g_sunxi_spi_params[port];

	if (cfg->bus_mode & sspi->para->hw_data->hw_bus_mode) {
		switch (cfg->bus_mode) {
		case HAL_SPI_BUS_FLASH:
			if (cfg->cs_mode != HAL_SPI_CS_SOFT) {
				cfg->cs_mode = HAL_SPI_CS_SOFT;
				SPI_WARN(sspi, "bus in flash mode, cs force use software control\n");
			}
			break;
		default:
			break;
		}
	} else {
		SPI_ERR(sspi, "unsupport hw bus mode %#x\n", cfg->bus_mode);
		return HAL_SPI_MASTER_INVALID_PARAMETER;
	}

	sspi->base_addr = sspi->para->reg_base;
	sspi->irq = sspi->para->irq_num;
	sspi->bus_num = port;
	sspi->bus_mode = cfg->bus_mode;
	sspi->bus_freq = cfg->clock_frequency;
	sspi->cs_mode = cfg->cs_mode;
	sspi->spi_mode = cfg->mode;
	sspi->spi_cs = cfg->chipselect;
	sspi->mode_type = MODE_TYPE_NULL;
	sspi->xfer_setup = false;
	sspi->rx_triglevel = sspi->para->hw_data->rx_fifosize / 2;
	sspi->tx_triglevel = sspi->para->hw_data->tx_fifosize / 2;
	sunxi_spi_resource_get_calibrate(sspi, cfg);

	ret = sunxi_spi_request_dma(sspi);
	if (ret == HAL_SPI_MASTER_OK) {
		sspi->use_dma = true;
		sspi->align_dma_tx_buf = hal_malloc_coherent(ALIGN_DMA_BUF_SIZE);
		if (!sspi->align_dma_tx_buf) {
			SPI_ERR(sspi, "alloc tx_dma coherent %d failed\n", ALIGN_DMA_BUF_SIZE);
			ret = HAL_SPI_MASTER_ERROR_NOMEM;
			goto exit_dma;
		}
		sspi->align_dma_rx_buf = hal_malloc_coherent(ALIGN_DMA_BUF_SIZE);
		if (!sspi->align_dma_rx_buf) {
			SPI_ERR(sspi, "alloc rx_dma coherent %d failed\n", ALIGN_DMA_BUF_SIZE);
			ret = HAL_SPI_MASTER_ERROR_NOMEM;
			goto exit_dma_tx_buf;
		}
	} else {
		SPI_ERR(sspi, "dma channel request failed\n");
		sspi->use_dma = false;
	}

	ret = sunxi_spi_request_irq(sspi);
	if (ret < 0) {
		SPI_ERR(sspi, "cannot request irq %d\n", ret);
		ret = HAL_SPI_MASTER_ERROR;
		goto exit_dma_rx_buf;
	}

	ret = sunxi_spi_hw_init(sspi);
	if (ret < 0) {
		SPI_ERR(sspi, "hw init failed %d\n", ret);
		ret = HAL_SPI_MASTER_ERROR;
		goto exit_irq;
	}

	sspi->done = hal_sem_create(0);
	if (!sspi->done) {
		SPI_ERR(sspi, "create done failed\n");
		ret = HAL_SPI_MASTER_ERROR;
		goto exit_hw;
	}

	sspi->mutex = hal_mutex_create();
	if (!sspi->mutex) {
		SPI_ERR(sspi, "create mutex failed\n");
		ret = HAL_SPI_MASTER_ERROR;
		goto exit_sem;
	}

#ifdef CONFIG_COMPONENTS_PM
	wlname = hal_malloc(32);
	snprintf(wlname, 32, "sspi%d_wakelock", port);
	sspi->wl.name = wlname;
	sspi->wl.ref = 0;

	devicename = hal_malloc(32);
	snprintf(devicename, 32, "sspi%d_dev", port);
	sspi->pm.name = devicename;
	sspi->pm.ops = &spi_dev_devops;
	sspi->pm.data = sspi;

	pm_devops_register(&sspi->pm);
#endif

	sspi->used = HAL_SPI_MASTER_USING;

	return HAL_SPI_MASTER_OK;

exit_sem:
	hal_sem_delete(sspi->done);
exit_hw:
	sunxi_spi_hw_exit(sspi);
exit_irq:
	sunxi_spi_release_irq(sspi);
exit_dma_rx_buf:
	hal_free_coherent(sspi->align_dma_rx_buf);
exit_dma_tx_buf:
	hal_free_coherent(sspi->align_dma_tx_buf);
exit_dma:
	sunxi_spi_release_dma(sspi);
	return ret;
}

hal_spi_master_status_t hal_spi_deinit(int port)
{
	struct sunxi_spi *sspi = sunxi_get_spi(port);

	if (!sspi)
		return HAL_SPI_MASTER_ERROR_PORT;

	if (sspi->used != HAL_SPI_MASTER_USING) {
		SPI_ERR(sspi, "port %d is un-used, cannot deinit\n", port);
		return HAL_SPI_MASTER_ERROR_BUSY;
	}

#ifdef CONFIG_COMPONENTS_PM
	pm_devops_unregister(&sspi->pm);
	hal_free((void *)sspi->wl.name);
	hal_free((void *)sspi->pm.name);
#endif

	hal_mutex_delete(sspi->mutex);
	hal_sem_delete(sspi->done);
	sunxi_spi_hw_exit(sspi);
	sunxi_spi_release_irq(sspi);
	hal_free_coherent(sspi->align_dma_tx_buf);
	hal_free_coherent(sspi->align_dma_rx_buf);
	sunxi_spi_release_dma(sspi);

	sspi->used = HAL_SPI_MASTER_IDLE;

	return HAL_SPI_MASTER_OK;
}

static hal_spi_master_status_t hal_spi_xfer_one(struct sunxi_spi *sspi, hal_spi_master_transfer_t *t)
{
	hal_spi_master_status_t ret = 0;

	if ((!t->tx_buf && !t->rx_buf) || (!t->tx_len && !t->rx_len)) {
		SPI_ERR(sspi, "get tx/rx buffer or tx/rx len failed\n");
		return HAL_SPI_MASTER_INVALID_PARAMETER;
	}

	SPI_DBG(sspi, "tl=%u rl=%u, tsl=%u\n", t->tx_len, t->rx_len, t->tx_single_len);

	ret = sunxi_spi_xfer_setup(sspi, t);
	if (ret < 0) {
		SPI_ERR(sspi, "failed to setup sspi xfer %d\n", ret);
		return ret;
	}

	switch (sspi->bus_mode) {
	case HAL_SPI_BUS_BIT:
		sunxi_spi_bit_disable_irq(sspi);
		sunxi_spi_bit_clr_irq_pending(sspi);
		sunxi_spi_bit_enable_irq(sspi);
		break;
	case HAL_SPI_BUS_SLAVE:
		sunxi_spi_soft_reset(sspi);
		__attribute__((fallthrough));
	default:
		if (sunxi_spi_get_rxfifo_cnt(sspi))
			sunxi_spi_reset_rxfifo(sspi);
		if (sunxi_spi_get_txfifo_cnt(sspi))
			sunxi_spi_reset_txfifo(sspi);
		sunxi_spi_set_fifo_trig_level_rx(sspi, sspi->rx_triglevel);
		sunxi_spi_set_fifo_trig_level_tx(sspi, sspi->tx_triglevel);

		sunxi_spi_disable_irq(sspi, SUNXI_SPI_INT_CTL_MASK);
		sunxi_spi_clr_irq_pending(sspi, SUNXI_SPI_INT_STA_MASK);
		sunxi_spi_enable_irq(sspi, SUNXI_SPI_INT_CTL_ERR);
		sunxi_spi_disable_dma_irq(sspi, SUNXI_SPI_FIFO_CTL_DRQ_EN);
	}

	ret = sunxi_spi_mode_check(sspi, t);
	if (ret < 0) {
		SPI_ERR(sspi, "mode check failed %d\n", ret);
		return ret;
	}

	sspi->transfer = t;
	sspi->result = SPI_XFER_READY;
	hal_sem_clear(sspi->done);

#ifdef SPI_DATA_LEVEL
	sunxi_spi_dump_data(sspi, t->tx_buf, t->tx_len);
#endif
#ifdef SPI_DUMPREG_LEVEL
	sunxi_spi_dump_reg(sspi, 0, 0x50);
#endif

	switch (sspi->bus_mode) {
	case HAL_SPI_BUS_BIT:
		ret = sunxi_spi_xfer_bit(sspi, t);
		break;
	default:
		if (sunxi_spi_is_slave(sspi))
			ret = sunxi_spi_xfer_slave(sspi, t);
		else
			ret = sunxi_spi_xfer_master(sspi, t);
	}

#ifdef SPI_DUMPREG_LEVEL
	sunxi_spi_dump_reg(sspi, 0, 0x50);
#else
	if (ret < 0)
		sunxi_spi_dump_reg(sspi, 0, 0x50);
#endif
#ifdef SPI_DATA_LEVEL
	sunxi_spi_dump_data(sspi, t->rx_buf, t->rx_len);
#endif

	return ret;
}

hal_spi_master_status_t hal_spi_xfer(int port, hal_spi_master_transfer_t *t, int num)
{
	hal_spi_master_status_t ret = 0;;
	struct sunxi_spi *sspi = sunxi_get_spi(port);
	int i;

	if (!sspi)
		return HAL_SPI_MASTER_ERROR_PORT;

	if (sspi->used != HAL_SPI_MASTER_USING)
		return HAL_SPI_MASTER_ERROR;

	if (!t || !num) {
		SPI_ERR(sspi, "xfer argument error\n");
		return HAL_SPI_MASTER_INVALID_PARAMETER;
	}

	hal_mutex_lock(sspi->mutex);

#ifdef CONFIG_COMPONENTS_PM
	pm_wakelocks_acquire(&sspi->wl, PM_WL_TYPE_WAIT_INC, OS_WAIT_FOREVER);
#endif

	sunxi_spi_set_cs(sspi, false);

	for (i = 0; i < num; i++) {
		ret = hal_spi_xfer_one(sspi, &t[i]);
		if (ret < 0) {
			SPI_ERR(sspi, "xfer transfer index %d failed %d\n", i, ret);
			sunxi_spi_reset_fifo(sspi);
			sunxi_spi_soft_reset(sspi);
		}
	}

	sunxi_spi_set_cs(sspi, true);

#ifdef CONFIG_COMPONENTS_PM
	pm_wakelocks_release(&sspi->wl);
#endif

	hal_mutex_unlock(sspi->mutex);

	return ret;
}

hal_spi_master_status_t hal_spi_write(int port, const void *buf, u32 size)
{
	struct sunxi_spi *sspi = sunxi_get_spi(port);
	hal_spi_master_transfer_t tr = {
		.tx_buf = (u8 *)buf,
		.tx_len = size,
		.tx_single_len = size,
		.tx_nbits = SPI_NBITS_SINGLE,
	};

	if (!sspi)
		return HAL_SPI_MASTER_ERROR_PORT;

	if (sspi->used != HAL_SPI_MASTER_USING)
		return HAL_SPI_MASTER_ERROR;

	return hal_spi_xfer(port, &tr, 1);
}

hal_spi_master_status_t hal_spi_read(int port, void *buf, u32 size)
{
	struct sunxi_spi *sspi = sunxi_get_spi(port);
	hal_spi_master_transfer_t tr = {
		.rx_buf = (u8 *)buf,
		.rx_len = size,
		.tx_single_len = size,
		.rx_nbits = SPI_NBITS_SINGLE,
	};

	if (!sspi)
		return HAL_SPI_MASTER_ERROR_PORT;

	if (sspi->used != HAL_SPI_MASTER_USING)
		return HAL_SPI_MASTER_ERROR;

	return hal_spi_xfer(port, &tr, 1);
}

hal_spi_master_status_t hal_spi_write_then_read(int port, void *tbuf, u32 tlen, void *rbuf, u32 rlen)
{
    struct sunxi_spi *sspi = sunxi_get_spi(port);
	hal_spi_master_transfer_t tr[2] = {
        {
            .tx_buf = (u8 *)tbuf,
            .tx_len = tlen,
            .tx_single_len = tlen,
            .tx_nbits = SPI_NBITS_SINGLE,
        },
        {
            .rx_buf = (u8 *)rbuf,
            .rx_len = rlen,
            .tx_single_len = rlen,
            .rx_nbits = SPI_NBITS_SINGLE,
        },
	};

	if (!sspi)
		return HAL_SPI_MASTER_ERROR_PORT;

	if (sspi->used != HAL_SPI_MASTER_USING)
		return HAL_SPI_MASTER_ERROR;

	return hal_spi_xfer(port, tr, 2);
}

hal_spi_master_status_t hal_spi_slave_abort(int port)
{
	struct sunxi_spi *sspi = sunxi_get_spi(port);

	if (!sspi)
		return HAL_SPI_MASTER_ERROR_PORT;

	sspi->slave_aborted = true;
	hal_sem_post(sspi->done);

	return HAL_SPI_MASTER_OK;
}

#ifdef CONFIG_DRIVERS_SPI_PANIC_TRANSFER
static hal_spi_master_status_t sunxi_spi_xfer_atomic(struct sunxi_spi *sspi, hal_spi_master_transfer_t *t)
{
	hal_spi_master_status_t ret = 0;
	u32 status = 0;
	int poll_time = SUNXI_SPI_POLL_TIMEOUT;

	sunxi_spi_start_xfer(sspi);

	switch (sspi->mode_type) {
	case SINGLE_HALF_DUPLEX_RX:
	case DUAL_HALF_DUPLEX_RX:
	case QUAD_HALF_DUPLEX_RX:
		SPI_DBG(sspi, "atomic xfer rx by cpu %d\n", t->rx_len);
		ret = sunxi_spi_cpu_rx(sspi, t);
		if (ret < 0)
			goto out;
		break;
	case SINGLE_HALF_DUPLEX_TX:
	case DUAL_HALF_DUPLEX_TX:
	case QUAD_HALF_DUPLEX_TX:
		SPI_DBG(sspi, "atomic xfer tx by cpu %d\n", t->tx_len);
		ret = sunxi_spi_cpu_tx(sspi, t);
		if (ret < 0)
			goto out;
		break;
	case SINGLE_FULL_DUPLEX_TX_RX:
		SPI_DBG(sspi, "atomic xfer rx & tx by cpu %d\n", t->tx_len);
		ret = sunxi_spi_cpu_tx_rx(sspi, t);
		if (ret < 0)
			goto out;
		break;
	case FULL_DUPLEX_TX_RX:
		SPI_DBG(sspi, "atomic xfer tx %d then rx %d by cpu\n", t->tx_len, t->rx_len);
		ret = sunxi_spi_cpu_tx(sspi, t);
		if (ret < 0)
			goto out;
		ret = sunxi_spi_cpu_rx(sspi, t);
		if (ret < 0)
			goto out;
		break;
	default:
		SPI_ERR(sspi, "unknown atomic transfer mode type %d\n", sspi->mode_type);
		ret = HAL_SPI_MASTER_INVALID_PARAMETER;
		goto out;
	}

	while (--poll_time) {
		status = sunxi_spi_qry_irq_pending(sspi);
		sunxi_spi_clr_irq_pending(sspi, status);
		SPI_DBG(sspi, "spi irq handler status(%"PRIx32")\n", status);
		if (status & SUNXI_SPI_INT_STA_TC) {
			SPI_DBG(sspi, "xfer atomic IRQ TC comes\n");
			break;
		} else if (status & SUNXI_SPI_INT_STA_ERR) {
			SPI_ERR(sspi, "xfer atomic IRQ status error %#x\n", status);
			sunxi_spi_soft_reset(sspi);
			sspi->result = SPI_XFER_FAILED;
			break;
		}
	}

	if (poll_time <= 0) {
		SPI_ERR(sspi, "xfer atomic wait for irq timeout!\n");
		ret = HAL_SPI_MASTER_ERROR_TIMEOUT;
		goto out;
	} else if (sspi->result < 0) {
		SPI_ERR(sspi, "xfer atomic failed %d\n", sspi->result);
		ret = HAL_SPI_MASTER_ERROR;
		goto out;
	}

out:
	return ret;
}

static hal_spi_master_status_t hal_spi_xfer_one_atomic(struct sunxi_spi *sspi, hal_spi_master_transfer_t *t)
{
	hal_spi_master_status_t ret = 0;

	if ((!t->tx_buf && !t->rx_buf) || (!t->tx_len && !t->rx_len)) {
		SPI_ERR(sspi, "get tx/rx buffer or tx/rx len failed\n");
		return HAL_SPI_MASTER_INVALID_PARAMETER;
	}

	SPI_DBG(sspi, "tl=%lu rl=%lu, tsl=%lu\n", t->tx_len, t->rx_len, t->tx_single_len);

	ret = sunxi_spi_xfer_setup(sspi, t);
	if (ret < 0) {
		SPI_ERR(sspi, "failed to setup sspi xfer %d\n", ret);
		return ret;
	}

	sunxi_spi_reset_fifo(sspi);
	sunxi_spi_set_fifo_trig_level_rx(sspi, sspi->rx_triglevel);
	sunxi_spi_set_fifo_trig_level_tx(sspi, sspi->tx_triglevel);

	sunxi_spi_disable_dma_irq(sspi, SUNXI_SPI_FIFO_CTL_DRQ_EN);
	sunxi_spi_disable_irq(sspi, SUNXI_SPI_INT_CTL_MASK);
	sunxi_spi_clr_irq_pending(sspi, SUNXI_SPI_INT_STA_MASK);

	ret = sunxi_spi_mode_check(sspi, t);
	if (ret < 0) {
		SPI_ERR(sspi, "mode check failed %d\n", ret);
		return ret;
	}

	sspi->transfer = t;
	sspi->result = SPI_XFER_READY;

	ret = sunxi_spi_xfer_atomic(sspi, t);

	return ret;
}

hal_spi_master_status_t hal_spi_panic_xfer(int port, hal_spi_master_transfer_t *t, int num)
{
	hal_spi_master_status_t ret = 0;;
	struct sunxi_spi *sspi = sunxi_get_spi(port);
	int i;

	if (!sspi)
		return HAL_SPI_MASTER_ERROR_PORT;

	if (sspi->used != HAL_SPI_MASTER_USING)
		return HAL_SPI_MASTER_ERROR;

	if (!t || !num) {
		SPI_ERR(sspi, "xfer argument error\n");
		return HAL_SPI_MASTER_INVALID_PARAMETER;
	}

	sunxi_spi_set_cs(sspi, false);

	for (i = 0; i < num; i++) {
		ret = hal_spi_xfer_one_atomic(sspi, &t[i]);
		if (ret < 0) {
			SPI_ERR(sspi, "xfer atomic transfer index %d failed %d\n", i, ret);
			sunxi_spi_reset_fifo(sspi);
			sunxi_spi_soft_reset(sspi);
		}
	}

	sunxi_spi_set_cs(sspi, true);

	return ret;
}
#endif
