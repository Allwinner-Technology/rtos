/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2020-2026 Allwinner Technology Co., Ltd.
 */

/*
 * SUNXI SPI Controller Register Definition
 *
 */

#ifndef _SUNXI_SPI_H_
#define _SUNXI_SPI_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <inttypes.h>
#include <hal_dma.h>
#include <hal_sem.h>
#include <hal_mutex.h>
#include <hal_clk.h>
#ifdef CONFIG_COMPONENTS_PM
#include <pm_devops.h>
#include <pm_wakelock.h>
#endif
#include <sunxi_hal_spi.h>

#include "platform_spi.h"

#define SUNXI_SPI_XFER_TIMEOUT	(5000)
#define SUNXI_SPI_POLL_TIMEOUT	(0x1ffffff)

#define SUNXI_SPI_CS_MAX		(4)			/* SPI Controller support max chip select */
#define SUNXI_SPI_FIFO_DEFAULT	(64)		/* SPI Controller default fifo depth */
#define SUNXI_SPI_MAX_FREQUENCY	(150000000)	/* SPI Controller support max freq 150Mhz */
#define SUNXI_SPI_MIN_FREQUENCY	(187500)	/* SPI Controller support min freq 187.5Khz(24M/8/16) */

/* SPI Global Control Register */
#define SUNXI_SPI_GC_REG		(0x04)
	#define SUNXI_SPI_GC_SRST			BIT(31)	/* Soft Reset */
	#define SUNXI_SPI_GC_TP_EN			BIT(7)	/* Transmit Pause Enable */
	#define SUNXI_SPI_GC_DBI_EN			BIT(4)	/* DBI Mode Enable Control */
	#define SUNXI_SPI_GC_DBI_MODE_SEL	BIT(3)	/* SPI DBI Working Mode Select */
	#define SUNXI_SPI_GC_MODE_SEL		BIT(2)	/* Sample Timing Mode Select */
	#define SUNXI_SPI_GC_MODE			BIT(1)	/* SPI Function Mode Select */
	#define SUNXI_SPI_GC_EN				BIT(0)	/* SPI Module Enable Control */

/* SPI Transfer Control Register */
#define SUNXI_SPI_TC_REG		(0x08)
	#define SUNXI_SPI_TC_XCH		BIT(31)	/* Exchange Burst */
	#define SUNXI_SPI_TC_SDC1		BIT(15)	/* Master Sample Data Control Register 1 */
	#define SUNXI_SPI_TC_SDDM		BIT(14)	/* Sending Data Delay Mode */
	#define SUNXI_SPI_TC_SDM		BIT(13)	/* Master Sample Data Mode */
	#define SUNXI_SPI_TC_FBS		BIT(12)	/* First Transmit Bit Select */
	#define SUNXI_SPI_TC_SDC		BIT(11)	/* Master Sample Data Control */
	#define SUNXI_SPI_TC_RPSM		BIT(10)	/* Select Rapids mode for high speed write */
	#define SUNXI_SPI_TC_DDB		BIT(9)	/* Dummy Burst Type */
	#define SUNXI_SPI_TC_DHB		BIT(8)	/* Discard Hash Burst */
	#define SUNXI_SPI_TC_SS_LEVEL	BIT(7)	/* SS Signal Level Output */
	#define SUNXI_SPI_TC_SS_OWNER	BIT(6)	/* SS Output Owner Select */
	#define SUNXI_SPI_TC_SS_SEL_POS	(4)
	#define SUNXI_SPI_TC_SS_SEL		(0x3 << SUNXI_SPI_TC_SS_SEL_POS)	/* SPI Chip Select */
	#define SUNXI_SPI_TC_SSCTL		BIT(3)	/* SS Output Wave Select */
	#define SUNXI_SPI_TC_SPOL		BIT(2)	/* SPI Chip Select Signal Polarity Control */
	#define SUNXI_SPI_TC_CPOL		BIT(1)	/* SPI Clock Polarity Control */
	#define SUNXI_SPI_TC_CPHA		BIT(0)	/* SPI Clock/Data Phase Control */

