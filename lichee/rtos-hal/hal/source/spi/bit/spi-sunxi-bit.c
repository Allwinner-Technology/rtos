/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2020-2026 Allwinner Technology Co., Ltd.
 */

/*
 * SUNXI SPI Controller BIT Driver
 *
 */

#include "spi-sunxi-bit.h"
#include "../spi-sunxi-debug.h"

/* SPI Controller Hardware Register Operation Start */

static void sunxi_spi_bit_start_xfer(struct sunxi_spi *sspi)
{
	u32 reg_val = readl(sspi->base_addr + SUNXI_SPI_BATC_REG);
	reg_val |= SUNXI_SPI_BATC_TCE;
	writel(reg_val, sspi->base_addr + SUNXI_SPI_BATC_REG);
}

static void sunxi_spi_bit_sample_mode(struct sunxi_spi *sspi, u8 mode)
{
	u32 reg_old, reg_new;

	reg_new = reg_old = readl(sspi->base_addr + SUNXI_SPI_BATC_REG);

	if (mode)
		reg_new |= SUNXI_SPI_BATC_MSMS;
	else
		reg_new &= ~SUNXI_SPI_BATC_MSMS;

	if (reg_new != reg_old)
		writel(reg_new, sspi->base_addr + SUNXI_SPI_BATC_REG);
}

inline u32 sunxi_spi_bit_qry_irq_pending(struct sunxi_spi *sspi)
{
	return (SUNXI_SPI_BATC_TBC & readl(sspi->base_addr + SUNXI_SPI_BATC_REG));
}

void sunxi_spi_bit_clr_irq_pending(struct sunxi_spi *sspi)
{
	u32 reg_val = readl(sspi->base_addr + SUNXI_SPI_BATC_REG);
	reg_val |= SUNXI_SPI_BATC_TBC;
	writel(reg_val, sspi->base_addr + SUNXI_SPI_BATC_REG);
}

void sunxi_spi_bit_enable_irq(struct sunxi_spi *sspi)
{
	u32 reg_old, reg_new;
	reg_new = reg_old = readl(sspi->base_addr + SUNXI_SPI_BATC_REG);
	reg_new |= SUNXI_SPI_BATC_TBC_INT_EN;
	if (reg_new != reg_old)
		writel(reg_new, sspi->base_addr + SUNXI_SPI_BATC_REG);
}

void sunxi_spi_bit_disable_irq(struct sunxi_spi *sspi)
{
	u32 reg_old, reg_new;
	reg_new = reg_old = readl(sspi->base_addr + SUNXI_SPI_BATC_REG);
	reg_new &= ~SUNXI_SPI_BATC_TBC_INT_EN;
	if (reg_new != reg_old)
		writel(reg_new, sspi->base_addr + SUNXI_SPI_BATC_REG);
}

static void sunxi_spi_bit_set_bc(struct sunxi_spi *sspi, u32 tx_len, u32 rx_len)
{
	u32 reg_val = readl(sspi->base_addr + SUNXI_SPI_BATC_REG);
	reg_val &= ~(SUNXI_SPI_BATC_RX_FRM_LEN_MASK | SUNXI_SPI_BATC_TX_FRM_LEN_MASK);
	reg_val |= (tx_len << SUNXI_SPI_BATC_TX_FRM_LEN_POS) & SUNXI_SPI_BATC_TX_FRM_LEN_MASK;
	reg_val |= (rx_len << SUNXI_SPI_BATC_RX_FRM_LEN_POS) & SUNXI_SPI_BATC_RX_FRM_LEN_MASK;
	writel(reg_val, sspi->base_addr + SUNXI_SPI_BATC_REG);
}

static void sunxi_spi_bit_ss_level(struct sunxi_spi *sspi, u8 status)
{
	u32 reg_val = readl(sspi->base_addr + SUNXI_SPI_BATC_REG);

	if (status)
		reg_val |= SUNXI_SPI_BATC_SS_LEVEL;
	else
		reg_val &= ~SUNXI_SPI_BATC_SS_LEVEL;

	writel(reg_val, sspi->base_addr + SUNXI_SPI_BATC_REG);
}

void sunxi_spi_bit_ss_owner(struct sunxi_spi *sspi, u32 owner)
{
	u32 reg_val = readl(sspi->base_addr + SUNXI_SPI_BATC_REG);

	switch (owner) {
	case HAL_SPI_CS_AUTO:
		reg_val &= ~SUNXI_SPI_BATC_SS_OWNER;
		break;
	case HAL_SPI_CS_SOFT:
		reg_val |= SUNXI_SPI_BATC_SS_OWNER;
		break;
	}

	writel(reg_val, sspi->base_addr + SUNXI_SPI_BATC_REG);
}

