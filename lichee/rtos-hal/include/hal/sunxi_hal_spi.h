/*
 * ===========================================================================================
 *
 *       Filename:  sunxi_hal_spi.h
 *
 *    Description:  SPI HAL definition.
 *
 *        Version:  Melis3.0
 *         Create:  2019-11-18 11:11:56
 *       Revision:  none
 *       Compiler:  GCC:version 9.2.1
 *
 *         Author:  bantao@allwinnertech.com
 *   Organization:  SWC-BPD
 *  Last Modified:  2019-12-03 16:02:11
 *
 * ===========================================================================================
 */

#ifndef SUNXI_HAL_SPI_H
#define SUNXI_HAL_SPI_H

#ifdef __cplusplus
extern "C"
{
#endif

#include <bits.h>
#include <hal_dma.h>
#include <sunxi_hal_common.h>

/*****************************************************************************
 * spi controller
 *****************************************************************************/
#define	SPI_CPHA		BIT(0)	/* clock phase */
#define	SPI_CPOL		BIT(1)	/* clock polarity */

#define	SPI_MODE_0		(0|0)
#define	SPI_MODE_1		(0|SPI_CPHA)
#define	SPI_MODE_2		(SPI_CPOL|0)
#define	SPI_MODE_3		(SPI_CPOL|SPI_CPHA)

#define	SPI_CS_HIGH		BIT(2)	/* chipselect active high? */
#define	SPI_LSB_FIRST	BIT(3)	/* per-word bits-on-wire */
#define	SPI_3WIRE		BIT(4)	/* SI/SO signals shared */
#define	SPI_LOOP		BIT(5)	/* loopback mode */
#define	SPI_NO_CS		BIT(6)	/* 1 dev/bus, no chipselect */
#define	SPI_READY		BIT(7)	/* slave pulls low to pause */
#define	SPI_TX_DUAL		BIT(8)	/* transmit with 2 wires */
#define	SPI_TX_QUAD		BIT(9)	/* transmit with 4 wires */
#define	SPI_RX_DUAL		BIT(10)	/* receive with 2 wires */
#define	SPI_RX_QUAD		BIT(11)	/* receive with 4 wires */

typedef enum
{
	HAL_SPI_BUS_MASTER	= BIT(0),
	HAL_SPI_BUS_SLAVE	= BIT(1),
	HAL_SPI_BUS_BIT		= BIT(2),
	HAL_SPI_BUS_FLASH	= BIT(3),
} hal_spi_master_bus_mode_t;

typedef enum
{
	HAL_SPI_CS_AUTO = 0,
	HAL_SPI_CS_SOFT = 1,
} hal_spi_master_cs_mode_t;

typedef enum
{
	HAL_SPI_SAMP_MODE_AUTO = 0,
	HAL_SPI_SAMP_MODE_MANUAL = 1,
} hal_spi_master_bus_sample_mode_t;

typedef enum
{
	HAL_SPI_SAMP_DELAY_CYCLE_0_0 = 0,
	HAL_SPI_SAMP_DELAY_CYCLE_0_5 = 1,
	HAL_SPI_SAMP_DELAY_CYCLE_1_0 = 2,
	HAL_SPI_SAMP_DELAY_CYCLE_1_5 = 3,
	HAL_SPI_SAMP_DELAY_CYCLE_2_0 = 4,
	HAL_SPI_SAMP_DELAY_CYCLE_2_5 = 5,
	HAL_SPI_SAMP_DELAY_CYCLE_3_0 = 6,
} hal_spi_master_spi_sample_mode_t;

typedef enum
{
	HAL_SPI_SAMPLE_DELAY_CHAIN_MIN = 0,
	HAL_SPI_SAMPLE_DELAY_CHAIN_MAX = 63,
} hal_spi_master_sample_delay_t;

/** @brief SPI master running status */
typedef enum
{
	HAL_SPI_MASTER_IDLE = 0,	/* SPI master is idle */
	HAL_SPI_MASTER_USING = 1,	/* SPI master is busy */
} hal_spi_master_running_status_t;

typedef enum
{
	HAL_SPI_MASTER_ERROR = -6,			/* SPI master function error occurred */
	HAL_SPI_MASTER_ERROR_NOMEM = -5,	/* SPI master request mem failed */
	HAL_SPI_MASTER_ERROR_TIMEOUT = -4,	/* SPI master xfer timeout */
	HAL_SPI_MASTER_ERROR_BUSY = -3,		/* SPI master is busy */
	HAL_SPI_MASTER_ERROR_PORT = -2,		/* SPI master invalid port */
	HAL_SPI_MASTER_INVALID_PARAMETER = -1,	/* SPI master invalid input parameter */
	HAL_SPI_MASTER_OK = 0,				/* SPI master operation completed successfully */
} hal_spi_master_status_t;

typedef struct spi_dma
{
	struct dma_slave_config config;
	struct sunxi_dma_chan *chan;
} spi_dma_t;

typedef struct
{
	hal_spi_master_bus_mode_t bus_mode;
	hal_spi_master_cs_mode_t cs_mode;
	hal_spi_master_bus_sample_mode_t bus_sample_mode;
	hal_spi_master_spi_sample_mode_t spi_sample_mode;
	u32 spi_sample_delay;
	u8 chipselect; /* SPI slave device selection */
	u32 clock_frequency; /* SPI master clock frequency setting */
	u32 mode;
	bool sip;
} hal_spi_master_config_t;

typedef struct
{
	const u8 *tx_buf;	/* Data buffer to send */
	u32 tx_len;		/* The total number of bytes to send */
	u32 tx_single_len;	/* The number of bytes to send in single mode */
	u8 *rx_buf;		/* Received data buffer, */
	u32 rx_len;		/* The valid number of bytes received */
	u8 tx_nbits : 3;	/* Data buffer to send in nbits mode */
	u8 rx_nbits : 3;	/* Data buffer to received in nbits mode */
	u8 dummy_byte;		/* Flash send dummy byte, default 0*/
#define	SPI_NBITS_SINGLE	0x01 /* 1bit transfer */
#define	SPI_NBITS_DUAL		0x02 /* 2bits transfer */
#define	SPI_NBITS_QUAD		0x04 /* 4bits transfer */
	u8 bits_per_word;	/* transfer bit_per_word */
} hal_spi_master_transfer_t;

hal_spi_master_status_t hal_spi_slave_abort(int port);
hal_spi_master_status_t hal_spi_init(int port, hal_spi_master_config_t *cfg);
hal_spi_master_status_t hal_spi_deinit(int port);
hal_spi_master_status_t hal_spi_write(int port, const void *buf, uint32_t size);
hal_spi_master_status_t hal_spi_read(int port, void *buf, uint32_t size);
hal_spi_master_status_t hal_spi_write_then_read(int port, void *tbuf, uint32_t tlen, void *rbuf, uint32_t rlen);
hal_spi_master_status_t hal_spi_xfer(int port, hal_spi_master_transfer_t *t, int num);
#ifdef CONFIG_DRIVERS_SPI_PANIC_TRANSFER
hal_spi_master_status_t hal_spi_panic_xfer(int port, hal_spi_master_transfer_t *t, int num);
#endif

#endif /* SUNXI_HAL_SPI_H */