/* SPI Interrupt Control Register */
#define SUNXI_SPI_INT_CTL_REG	(0x10)
	#define SUNXI_SPI_INT_CTL_SS_EN		BIT(13)	/* SSI Interrupt Enable */
	#define SUNXI_SPI_INT_CTL_TC_EN		BIT(12)	/* Transfer Completed Interrupt Enable */
	#define SUNXI_SPI_INT_CTL_TX_UDR_EN	BIT(11)	/* TX FIFO Underrun Interrupt Enable */
	#define SUNXI_SPI_INT_CTL_TX_OVF_EN	BIT(10)	/* TX FIFO Overflow Interrupt Enable */
	#define SUNXI_SPI_INT_CTL_RX_UDR_EN	BIT(9)	/* RX FIFO Underrun Interrupt Enable */
	#define SUNXI_SPI_INT_CTL_RX_OVF_EN	BIT(8)	/* RX FIFO Overflow Interrupt Enable */
	#define SUNXI_SPI_INT_CTL_TX_FUL_EN	BIT(6)	/* TX FIFO Full Interrupt Enable */
	#define SUNXI_SPI_INT_CTL_TX_EMP_EN	BIT(5)	/* TX FIFO Empty Interrupt Enable */
	#define SUNXI_SPI_INT_CTL_TX_ERQ_EN	BIT(4)	/* TX FIFO Empty Request Interrupt Enable */
	#define SUNXI_SPI_INT_CTL_RX_FUL_EN	BIT(2)	/* RX FIFO Full Interrupt Enable */
	#define SUNXI_SPI_INT_CTL_RX_EMP_EN	BIT(1)	/* RX FIFO Empty Interrupt Enable */
	#define SUNXI_SPI_INT_CTL_RX_RDY_EN	BIT(0)	/* RX FIFO Ready Request Interrupt Enable */
	/* non-Register */
	#define SUNXI_SPI_INT_CTL_ERR		(SUNXI_SPI_INT_CTL_TX_OVF_EN|SUNXI_SPI_INT_CTL_RX_UDR_EN|SUNXI_SPI_INT_CTL_RX_OVF_EN)	/* No TX FIFO Underrun */
	#define SUNXI_SPI_INT_CTL_MASK		(0x77 | (0x3f << 8))

/* SPI Interrupt Status Register */
#define SUNXI_SPI_INT_STA_REG	(0x14)
	#define SUNXI_SPI_INT_STA_SSI		BIT(13)	/* SS Invalid Interrupt */
	#define SUNXI_SPI_INT_STA_TC		BIT(12)	/* Transfer Completed */
	#define SUNXI_SPI_INT_STA_TX_UDR	BIT(11)	/* TX FIFO Underrun */
	#define SUNXI_SPI_INT_STA_TX_OVF	BIT(10)	/* TX FIFO Overflow */
	#define SUNXI_SPI_INT_STA_RX_UDR	BIT(9)	/* RX FIFO Underrun */
	#define SUNXI_SPI_INT_STA_RX_OVF	BIT(8)	/* RX FIFO Overflow */
	#define SUNXI_SPI_INT_STA_TX_FULL	BIT(6)	/* TX FIFO Full */
	#define SUNXI_SPI_INT_STA_TX_EMP	BIT(5)	/* TX FIFO Empty */
	#define SUNXI_SPI_INT_STA_TX_RDY	BIT(4)	/* TX FIFO Ready */
	#define SUNXI_SPI_INT_STA_RX_FULL	BIT(2)	/* RX FIFO Full */
	#define SUNXI_SPI_INT_STA_RX_EMP	BIT(1)	/* RX FIFO Empty */
	#define SUNXI_SPI_INT_STA_RX_RDY	BIT(0)	/* RX FIFO Ready */
	/* non-Register */
	#define SUNXI_SPI_INT_STA_ERR		(SUNXI_SPI_INT_STA_TX_OVF|SUNXI_SPI_INT_STA_RX_UDR|SUNXI_SPI_INT_STA_RX_OVF)	/* No TX FIFO Underrun */
	#define SUNXI_SPI_INT_STA_MASK		(0x77 | (0x3f << 8))

