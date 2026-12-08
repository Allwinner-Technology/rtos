/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __RTC_SUN50IW11_H__
#define __RTC_SUN50IW11_H__

#define BIT(nr)     (1UL << (nr))

/* config for DSP */
#if defined(CONFIG_CORE_DSP0)
#define SUNXI_RTC_BASE		(0x07090000)
#define SUNXI_RTC_DATA_BASE	(SUNXI_RTC_BASE + 0x100)

#define RTC_DM_REG0 (SUNXI_RTC_BASE + (0x4 * 0))
#define RTC_DM_REG1 (SUNXI_RTC_BASE + (0x4 * 1))
#define RTC_DM_REG2 (SUNXI_RTC_BASE + (0x4 * 2))
#define RTC_DM_REG3 (SUNXI_RTC_BASE + (0x4 * 3))
#define RTC_DM_REG4 (SUNXI_RTC_BASE + (0x4 * 4))
#define RTC_DM_REG5 (SUNXI_RTC_BASE + (0x4 * 5))
#define RTC_DM_REG6 (SUNXI_RTC_BASE + (0x4 * 6))
/* rtc domain record reg */
#define RTC_RECORD_REG   (RTC_DM_REG3)
#define START_OS_REG     (RTC_DM_REG2)
#endif /* CONFIG_CORE_DSP0 */

#endif /* __RTC-SUN50IW11_H__ */
