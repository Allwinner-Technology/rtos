/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _MMC_PLATFORM_H_
#define _MMC_PLATFORM_H_

#define CONFIG_RISCV

#define SUNXI_GPIO_BASE    		0x42000000
#define SUNXI_SMHC0_BASE		0x44020000
#define SUNXI_CCMU_APP_BASE		0x42001000
#define SUNXI_CCMU_AON_BASE		0x4A010000

#define CCMU_BUS_CLK_GATING1_REG		(SUNXI_CCMU_APP_BASE + 0x0084)
#define CCMU_BUS_RESET1_REG             (SUNXI_CCMU_APP_BASE + 0x0094)
#define CCMU_SDMMC0_CLK_REG             (SUNXI_CCMU_APP_BASE + 0x0014)
#define CCMU_SDMMC1_CLK_REG             (SUNXI_CCMU_APP_BASE + 0x005C)
#define CCMU_PLL_PERI0_CTRL_REG	        (SUNXI_CCMU_AON_BASE + 0x0020)

#define GPIO_POW_MODE_REG (0x0340)
#define SMHC0_BGR_REG_SMHC0_RST_OFFSET 20
#define SMHC0_BGR_REG_SMHC0_GATING_OFFSET 20

unsigned int timer_get_us(void);

#endif	/* _MMC_PLATFORM_H_ */