/* SPI FIFO Control Register */
#define SUNXI_SPI_FIFO_CTL_REG	(0x18)
	#define SUNXI_SPI_FIFO_CTL_TX_RST			BIT(31)			/* TX FIFO Reset */
	#define SUNXI_SPI_FIFO_CTL_TX_TEST_EN		BIT(30)			/* TX Test Mode Enable */
	#define SUNXI_SPI_FIFO_CTL_TX_DRQ_EN		BIT(24)			/* TX FIFO DMA Request Enable */
	#define SUNXI_SPI_FIFO_CTL_TX_TRIG_LEVEL_POS	(16)
	#define SUNXI_SPI_FIFO_CTL_TX_TRIG_LEVEL	(0xFF << SUNXI_SPI_FIFO_CTL_TX_TRIG_LEVEL_POS)	/* TX FIFO Empty Request Trigger Level */
	#define SUNXI_SPI_FIFO_CTL_RX_RST			BIT(15)			/* RX FIFO Reset */
	#define SUNXI_SPI_FIFO_CTL_RX_TEST_EN		BIT(14)			/* RX Test Mode Enable */
	#define SUNXI_SPI_FIFO_CTL_RX_DRQ_EN		BIT(8)			/* RX FIFO DMA Request Enable */
	#define SUNXI_SPI_FIFO_CTL_RX_TRIG_LEVEL_POS	(0)
	#define SUNXI_SPI_FIFO_CTL_RX_TRIG_LEVEL	(0xFF << SUNXI_SPI_FIFO_CTL_RX_TRIG_LEVEL_POS)		/* RX FIFO Ready Request Trigger Level */
	/* non-Register */
	#define SUNXI_SPI_FIFO_CTL_RST		(SUNXI_SPI_FIFO_CTL_TX_RST|SUNXI_SPI_FIFO_CTL_RX_RST)
	#define SUNXI_SPI_FIFO_CTL_DRQ_EN	(SUNXI_SPI_FIFO_CTL_TX_DRQ_EN|SUNXI_SPI_FIFO_CTL_RX_DRQ_EN)

/* SPI FIFO Status Register */
#define SUNXI_SPI_FIFO_STA_REG	(0x1C)
	#define SUNXI_SPI_FIFO_STA_TB_WR	BIT(31)			/* TX FIFO Write Buffer Write Enable */
	#define SUNXI_SPI_FIFO_STA_TB_CNT_POS	(28)
	#define SUNXI_SPI_FIFO_STA_TB_CNT	(0x7 << SUNXI_SPI_FIFO_STA_TB_CNT_POS)	/* TX FIFO Write Buffer Counter - Unused after 1890 */
	#define SUNXI_SPI_FIFO_STA_TX_CNT_POS	(16)
	#define SUNXI_SPI_FIFO_STA_TX_CNT	(0xFF << SUNXI_SPI_FIFO_STA_TX_CNT_POS)	/* TX FIFO Counter */
	#define SUNXI_SPI_FIFO_STA_RB_WR	BIT(15)			/* RX FIFO Read Buffer Write Enable */
	#define SUNXI_SPI_FIFO_STA_RB_CNT_POS	(12)
	#define SUNXI_SPI_FIFO_STA_RB_CNT	(0x7 << SUNXI_SPI_FIFO_STA_RB_CNT_POS)	/* RX FIFO Read Buffer Counter - Unused after 1890 */
	#define SUNXI_SPI_FIFO_STA_RX_CNT_POS	(0)
	#define SUNXI_SPI_FIFO_STA_RX_CNT	(0xFF << SUNXI_SPI_FIFO_STA_RX_CNT_POS)	/* RX FIFO Counter */

