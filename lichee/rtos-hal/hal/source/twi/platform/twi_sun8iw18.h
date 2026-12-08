/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __TWI_SUN8IW18_H__
#define __TWI_SUN8IW18_H__

/** the base address of TWI*/
#define SUNXI_TWI0_PBASE 0x05002000
#define SUNXI_TWI1_PBASE 0x05002400
#define SUNXI_TWI2_PBASE 0x05002800
#define SUNXI_TWI3_PBASE 0x05002c00
#define SUNXI_S_TWI0_PBASE 0x07081400

/** the irq of each TWI **/
#define SUNXI_GIC_START 32
#define SUNXI_IRQ_TWI0 (SUNXI_GIC_START + 70)
#define SUNXI_IRQ_TWI1 (SUNXI_GIC_START + 71)
#define SUNXI_IRQ_TWI2 -1
#define SUNXI_IRQ_TWI3 -1
#define SUNXI_IRQ_S_TWI0 -1

#define TWI0_PIN_MUXSEL 2
#define TWI1_PIN_MUXSEL 2
#define TWI2_PIN_MUXSEL 4
#define TWI3_PIN_MUXSEL 5
#define S_TWI0_PIN_MUXSEL 3
#define TWI_DISABLE_PIN_MUXSEL 7
#define TWI_PULL_STATE 1
#define TWI_DRIVE_STATE 0

#define TWI0_SCK GPIOH(0)
#define TWI0_SDA GPIOH(1)
#define TWI1_SCK GPIOH(2)
#define TWI1_SDA GPIOH(3)
#define TWI2_SCK -1
#define TWI2_SDA -1
#define TWI3_SCK -1
#define TWI3_SDA -1
#define S_TWI0_SCK -1
#define S_TWI0_SDA -1

#endif /*__TWI_SUN8IW18_H__  */
