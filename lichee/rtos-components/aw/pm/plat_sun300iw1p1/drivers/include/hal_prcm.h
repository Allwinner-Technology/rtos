/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _STANDBY_HAL_PRCM_H_
#define _STANDBY_HAL_PRCM_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <hal_def.h>

#define PRCM                          (0x4A000000)
#define LPCLK_CTRL                    (0x0000)
#define SYS_32K_CLK_SEL_SHIFT         (24)
#define SYS_32K_CLK_SEL_VMASK         (0x1U)
#define RCOSC_CALIB_REG0              (0x000C)
#define RCO_WUP_TIME_EN_SHIFT         (16)
#define RCO_WUP_TIME_EN_VMASK         (0x1U)
#define RCOSC_CALIB_REG1              (0x0010)
#define RCO_WUP_MODE_SEL_SHIFT        (0)
#define RCO_WUP_MODE_SEL_VMASK        (0x1U)
#define RESET_CTRL                    (0x001C)
#define RCCAL_RSTN_SHIFT              (0)
#define RCCAL_RSTN_VMASK              (0x1U)
#define RTC_WAKEUP_TIMER_RSTN_SHIFT   (1)
#define RTC_WAKEUP_TIMER_RSTN_VMASK   (0x1U)
#define RTC_RTC_WDG_RSTN_SHIFT        (3)
#define RTC_RTC_WDG_RSTN_VMASK        (0x1U)
#define DCXO_EN_DLY_CNT_REG           (0x0104)
#define DCXO_EN_DLY_CNT_SHIFT         (0)
#define DCXO_EN_DLY_CNT_VMASK         (0xFFU)
#define BOOT_FLAG_REG                 (0x01C0)
#define BOOT_ADDR_REG                 (0x01C0)
#define PRCM_SYS_PRIV0                (0x0200)
#define PRCM_RTOS_PARTITION_SHIFT     (6)
#define PRCM_RTOS_PARTITION_VMASK     (0x1U)
#define RTC_WAKEUP_IO_STA             (0x0058)
#define PWR_EN_CFG                    (0x0070)
#define PWR_EN2_WAKE_MODE_MASK        (0x3 << 26)
#define PWR_EN2_MODE_WAKEUP_IO_MASK   (0x1 << 26)
#define PWR_EN0_PULL_MASK             (0x3 << 16)
#define PWR_EN1_PULL_MASK             (0x3 << 18)
#define PWR_EN2_PULL_MASK             (0x3 << 20)
#define PWR_EN2_PULL_UP_MASK          (0x1 << 20)
#define PWR_EN0_DRV_MASK              (0x3 << 0)
#define PWR_EN1_DRV_MASK              (0x3 << 2)
#define PWR_EN2_DRV_MASK              (0x3 << 4)
#define RTC_IO_HOLD_CTRL              (0x005C)

#ifdef __cplusplus
}
#endif
#endif /* _STANDBY_HAL_PRCM_H_ */

