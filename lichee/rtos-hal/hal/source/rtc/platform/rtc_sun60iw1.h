/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __RTC_SUN60IW1_H__
#define __RTC_SUN60IW1_H__

#if defined(CONFIG_ARCH_DSP) || defined(CONFIG_ARCH_RISCV)
#include <interrupt.h>

#undef BIT
#define BIT(nr)     (1UL << (nr))

#define SUNXI_RTC_BASE      0x07090000
#define SUNXI_RTC_DATA_BASE     (SUNXI_RTC_BASE+0x100)

#define SUNXI_GIC_START 32

#if defined(CONFIG_ARCH_RISCV_E906)
#define SUXNI_IRQ_RTC  MAKE_IRQn(93, 0)
#else
#define SUXNI_IRQ_RTC (RINTC_IRQ_MASK | 24)
#endif

#define SUNXI_SIMPLIFIED_TIMER      1

#define SUNXI_RTC_YMD               0x0010

#define SUNXI_RTC_HMS               0x0014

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

#define SUNXI_LOSC_CTRL             0x0000
//#define SUNXI_LOSC_CTRL_RTC_ALARM_ACC       BIT(9)
#define SUNXI_LOSC_CTRL_RTC_HMS_ACC     BIT(8)
#define SUNXI_LOSC_CTRL_RTC_YMD_ACC     BIT(7)
#define REG_LOSCCTRL_MAGIC          0x16aa0000
#define REG_CLK32K_AUTO_SWT_EN          BIT(14)
#define REG_CLK32K_AUTO_SWT_BYPASS      BIT(15)
#define RTC_SOURCE_EXTERNAL         0x00000001
#define EXT_LOSC_GSM                0x00000008
#define SUNXI_ALARM_CONFIG                      0x0050
#define SUNXI_ALRM_WAKEUP_OUTPUT_EN             BIT(0)
#endif

#endif /* __RTC-SUN60IW1_H__ */
