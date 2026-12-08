/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __GPADC_SUN20IW3_H__
#define __GPADC_SUN20IW3_H__

#define SUNXI_GPADC_IRQ	73
#define GPADC_BASE	0x02009000
#define OSC_24MHZ       (24000000UL)
#define MAX_SR          (100000UL)
#define MIN_SR          (400UL)
#define DEFAULT_SR      (1000UL)

/* voltage range 0~1.8v, unit is uv */
#define VOL_RANGE       (1800000UL)
#define VOL_VALUE_MASK      (0xfff)
#define COMPARE_LOWDATA   1800000UL
#define COMPARE_HIGDATA   0

#endif /* __GPADC_SUN20IW3_H__ */