void sunxi_spi_bit_ss_polarity(struct sunxi_spi *sspi, bool pol)
{
	u32 reg_old, reg_new;

	reg_new = reg_old = readl(sspi->base_addr + SUNXI_SPI_BATC_REG);

	if (pol)
		reg_new |= SUNXI_SPI_BATC_SPOL;
	else
		reg_new &= ~SUNXI_SPI_BATC_SPOL;

	if (reg_new != reg_old)
		writel(reg_new, sspi->base_addr + SUNXI_SPI_BATC_REG);
}

static int sunxi_spi_bit_ss_select(struct sunxi_spi *sspi, u8 cs)
{
	u32 reg_old, reg_new;
	int ret = 0;

	if (cs < SUNXI_SPI_CS_MAX) {
		reg_new = reg_old = readl(sspi->base_addr + SUNXI_SPI_BATC_REG);
		reg_new &= ~SUNXI_SPI_BATC_SS_SEL_MASK;
		reg_new |= (cs << SUNXI_SPI_BATC_SS_SEL_POS) & SUNXI_SPI_BATC_SS_SEL_MASK;
		if (reg_new != reg_old)
			writel(reg_new, sspi->base_addr + SUNXI_SPI_BATC_REG);
		ret = HAL_SPI_MASTER_OK;
	} else {
		ret = HAL_SPI_MASTER_ERROR;
	}

	return ret;
}

/* SPI Controller Hardware Register Operation End */

void sunxi_spi_bit_set_cs(struct sunxi_spi *sspi, bool status)
{
	int ret = 0;

	ret = sunxi_spi_bit_ss_select(sspi, sspi->spi_cs);
	if (ret < 0) {
		SPI_ERR(sspi, "failed to select cs %d\n", sspi->spi_cs);
		return ;
	}

	sunxi_spi_bit_ss_polarity(sspi, !(sspi->spi_mode & SPI_CS_HIGH));

	if (sspi->cs_mode == HAL_SPI_CS_SOFT)
		sunxi_spi_bit_ss_level(sspi, status);
}

void sunxi_spi_bit_sample_delay(struct sunxi_spi *sspi, u32 clk)
{
	if (clk > SUNXI_SPI_SAMP_LOW_FREQ)
		sunxi_spi_bit_sample_mode(sspi, 1);
	else
		sunxi_spi_bit_sample_mode(sspi, 0);
}

void sunxi_spi_bit_config_tc(struct sunxi_spi *sspi, u32 config)
{
	u32 reg_old, reg_new;

	reg_new = reg_old = readl(sspi->base_addr + SUNXI_SPI_BATC_REG);

	reg_new &= ~SUNXI_SPI_BATC_WMS_MASK;
	if (config & SPI_3WIRE)
		reg_new |= (SUNXI_SPI_BIT_3WIRE_MODE << SUNXI_SPI_BATC_WMS_POS) & SUNXI_SPI_BATC_WMS_MASK;
	else
		reg_new |= (SUNXI_SPI_BIT_STD_MODE << SUNXI_SPI_BATC_WMS_POS) & SUNXI_SPI_BATC_WMS_MASK;

	if (reg_new != reg_old)
		writel(reg_new, sspi->base_addr + SUNXI_SPI_BATC_REG);
}

static hal_spi_master_status_t sunxi_spi_bit_cpu_rx(struct sunxi_spi *sspi, hal_spi_master_transfer_t *t)
{
	u8 bits = t->bits_per_word;
	u8 *buf = (u8 *)t->rx_buf;
	u32 data;

	if (bits <= 8) {
		data = readb(sspi->base_addr + SUNXI_SPI_RB_REG);
		*((u8 *)buf) = data & (BIT(bits) - 1);
	} else if (bits <= 16) {
		data = readw(sspi->base_addr + SUNXI_SPI_RB_REG);
		*((u16 *)buf) = data & (BIT(bits) - 1);
	} else {
		data = readl(sspi->base_addr + SUNXI_SPI_RB_REG);
		*((u32 *)buf) = data & (BIT(bits) - 1);
	}

	SPI_DBG(sspi, "bit cpu rx data %#x\n", data);

	return 0;
}

