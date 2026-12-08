/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __UART_SUN8IW18_H__
#define __UART_SUN8IW18_H__

#define SUNXI_CLK_UART0 HAL_CLK_PERIPH_UART0
#define SUNXI_RST_UART0 0

#define SUNXI_CLK_UART1 HAL_CLK_PERIPH_UART1
#define SUNXI_RST_UART1 0

#define SUNXI_CLK_UART2 HAL_CLK_PERIPH_UART2
#define SUNXI_RST_UART2 0

#define SUNXI_CLK_UART3 HAL_CLK_PERIPH_UART3
#define SUNXI_RST_UART3 0

#define SUNXI_CLK_UART4 0 /* no support */
#define SUNXI_RST_UART4 0

#define SUNXI_CLK_UART5 0 /* no support */
#define SUNXI_RST_UART5 0


#define SUNXI_IRQ_UART0			(108)  /* 108 uart0 interrupt */
#define SUNXI_IRQ_UART1			(109)  /* 109 uart1 interrupt */
#define SUNXI_IRQ_UART2			(110)  /* 110 uart2 interrupt */
#define SUNXI_IRQ_UART3			(111)  /* 111 uart3 interrupt */
#define SUNXI_IRQ_UART4			(0)  /* no support */
#define SUNXI_IRQ_UART5			(0)  /* no support */
/* base register infomation */
#define SUNXI_UART0_BASE		(0x05000000)
#define SUNXI_UART1_BASE		(0x05000400)
#define SUNXI_UART2_BASE		(0x05000800)
#define SUNXI_UART3_BASE		(0x05000c00)
#define SUNXI_UART4_BASE		(0xffffffff) /* no support */
#define SUNXI_UART5_BASE		(0xffffffff) /* no support */

#define UART_FIFO_SIZE			(256)
#define UART0_GPIO_FUNCTION		(3)
#define UART1_GPIO_FUNCTION		(2)
#define UART2_GPIO_FUNCTION		(2)
#define UART3_GPIO_FUNCTION		(2)
#define UART4_GPIO_FUNCTION		(2) /* no support */
#define UART5_GPIO_FUNCTION		(2) /* no support */

#define UART0_TX	GPIOH(0)
#define UART0_RX	GPIOH(1)

#define UART1_TX	GPIOG(6)
#define UART1_RX	GPIOG(7)

#define UART1_RTX	GPIOG(8)
#define UART1_CTX	GPIOG(9)

#define UART2_TX	GPIOB(0)
#define UART2_RX	GPIOB(1)

#define UART3_TX	GPIOH(4)
#define UART3_RX	GPIOH(5)

#define UART4_TX	GPIOH(4) /* no support */
#define UART4_RX	GPIOH(5) /* no support */

#define UART5_TX	GPIOH(4) /* no support */
#define UART5_RX	GPIOH(5) /* no support */

#endif /*__UART_SUN8IW19_H__  */
