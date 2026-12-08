/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __GPADC_SUN20IW2_H__
#define __GPADC_SUN20IW2_H__

#if defined(CONFIG_ARCH_RISCV_C906)
#define SUNXI_GPADC_IRQ	137
#elif defined(CONFIG_ARCH_DSP)
#define SUNXI_GPADC_IRQ	122
#else
#define SUNXI_GPADC_IRQ	121
#endif

#define GPADC_BASE      0x4004a000
#define GPADC_CLOCK     (20000000UL)
#define OSC_24MHZ       (1000000UL)
#define MAX_SR          (1000000UL)
#define MIN_SR          (400UL)
#define DEFAULT_SR      (50000UL)
/* voltage range 0~2.5v, unit is uv */
#define VOL_RANGE       (2500000UL)
#define VOL_VALUE_MASK      (0Xfff)
#define COMPARE_LOWDATA   1700000UL
#define COMPARE_HIGDATA   1200000UL
#define POWER_PROTECT_LOWDATA   1000000UL
#define POWER_PROTECT_HIGDATA   1100000UL

#endif /* __GPADC_SUN20IW2_H__ */
