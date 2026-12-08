/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2020-2026 Allwinner Technology Co., Ltd.
 */

/*
 * SUNXI SPI Controller BIT Register Definition
 *
 */

#ifndef _SUNXI_SPI_BIT_H_
#define _SUNXI_SPI_BIT_H_

#include "../spi-sunxi.h"

#define SUNXI_SPI_BIT_MAX_LEN	(32)

/* SPI Bit-Aligned Transfer Configure Register */
#define SUNXI_SPI_BATC_REG	(0x40)
	#define SUNXI_SPI_BATC_TCE			BIT(31)			/* Transfer Control Enable */
	#define SUNXI_SPI_BATC_MSMS			BIT(30)			/* Master Sample Standard */
	#define SUNXI_SPI_BATC_TBC			BIT(25)			/* Transfer Bits Completed */
	#define SUNXI_SPI_BATC_TBC_INT_EN	BIT(24)			/* Transfer Bits Completed Interrupt Enable */
	#define SUNXI_SPI_BATC_RX_FRM_LEN_POS	(16)		/* Configure the length of serial data frame(burst) of RX */
	#define SUNXI_SPI_BATC_RX_FRM_LEN_MASK	(0x3f << SUNXI_SPI_BATC_RX_FRM_LEN_POS)
	#define SUNXI_SPI_BATC_TX_FRM_LEN_POS	(8)			/* Configure the length of serial data frame(burst) of TX */
	#define SUNXI_SPI_BATC_TX_FRM_LEN_MASK	(0x3f << SUNXI_SPI_BATC_TX_FRM_LEN_POS)
	#define SUNXI_SPI_BATC_SS_LEVEL		BIT(7)			/* SS Signal Level Output */
	#define SUNXI_SPI_BATC_SS_OWNER		BIT(6)			/* SS Output Owner Select */
	#define SUNXI_SPI_BATC_SPOL			BIT(5)			/* SPI Chip Select Signal Polarity Control */
	#define SUNXI_SPI_BATC_SS_SEL_POS	(2)				/* SPI Chip Select */
	#define SUNXI_SPI_BATC_SS_SEL_MASK	(0x3 << SUNXI_SPI_BATC_SS_SEL_POS)
	#define SUNXI_SPI_BATC_WMS_POS		(0)				/* Work Mode Select */
	#define SUNXI_SPI_BATC_WMS_MASK			(0x3 << SUNXI_SPI_BATC_WMS_POS)

/* SPI TX Bit Register */
#define SUNXI_SPI_TB_REG	(0x48)

/* SPI RX Bit Register */
#define SUNXI_SPI_RB_REG	(0x4C)

#define SUNXI_SPI_BIT_3WIRE_MODE	(2)
#define SUNXI_SPI_BIT_STD_MODE		(3)

u32 sunxi_spi_bit_qry_irq_pending(struct sunxi_spi *sspi);
void sunxi_spi_bit_clr_irq_pending(struct sunxi_spi *sspi);
void sunxi_spi_bit_enable_irq(struct sunxi_spi *sspi);
void sunxi_spi_bit_disable_irq(struct sunxi_spi *sspi);
void sunxi_spi_bit_ss_owner(struct sunxi_spi *sspi, u32 owner);

void sunxi_spi_bit_set_cs(struct sunxi_spi *sspi, bool status);
void sunxi_spi_bit_sample_delay(struct sunxi_spi *sspi, u32 clk);
void sunxi_spi_bit_config_tc(struct sunxi_spi *sspi, u32 config);
hal_spi_master_status_t sunxi_spi_mode_check_bit(struct sunxi_spi *sspi, hal_spi_master_transfer_t *t);
void sunxi_spi_bit_handler(struct sunxi_spi *sspi);
hal_spi_master_status_t sunxi_spi_xfer_bit(struct sunxi_spi *sspi, hal_spi_master_transfer_t *t);

#endif /* _SUNXI_SPI_BIT_H_ */