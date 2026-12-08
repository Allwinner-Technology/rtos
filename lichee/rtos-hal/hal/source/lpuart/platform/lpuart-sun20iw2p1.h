/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __LPUART_SUN20IW2_H__
#define __LPUART_SUN20IW2_H__

#define SUNXI_CLK_LPUART0	CLK_LPUART0
#define SUNXI_CLK_LPUART0_WKUP	CLK_LPUART0_WKUP
#define SUNXI_RST_LPUART0 RST_LPUART0

#define SUNXI_CLK_LPUART1 CLK_LPUART1
#define SUNXI_CLK_LPUART1_WKUP	CLK_LPUART1_WKUP
#define SUNXI_RST_LPUART1 RST_LPUART1

#if defined(CONFIG_ARCH_RISCV_C906)
#define SUNXI_IRQ_LPUART0                (55)
#define SUNXI_IRQ_LPUART1                (56)
#elif defined(CONFIG_ARCH_DSP)
#define SUNXI_IRQ_LPUART0                (40)
#define SUNXI_IRQ_LPUART1                (41)
#else
#define SUNXI_IRQ_LPUART0                (39)
#define SUNXI_IRQ_LPUART1                (40)
#endif

/* base register infomation */
#define SUNXI_LPUART0_BASE                           (0x4004A800)
#define SUNXI_LPUART1_BASE                           (0x4004AC00)
#define SUNXI_CCMU_AON_BASE			     (0x4004C400)

#define LPUART_FIFO_SIZE                            (64)
#define LPUART0_GPIO_FUNCTION                        (2)
#define LPUART1_GPIO_FUNCTION                        (2)

#define LPUART0_TX    GPIOB(0)
#define LPUART0_RX    GPIOB(1)

#define LPUART1_TX    GPIOB(14)
#define LPUART1_RX    GPIOB(15)


#endif /*__LPUART_SUN20IW2_P1__  */
