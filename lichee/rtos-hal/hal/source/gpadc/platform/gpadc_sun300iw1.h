/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __GPADC_SUN300IW1_H__
#define __GPADC_SUN300IW1_H__

#if defined(CONFIG_ARCH_RISCV)
#include <interrupt.h>
#include <hal_interrupt.h>

#define SUNXI_GPADC_IRQ	MAKE_IRQn(73, 0)
#define GPADC_BASE	    0x42009000
#define GPADC_THS_OFFSET (0x400)
#define THS_EN_REG      (0x04)
#define THS_ADC_LDO_EN	(1 << 16)
#define OSC_24MHZ       (24000000UL)
#define MAX_SR          (100000UL)
#define MIN_SR          (400UL)
#define DEFAULT_SR      (1000UL)
#define DEFAULT_TACQ    (500UL) //us

/* voltage range 0~1.8v, unit is uv */
#define VOL_RANGE       (1800000UL)
#define VOL_VALUE_MASK      (0xfff)
#define COMPARE_LOWDATA   0
#define COMPARE_HIGDATA   1800000UL

/* Applicable to sun300iw1 platform only*/
#define PMU_RTC_BASE 0x4A000800
#define PMU_TEST_REG (0x50)
#define VBATDIV_EN (1 << 16)
#define VBAT_CHANNEL 4

#endif /* CONFIG_ARCH_RISCV */

#endif /* __GPADC_SUN300IW1_H__ */
