/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __TWI_SUN8IW20_H__
#define __TWI_SUN8IW20_H__

/** the irq of each TWI **/

#if defined(CONFIG_ARCH_SUN20IW1) || defined(CONFIG_ARCH_RISCV)
#define SUNXI_GIC_TWI_START 16
#else
#define SUNXI_GIC_TWI_START 0
#endif

/** the base address of TWI*/
#define SUNXI_TWI0_PBASE 0x02502000
#define SUNXI_IRQ_TWI0 (41 - SUNXI_GIC_TWI_START)
#define TWI0_SCK GPIOB(10)
#define TWI0_SDA GPIOB(11)
#define TWI0_PIN_MUXSEL 4

#define SUNXI_TWI1_PBASE 0x02502400
#define SUNXI_IRQ_TWI1 (42 - SUNXI_GIC_TWI_START)
#define TWI1_SCK GPIOB(4)
#define TWI1_SDA GPIOB(5)
#define TWI1_PIN_MUXSEL 4

#define SUNXI_TWI2_PBASE 0x02502800
#define SUNXI_IRQ_TWI2 (43 - SUNXI_GIC_TWI_START)
#define TWI2_SCK GPIOG(14)
#define TWI2_SDA GPIOG(15)
#define TWI2_PIN_MUXSEL 3

#define SUNXI_TWI3_PBASE 0x02502c00
#define SUNXI_IRQ_TWI3 (44 - SUNXI_GIC_TWI_START)
#define TWI3_SCK GPIOE(6)
#define TWI3_SDA GPIOE(7)
#define TWI3_PIN_MUXSEL 4

#define TWI_DISABLE_PIN_MUXSEL 15
#define TWI_PULL_STATE 1
#define TWI_DRIVE_STATE 0

#define SUNXI_CLK_TWI(x)	CLK_BUS_I2C##x
#define SUNXI_CLK_RST_TWI(x)	RST_BUS_I2C##x
/*
#if (defined(CONFIG_ARCH_SUN8IW20) || defined(CONFIG_ARCH_SUN20IW1))
#define S_TWI0_SCK GPIOI(0)
#define S_TWI0_SDA GPIOI(1)
#define S_TWI0_PIN_MUXSEL 0
#endif
*/
#endif /*__TWI_SUN8IW20_H__  */

