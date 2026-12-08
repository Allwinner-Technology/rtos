/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __SPINAND_BASIC_H_
#define __SPINAND_BASIC_H_

#include "spinand_common.h"

#define SPI_NAND_READY		  (1U << 0)
#define SPI_NAND_ERASE_FAIL   (1U << 2)
#define SPI_NAND_WRITE_FAIL   (1U << 3)
#define SPI_NAND_ECC_FIRST_BIT   (4)
#define SPI_NAND_ECC_BITMAP		 (0x3)
#define SPI_NAND_INT_ECCSR_BITMAP	(0xf)

#define SPI_NAND_GETSR              0x0f
#define SPI_NAND_SETSR              0x1f
#define SPI_NAND_PAGE_READ          0x13
#define SPI_NAND_FAST_READ_X1		0x0b
#define SPI_NAND_READ_X1		    0x03
#define SPI_NAND_READ_X2            0x3b
#define SPI_NAND_READ_X4            0x6b
#define SPI_NAND_READ_DUAL_IO 	    0xbb
#define SPI_NAND_READ_QUAD_IO 	    0xeb
#define SPI_NAND_RDID  		        0x9f
#define SPI_NAND_PP    		        0x02
#define SPI_NAND_PP_X4    	        0x32
#define SPI_NAND_RANDOM_PP    		0x84
#define SPI_NAND_PE                 0x10   /* program execute */
#define SPI_NAND_BE                 0xd8   /* block erase */
#define SPI_NAND_RESET 		        0xff

s32 spi_nand_reset(u32 spi_no, u32 chip);
s32 spi_nand_read_single_page(struct spinand_physical_param *readop, u32 data_size, u32 spare_only_flag);
s32 spi_nand_setecc(u32 spi_no, u32 chip, u8 reg);
s32 spi_nand_setotp(u32 spi_no, u32 chip, u8 reg);
s32 spi_nand_getotp(u32 spi_no, u32 chip, u8 *reg);
s32 spi_nand_setblocklock(u32 spi_no, u32 chip, u8 reg);
s32 spi_nand_read_id(u32 spi_no, u32 chip, u8 *id, u8 len, int dummy);

#endif //__SPINAND_BASIC_H_
