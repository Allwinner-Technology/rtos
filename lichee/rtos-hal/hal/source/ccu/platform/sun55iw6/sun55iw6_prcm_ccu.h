/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */



#ifndef __SUN55IW6_PRCM_CCU_H__
#define __SUN55IW6_PRCM_CCU_H__

#define PRCM_CCU_REG_BASE      0x7010000  /* PRCM_BASE */

enum sun55iw6_prcm_ccu_clk_id
{
	CLK_PRCM_AHBS_BUS,
	//CLK_PRCM_APBS0_BUS,
	CLK_PRCM_APBS1_BUS,
	CLK_PRCM_APBS1_DIV,
	CLK_PRCM_R_SPI_FUNC,
	//CLK_PRCM_R_SPI_FUNC_MUX,
	//CLK_PRCM_R_SPI_FUNC_DIV,
	//CLK_PRCM_R_SPI_FUNC_GATE,
	CLK_PRCM_R_SPI_BUS,
	CLK_PRCM_R_UART0_BUS,
	CLK_PRCM_R_UART1_BUS,
};

/* provide some legacy macro to be compatible with legacy code  */
#define CLK_R_UART0 CLK_PRCM_R_UART0_BUS
#define CLK_R_UART1 CLK_PRCM_R_UART1_BUS

#if 0
#define CLK_R_TIMER0		0
#define CLK_R_TIMER1		1
#define CLK_R_TIMER2		2
#define CLK_R_TIMER3		3
#define CLK_R_TIMER		4
#define CLK_R_TWD		5
#define CLK_R_PWM		6
#define CLK_R_BUS_PWM		7
#define CLK_R_SPI		8
#define CLK_R_BUS_SPI		9
#define CLK_R_MBOX		10
#define CLK_R_UART1		11
#define CLK_R_UART0		12
#define CLK_R_TWI1		13
#define CLK_R_TWI0		14
#define CLK_R_PPU		15
#define CLK_R_TZMA		16
#define CLK_R_CPUS_BIST		17
#define CLK_R_IRRX		18
#define CLK_R_BUS_IRRX		19
#define CLK_RTC			20
#define CLK_R_CPUCFG		21
#define CLK_R_AHB 		22
#define CLK_R_APBS0		23
#define CLK_R_APBS1		24

#define CLK_R_NUMBER		(CLK_R_APBS1 + 1)
#endif

enum sun55iw6_prcm_ccu_rst_id
{
	RST_PRCM_RV_MSGBOX_BUS,
	RST_PRCM_R_SPI_BUS,
	RST_PRCM_R_UART0_BUS,
	RST_PRCM_R_UART1_BUS,
};

/* provide some legacy macro to be compatible with legacy code  */
#define RST_BUS_R_UART0 RST_PRCM_R_UART0_BUS
#define RST_BUS_R_UART1 RST_PRCM_R_UART1_BUS

#if 0
#define RST_BUS_R_TIMER		0
#define RST_BUS_R_PWM		1
#define RST_BUS_R_SPI		2
#define RST_BUS_R_MBOX		3
#define RST_BUS_R_UART1		4
#define RST_BUS_R_UART0		5
#define RST_BUS_R_TWI1		6
#define RST_BUS_R_TWI0		7
#define RST_BUS_R_IRRX		8
#define RST_BUS_RTC		9
#define RST_BUS_R_CPUCFG	10

#define RST_R_BUS_NUMBER   (RST_BUS_R_CPUCFG + 1)
#endif

#endif
