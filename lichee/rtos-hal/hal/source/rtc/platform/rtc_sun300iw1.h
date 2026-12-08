/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __RTC_SUN300IW1_H__
#define __RTC_SUN300IW1_H__

#undef BIT
#define BIT(nr)     (1UL << (nr))
#define SYSRTC_CFG_MASK(mask, shift)     (mask << shift)

#define SUNXI_RTC_BASE      0x4a000c00

#include <prcm/platform_prcm.h>
#define SUNXI_RTC_DATA_BASE (PRCM_BASE + 0x200)

#define RTC_CLK_TYPE        HAL_SUNXI_AON_CCU
#define RTC_CLK_ID          CLK_RTC_APB

#define SUNXI_GIC_START 0
#ifdef CONFIG_ALARM1_USED
#define SUXNI_IRQ_RTC   MAKE_IRQn((SUNXI_GIC_START + 183), 0)
#else
#define SUXNI_IRQ_RTC   MAKE_IRQn((SUNXI_GIC_START + 182), 0)
#endif

#define SUNXI_RTC_YMD							0x0010

#define SUNXI_RTC_HMS               			0x0014

#ifdef CONFIG_ALARM1_USED
#define SUNXI_ALRM_DHMS							0x0040

#define SUNXI_ALRM_EN							0x0044
#define SUNXI_ALARM_EN_CNT_EN         			BIT(8)

#define SUNXI_ALRM_IRQ_EN						0x0048
#define SUNXI_ALARM_IRQ_EN_CNT_IRQ_EN			BIT(0)

#define SUNXI_ALARM_IRQ_STA						0x004c
#define SUNXI_ALARM_IRQ_STA_CNT_IRQ_PEND		BIT(0)

#define SUNXI_ALRM_WAKEUP_OUTPUT_EN				BIT(1)
#else
#define SUNXI_ALARM_CNT_TYPE					1
#define SUNXI_ALRM_DAY							0X0020
#define SUNXI_ALRM_COUNTER                      0x0020
#define SUNXI_ALRM_CURRENT                      0x0024
#define SUNXI_ALRM_HMS							0X0024

#define SUNXI_ALRM_EN                           0x0028
#define SUNXI_ALRM_EN_CNT_EN                    BIT(0)

#define SUNXI_ALRM_IRQ_EN                       0x002c
#define SUNXI_ALRM_IRQ_EN_CNT_IRQ_EN            BIT(0)

#define SUNXI_ALRM_IRQ_STA                      0x0030
#define SUNXI_ALRM_IRQ_STA_CNT_IRQ_PEND         BIT(0)

#define SUNXI_ALRM_WAKEUP_OUTPUT_EN             BIT(0)
#endif

#define SUNXI_LOSC_CTRL							0x0000
#define SUNXI_LOSC_CTRL_SYSRTC_32K_SEL			SYSRTC_CFG_MASK(3, 3)
#define SUNXI_LOSC_CTRL_LFCLK_SRC_SEL			BIT(2)
#define SUNXI_LOSC_CTRL_RTC_HMS_ACC     		BIT(1)
#define SUNXI_LOSC_CTRL_RTC_YMD_ACC     		BIT(0)
#define SUNXI_ALARM_CONFIG                      0x0050

#define SUNXI_RTC_FRUN_L                        0x0060
#define SUNXI_RTC_FRUN_H                        0x0064

#endif /* __RTC-SUN300IW1_H__ */
