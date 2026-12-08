/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __RTC_SUN20IW2_H__
#define __RTC_SUN20IW2_H__

#undef BIT
#define BIT(nr)     (1UL << (nr))

#define SUNXI_RTC_BASE      0x40051000

#include <prcm/platform_prcm.h>
#define SUNXI_RTC_DATA_BASE (PRCM_BASE + 0x200)

#define RTC_CLK_TYPE        HAL_SUNXI_R_CCU
#define RTC_CLK_ID          CLK_SYSRTC32K

#define SUNXI_GIC_START 0
#if defined(CONFIG_ARCH_ARM_CORTEX_M33)
#define SUXNI_IRQ_RTC (SUNXI_GIC_START + 10)
#elif defined(CONFIG_ARCH_RISCV_C906)
#define SUXNI_IRQ_RTC (SUNXI_GIC_START + 26)
#else
#define SUXNI_IRQ_RTC (SUNXI_GIC_START + 11)
#endif

#define SUNXI_RTC_YMD               0x0010

#define SUNXI_RTC_HMS               0x0014

#ifdef CONFIG_ALARM1_USED
#define SUNXI_ALRM_DHMS		      0x0040

#define SUNXI_ALRM_EN                 0x0044
#define SUNXI_ALARM_EN_CNT_EN         BIT(8)

#define SUNXI_ALRM_IRQ_EN             0x0048
#define SUNXI_ALARM_IRQ_EN_CNT_IRQ_EN BIT(0)

#define SUNXI_ALARM_IRQ_STA           0x004c
#define SUNXI_ALARM_IRQ_STA_CNT_IRQ_PEND BIT(0)

#define SUNXI_ALRM_WAKEUP_OUTPUT_EN   BIT(1)
#else
#define SUNXI_ALARM_CNT_TYPE        1
#define SUNXI_ALRM_DAY              0X0020
#define SUNXI_ALRM_COUNTER                      0x0020
#define SUNXI_ALRM_CURRENT                      0x0024
#define SUNXI_ALRM_HMS              0X0024

#define SUNXI_ALRM_EN                           0x0028
#define SUNXI_ALRM_EN_CNT_EN                    BIT(0)

#define SUNXI_ALRM_IRQ_EN                       0x002c
#define SUNXI_ALRM_IRQ_EN_CNT_IRQ_EN            BIT(0)

#define SUNXI_ALRM_IRQ_STA                      0x0030
#define SUNXI_ALRM_IRQ_STA_CNT_IRQ_PEND         BIT(0)

#define SUNXI_ALRM_WAKEUP_OUTPUT_EN             BIT(0)
#endif

#define SUNXI_LOSC_CTRL             0x0000
#define SUNXI_LOSC_CTRL_RTC_ALARM_ACC   BIT(2)
#define SUNXI_LOSC_CTRL_RTC_HMS_ACC     BIT(1)
#define SUNXI_LOSC_CTRL_RTC_YMD_ACC     BIT(0)
#define SUNXI_ALARM_CONFIG                      0x0050

#endif /* __RTC-SUN20IW2_H__ */