static hal_spi_master_status_t sunxi_spi_bit_cpu_tx(struct sunxi_spi *sspi, hal_spi_master_transfer_t *t)
{
	u8 bits = t->bits_per_word;
	u8 *buf = (u8 *)t->tx_buf;
	u32 data;

	if (bits <= 8) {
		data = *((u8 *)buf) & (BIT(bits) - 1);
		writeb(data, sspi->base_addr + SUNXI_SPI_TB_REG);
	} else if (bits <= 16) {
		data = *((u16 *)buf) & (BIT(bits) - 1);
		writew(data, sspi->base_addr + SUNXI_SPI_TB_REG);
	} else {
		data = *((u32 *)buf) & (BIT(bits) - 1);
		writel(data, sspi->base_addr + SUNXI_SPI_TB_REG);
	}

	SPI_DBG(sspi, "bit cpu tx data %#x\n", data);

	return 0;
}

hal_spi_master_status_t sunxi_spi_mode_check_bit(struct sunxi_spi *sspi, hal_spi_master_transfer_t *t)
{
	hal_spi_master_status_t ret = 0;

	if (t->tx_buf && t->rx_buf) {
		SPI_ERR(sspi, "bit mode not support full duplex mode\n");
		ret = HAL_SPI_MASTER_INVALID_PARAMETER;
	} else {
		if (t->bits_per_word > SUNXI_SPI_BIT_MAX_LEN) {
			SPI_ERR(sspi, "unsupport bits_per_word len %d\n", t->bits_per_word);
			ret = HAL_SPI_MASTER_INVALID_PARAMETER;
		} else if (t->tx_buf) {
			sspi->mode_type = SINGLE_HALF_DUPLEX_TX;
			sunxi_spi_bit_set_bc(sspi, t->bits_per_word, 0);
		} else if (t->rx_buf) {
			sspi->mode_type = SINGLE_HALF_DUPLEX_RX;
			sunxi_spi_bit_set_bc(sspi, 0, t->bits_per_word);
		}
		SPI_DBG(sspi, "bit mode type %d\n", sspi->mode_type);
	}

	return ret;
}

void sunxi_spi_bit_handler(struct sunxi_spi *sspi)
{
	u32 status = 0;

	status = sunxi_spi_bit_qry_irq_pending(sspi);
	sunxi_spi_bit_clr_irq_pending(sspi);
	SPI_DBG(sspi, "bit irq handler status(%"PRIx32")\n", status);

	if (status & SUNXI_SPI_BATC_TBC) {
		SPI_DBG(sspi, "bit irq tc comes\n");
		sunxi_spi_bit_disable_irq(sspi);
		hal_sem_post(sspi->done);
	} else {
		SPI_ERR(sspi, "bit unkown status(%u)\n", status);
	}
}

hal_spi_master_status_t sunxi_spi_xfer_bit(struct sunxi_spi *sspi, hal_spi_master_transfer_t *t)
{
	int timeout;
	hal_spi_master_status_t ret = 0;

	sunxi_spi_bit_start_xfer(sspi);

	switch (sspi->mode_type) {
	case SINGLE_HALF_DUPLEX_RX:
		SPI_DBG(sspi, "bit xfer rx by cpu %d\n", t->bits_per_word);
		break;
	case SINGLE_HALF_DUPLEX_TX:
		SPI_DBG(sspi, "bit xfer tx by cpu %d\n", t->bits_per_word);
		ret = sunxi_spi_bit_cpu_tx(sspi, t);
		break;
	default:
		SPI_ERR(sspi, "unknown bit transfer mode type %d\n", sspi->mode_type);
		ret = HAL_SPI_MASTER_INVALID_PARAMETER;
		goto out;
	}

	timeout = hal_sem_timedwait(sspi->done, SUNXI_SPI_XFER_TIMEOUT);
	if (timeout != 0) {
		SPI_ERR(sspi, "bit transfer timeout type %d\n", sspi->mode_type);
		sspi->result = SPI_XFER_FAILED;
		ret = HAL_SPI_MASTER_ERROR_TIMEOUT;
		goto out;
	} else if (sspi->result < 0) {
		SPI_ERR(sspi, "bit transfer failed %d\n", sspi->result);
		ret = HAL_SPI_MASTER_ERROR;
		goto out;
	}

	/* Bit-Aligned mode didn't have hw fifo, read the data immediately after transfer complete */
	if (sspi->mode_type == SINGLE_HALF_DUPLEX_RX)
		ret = sunxi_spi_bit_cpu_rx(sspi, t);

out:
	return ret;
}
