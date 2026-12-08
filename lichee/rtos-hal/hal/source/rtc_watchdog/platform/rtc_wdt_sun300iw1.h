/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __RTC_WDT_SUN300IW1_H__
#define __RTC_WDT_SUN300IW1_H__

#define SUNXI_RTC_WDG_BASE         (0x4A001000)
#define RTC_WDG_IRQ_EN_REG         (SUNXI_RTC_WDG_BASE + 0x0000)
#define RTC_WDG_IRQ_STA_REG        (SUNXI_RTC_WDG_BASE + 0x0004)
#define RTC_WDG_SRST_REG           (SUNXI_RTC_WDG_BASE + 0x0008)
#define RTC_WDG_CTRL_REG           (SUNXI_RTC_WDG_BASE + 0x0010)
#define RTC_WDG_CFG_REG            (SUNXI_RTC_WDG_BASE + 0x0014)
#define RTC_WDG_MODE_REG           (SUNXI_RTC_WDG_BASE + 0x0018)
#define RTC_WDG_OUTPUT_CFG_REG     (SUNXI_RTC_WDG_BASE + 0x001C)
#define RTC_WDG_VERISCV_REG        (SUNXI_RTC_WDG_BASE + 0x0020)

#define RTC_WDG_KEY_FIELD_16AA   (0x16AA << 16)
#define RTC_WDG_KEY_FIELD_0A57   (0x0A57 << 1)
#define RTC_WDG_CLK_SEL_SHIFT         (8U)
#define RTC_WDG_CLK_SEL_VMASK         (0x1U)
#define RTC_WDG_RST_MODE_SHIFT        (0U)
#define RTC_WDG_RST_MODE_VMASK        (0x3U)
#define RTC_WDG_INTERVAL_SHIFT         (4U)
#define RTC_WDG_INTERVAL_VMASK         (0x3FFU)
#define RTC_WDG_EN_SHIFT               (0U)
#define RTC_WDG_EN_VMASK               (0x1U)
#define RTC_WDG_RESTART_SHIFT          (0U)
#define RTC_WDG_RESTART_VMASK          (0x1U)
#define RTC_WDG_SRST_EN_SHIFT          (0U)
#define RTC_WDG_SRST_EN_VMASK          (0x1U)
#define RTC_WDG_IRQ_EN_MASK            (0x00000001)
#define RTC_WDG_IRQ_STA_MASK           (0x00000001)

#define SUNXI_IRQ_RTC_WDG              MAKE_IRQn(184U, 0)

typedef int (*rtc_wdg_callback_t)(void);

typedef enum {
	RTC_WDG_CLK_32000 = 0U,
	RTC_WDG_CLK_32768,
	RTC_WDG_CLK_MAX,
} RTC_WDG_Clk_t;

typedef enum {
	RTC_WDG_MODE_RST_SYS   = 1U,
	RTC_WDG_MODE_INTERRUPT = 2U,
	RTC_WDG_MODE_MAX,
} RTC_WDG_Mode_t;

typedef struct {
	uint32_t period;
	RTC_WDG_Clk_t clksel;
	RTC_WDG_Mode_t mode;
	rtc_wdg_callback_t callback;
}rtc_wdg_cfg_t;
#endif /*__RTC_WDT_SUN300IW1_H__  */

