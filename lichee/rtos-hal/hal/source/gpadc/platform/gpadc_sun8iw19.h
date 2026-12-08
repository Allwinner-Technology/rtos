/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __GPADC_SUN8IW19_H__
#define __GPADC_SUN8IW19_H__

#define GPADC_BASE 0x05070000
#define SUNXI_GPADC_IRQ 32

#define OSC_24MHZ       (24000000UL)
#define MAX_SR          (100000UL)
#define MIN_SR          (400UL)
#define DEFAULT_SR      (1000UL)
/* voltage range 0~2.3v, unit is uv */
#define VOL_RANGE       (1800000UL)
#define VOL_VALUE_MASK      (0Xfff)
#define COMPARE_LOWDATA   1700000UL
#define COMPARE_HIGDATA   1200000UL

#endif /*__GPADC_SUN8IW19_H__  */
