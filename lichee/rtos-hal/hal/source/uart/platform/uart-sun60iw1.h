/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __UART_SUN60IW1_H__
#define __UART_SUN60IW1_H__

/* config for DSP */
#if defined(CONFIG_ARCH_DSP) || defined(CONFIG_ARCH_RISCV)
#include <interrupt.h>

#define R_UART_NUM

/* For now, just support r_uart */
#define SUNXI_CLK_UART0		CLK_R_BUS_UART0
#define SUNXI_RST_UART0		RST_R_UART0

#define SUNXI_CLK_UART1		CLK_R_BUS_UART1
#define SUNXI_RST_UART1		RST_R_UART1

/* not support */
#define SUNXI_CLK_UART2		0
#define SUNXI_RST_UART2		0

#define SUNXI_CLK_UART3		0
#define SUNXI_RST_UART3		0

#define SUNXI_CLK_UART4		0
#define SUNXI_RST_UART4		0

#define SUNXI_CLK_UART5		0
#define SUNXI_RST_UART5		0

#ifdef CONFIG_ARCH_RISCV
#include <hal_interrupt.h>
#define SUNXI_IRQ_UART0		MAKE_IRQn(98, 0)
#define SUNXI_IRQ_UART1		MAKE_IRQn(99, 0)
/* not support */
#define SUNXI_IRQ_UART2		(0)
#define SUNXI_IRQ_UART3		(0)
#define SUNXI_IRQ_UART4		(0)
#define SUNXI_IRQ_UART5		(0)
#else
#define SUNXI_IRQ_UART0		(RINTC_IRQ_MASK | 29)
#define SUNXI_IRQ_UART1		20
#define SUNXI_IRQ_UART2		(RINTC_IRQ_MASK | 35)
/* not support */
#define SUNXI_IRQ_UART3		(RINTC_IRQ_MASK | 0)
#define SUNXI_IRQ_UART4		(RINTC_IRQ_MASK | 0)
#define SUNXI_IRQ_UART5		(RINTC_IRQ_MASK | 0)
#endif

#define SUNXI_UART0_BASE	(0x07080000)
#define SUNXI_UART1_BASE	(0x07081000)
#define SUNXI_UART2_BASE	(0x07082000)
/* not support */
#define SUNXI_UART3_BASE	(0xffffffff)
#define SUNXI_UART4_BASE	(0xffffffff)
#define SUNXI_UART5_BASE	(0xffffffff)

#define UART_FIFO_SIZE		(64)

#define UART0_GPIO_FUNCTION	(3)
#define UART1_GPIO_FUNCTION	(2)
/* not support */
#define UART2_GPIO_FUNCTION	(2)
#define UART3_GPIO_FUNCTION	(2)
#define UART4_GPIO_FUNCTION	(2)
#define UART5_GPIO_FUNCTION	(2)

#define UART0_TX		GPIOL(2)
#define UART0_RX		GPIOL(3)
/* not support */
#define UART1_TX		GPIOB(1)
#define UART1_RX		GPIOB(1)
#define UART2_TX		GPIOB(1)
#define UART2_RX		GPIOB(1)
#define UART3_TX		GPIOH(1)
#define UART3_RX		GPIOH(1)
#define UART4_TX		GPIOD(1)
#define UART4_RX		GPIOD(1)
#define UART5_TX		GPIOD(1)
#define UART5_RX		GPIOD(1)
#endif

#endif /*__UART_SUN60IW1_H__  */
