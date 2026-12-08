/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef __DMA_SUN8IW18_H__
#define __DMA_SUN8IW18_H__

#define SUNXI_DMAC_PBASE         0x03002000

#define DMA_IRQ_NUM	66

#define NR_MAX_CHAN	10	/* total of channels */
#define START_CHAN_OFFSET      0

#define SUNXI_CLK_DMA HAL_CLK_PERIPH_DMA
#define SUNXI_CLK_MBUS_DMA (0)
#define SUNXI_RST_DMA (0)


/*
 * The source DRQ type and port corresponding relation
 */
#define DRQSRC_SRAM			0
#define DRQSRC_SDRAM			0
#define DRQSRC_OWA			2
#define DRQSRC_I2S0_RX			3
#define DRQSRC_I2S1_RX			4
#define DRQSRC_I2S2_RX			5
#define DRQSRC_AUDIO_CODEC		6
#define DRQSRC_DMIC			7
/* #define DRQSRC_RESEVER   8 */
/* #define DRQSRC_RESEVER   9 */
#define DRQSRC_NAND0			10
/* #define DRQSRC_RESEVER   11 */
#define DRQSRC_GPADC			12
/* #define DRQSRC_RESEVER   13 */
#define DRQSRC_UART0_RX			14
#define DRQSRC_UART1_RX			15
#define DRQSRC_UART2_RX			16
#define DRQSRC_UART3_RX			17
#define DRQSRC_UART4_RX			18
/* #define DRQSRC_RESEVER   19 */
/* #define DRQSRC_RESEVER   20 */
/* #define DRQSRC_RESEVER   21 */
#define DRQSRC_SPI0_RX			22
#define DRQSRC_SPI1_RX			23
/* #define DRQSRC_SPI2_RX	24 */
/* #define DRQSRC_SPI3_RX	25 */
/* #define DRQSRC_RESEVER   26 */
/* #define DRQSRC_RESEVER   27 */
/* #define DRQSRC_RESEVER   28 */
/* #define DRQSRC_RESEVER   29 */
#define DRQSRC_MAD_RX			44
#define DRQSRC_TWI0_RX			45
#define DRQSRC_TWI1_RX			46

/*
 * The destination DRQ type and port corresponding relation
 */
#define DRQDST_SRAM			0
#define DRQDST_SDRAM			0
#define DRQDST_OWA			2
#define DRQDST_I2S0_TX			3
#define DRQDST_I2S1_TX			4
#define DRQDST_I2S2_TX			5
#define DRQDST_AUDIO_CODEC		6
/* #define DRQDST_RESEVER       7 */
/* #define DRQDST_RESEVER       8 */
/* #define DRQDST_RESEVER       9 */
#define DRQDST_NAND0			10
/* #define DRQDST_RESEVER       11 */
/* #define DRQDST_RESEVER       12 */
/* #define DRQDST_IR_TX		13 */
#define DRQDST_UART0_TX			14
#define DRQDST_UART1_TX			15
#define DRQDST_UART2_TX			16
#define DRQDST_UART3_TX			17
#define DRQDST_UART4_TX			18
/* #define DRQDST_RESEVER       19 */
/* #define DRQDST_RESEVER       20 */
/* #define DRQDST_RESEVER       21 */
#define DRQDST_SPI0_TX			22
#define DRQDST_SPI1_TX			23
/* #define DRQDST_SPI2_TX	24 */
/* #define DRQDST_SPI3_TX	25 */
/* #define DRQDST_RESEVER       26 */
/* #define DRQDST_RESEVER       27 */
/* #define DRQDST_RESEVER       28 */
/* #define DRQDST_RESEVER       29 */
#define DRQDST_LEDC			43
#define DRQDST_MAD_TX			44
#define DRQDST_TWI0_TX			45
#define DRQDST_TWI1_TX			46

#endif /*__DMA_SUN8IW18_H__  */
