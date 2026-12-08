/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __WDT_SUN300IW1_H__
#define __WDT_SUN300IW1_H__

#define WDT_BASE                (0x43031000)

#define WDT_CFG_RESET           (0x0)

#define IRQ_WDG                 MAKE_IRQn(146U, 0)
#define WDT_CCMU_CLK            RST_BUS_RV_WDG

#define WDT_TIMEOUT_MAP_V2

/* watchdog register offset */
#define WDT_IRQ_EN              (WDT_BASE + 0x00)
#define WDT_STA                 (WDT_BASE + 0x04)
#define WDT_CTL                 (WDT_BASE + 0x10)
#define WDT_CFG                 (WDT_BASE + 0x14)
#define WDT_MODE                (WDT_BASE + 0x18)
#define WDT_OUT_CFG             (WDT_BASE + 0x1C)

struct hal_sunxi_wdt {
        volatile u32 irq_en;    //0x00
        volatile u32 sta;       //0x04
        volatile u32 rsl[2];
        volatile u32 ctl;       //0x10
        volatile u32 cfg;       //0x14
        volatile u32 mode;      //0x18
};

#endif /*__WDT_SUN300IW1_H__  */