/* SPI Master Burst Counter Register */
#define SUNXI_SPI_MBC_REG	(0x30)
	#define SUNXI_SPI_MBC		(0xFFFFFF << 0)	/* Master Burst Counter */

/* SPI Master Transmit Counter Register */
#define SUNXI_SPI_MTC_REG	(0x34)
	#define SUNXI_SPI_MWTC		(0xFFFFFF << 0)	/* Master Write Transmit Counter */

/* SPI Master Burst Control Counter Register */
#define SUNXI_SPI_BCC_REG		(0x38)
	#define SUNXI_SPI_BCC_QUAD_EN	BIT(29)	/* Master Quad Mode Enable */
	#define SUNXI_SPI_BCC_DRM		BIT(28)	/* Master Dual Mode Enable */
	#define SUNXI_SPI_BCC_DBC_POS	(24)
	#define SUNXI_SPI_BCC_DBC		(0xF << SUNXI_SPI_BCC_DBC_POS)	/* Master Dummy Burst Counter */
	#define SUNXI_SPI_BCC_STC_POS	(0)
	#define SUNXI_SPI_BCC_STC		(0xFFFFFF << SUNXI_SPI_BCC_STC_POS)	/* Master Single Mode Transmit Counter */

/* SPI TX Data Register */
#define SUNXI_SPI_TXDATA_REG	(0x200)

/* SPI RX Data Register */
#define SUNXI_SPI_RXDATA_REG	(0x300)

enum sunxi_spi_mode_type {
	MODE_TYPE_NULL,
	SINGLE_HALF_DUPLEX_RX,		/* single mode, half duplex read */
	SINGLE_HALF_DUPLEX_TX,		/* single mode, half duplex write */
	SINGLE_FULL_DUPLEX_TX_RX,	/* single mode, full duplex read and write */
	DUAL_HALF_DUPLEX_RX,		/* dual mode, half duplex read */
	DUAL_HALF_DUPLEX_TX,		/* dual mode, half duplex write */
	QUAD_HALF_DUPLEX_RX,		/* quad mode, half duplex read */
	QUAD_HALF_DUPLEX_TX,		/* quad mode, half duplex write */
	FULL_DUPLEX_TX_RX,			/* full duplex read and write */
};

struct sunxi_spi {
	/* spi framework device */
#ifdef CONFIG_COMPONENTS_PM
	struct pm_device pm;
	struct wakelock wl;
#endif

	/* spi dts data */
	unsigned long base_addr;
	hal_clk_t pclk;		/* pll clock */
	hal_clk_t mclk;		/* spi module clock */
	hal_clk_t bus_clk;	/* spi bus clock */
	struct reset_control *reset;
#if defined(CONFIG_ARCH_SUN55IW3)
	unsigned long dma_sel_base;
	bool spi_dma_sel;
#endif
	bool used;
	int bus_num;
	u32 bus_mode;
	u32 bus_freq;
	u32 cs_num;
	u32 cs_mode;
	u8 spi_mode;
	u8 spi_cs;
	u8 rx_triglevel;
	u8 tx_triglevel;
	int irq;
	bool use_dma;
	u32 bus_sample_mode;
	u32 spi_sample_mode;
	u32 spi_sample_delay;

	spi_dma_t dma_rx;
	spi_dma_t dma_tx;
	char *align_dma_tx_buf;
	char *align_dma_rx_buf;
#define ALIGN_DMA_BUF_SIZE (4096 + 64)

	enum sunxi_spi_mode_type mode_type;
	hal_sem_t done;
	hal_mutex_t mutex;
	bool xfer_setup;
	bool slave_aborted;
#define SPI_XFER_READY 0
#define SPI_XFER_OK 1
#define SPI_XFER_FAILED -1
	int result;	/* 0: succeed -1:fail */

	struct sunxi_spi_params_t *para;
	hal_spi_master_transfer_t *transfer;
};

#include "bit/spi-sunxi-bit.h"
#include "calibrate/spi-sunxi-calibrate.h"

#ifdef __cplusplus
}
#endif

#endif /* _SUNXI_SPI_H_ */
