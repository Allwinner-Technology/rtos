/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __SPINAND_COMMON_H
#define __SPINAND_COMMON_H

#define FPGA_PLATFORM 1

typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

#define readb(addr)         (*((volatile unsigned char  *)(addr)))
#define readl(addr)         (*((volatile unsigned long  *)(addr)))
#define writeb(v, addr)     (*((volatile unsigned char  *)(addr)) = (unsigned char)(v))
#define writel(v, addr)     (*((volatile unsigned long  *)(addr)) = (unsigned long)(v))

extern u32 SPN_BLOCK_SIZE;
extern u32 SPN_BLK_SZ_WIDTH;
extern u32 SPN_PAGE_SIZE;
extern u32 SPN_PG_SZ_WIDTH;
extern u32 page_for_bad_block;
extern u32 OperationOpt;

#define BIT(nr)                 (1UL << (nr))

#define SECTOR_SIZE             512U
#define SCT_SZ_WIDTH            9U

#define NAND_OP_TRUE            (0)				/*define the successful return value*/
#define NAND_OP_FALSE           (-1)			/*define the failed return value*/
#define ERR_TIMEOUT             14				/*hardware timeout*/
#define ERR_ECC                 12				/*too much ecc error*/
#define ERR_NANDFAIL            13				/*nand flash program or erase fail*/
#define SPINAND_BAD_BLOCK       1
#define SPINAND_GOOD_BLOCK	0

#define CFG_BUF_MODE		BIT(3)
#define CFG_ECC_ENABLE		BIT(4)
#define CFG_QUAD_ENABLE		BIT(0)

#define SPINAND_DUAL_READ			BIT(0)
#define SPINAND_QUAD_READ			BIT(1)
#define SPINAND_QUAD_PROGRAM			BIT(2)
#define SPINAND_QUAD_NO_NEED_ENABLE		BIT(3)

#define SPINAND_TWO_PLANE_SELECT	 			(1<<7)			/*nand flash need plane select for addr*/
#define SPINAND_ONEDUMMY_AFTER_RANDOMREAD			(1<<8)			/*nand flash need a dummy Byte after random fast read*/

struct aw_spinand_phy_info {
#define MAX_ID_LEN 8
	unsigned char NandID[MAX_ID_LEN];
	unsigned int PageCntPerBlk;
	unsigned int SectCntPerPage;
	unsigned int OperationOpt;
	unsigned int Freq; 	/*MHz*/
};

typedef struct spiflash_info {
	u32 chip_cnt;
	u32 blk_cnt_per_chip;
	u32 blocksize;
	u32 pagesize;
	u32 pagewithbadflag; /*bad block flag was written at the first byte of spare area of this page*/
} spiflash_info_t;

struct spinand_physical_param {
	u32  chip; /*chip no*/
	u32  block; /* block no within chip*/
	u32  page; /* apge no within block*/
	u32  sectorbitmap;
	void   *mainbuf; /*data buf*/
	void   *oobbuf; /*oob buf*/
};

#endif
