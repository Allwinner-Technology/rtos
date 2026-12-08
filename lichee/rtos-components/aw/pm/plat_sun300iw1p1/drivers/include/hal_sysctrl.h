/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _STANDBY_HAL_SYSCTRL_H_
#define _STANDBY_HAL_SYSCTRL_H_

#ifdef __cplusplus
extern "C" {
#endif

#define SYSCTRL                     (0x43000000)
#define SRAM_CTRL_REG               (0x0004)
#define SRAM_BMODE_CTRL_SHIFT       (24)
#define SRAM_BMODE_CTRL_VMASK       (0x1U)
#define SRAM_LA_MODE_CTRL_SHIFT     (0)
#define SRAM_LA_MODE_CTRL_VMASK     (0x1U)
#define EXT_DDR_RES_CTRL_REG        (0x164)
#define RES_TRIM_KEY_FIELD          (6449)
#define RES_240_TRIM_MASK           (0xFFFF)
#define INT_USB_RES_CTRL_REG        (0x178)
#define USB_RES_TRIM_MASK           (0xFF)
#define INT_CSI_RES_CTRL_REG        (0x17C)
#define CSI_RES_TRIM_MASK           (0xFF)

#define SYSRTC_CTRL_REG             (0x4a000c00)
#define SYSRTC_CLK_SRC_MASK         (0x7)
#define SYSRTC_LFCLK_SRC_SEL_SHIFT  (2)
#define SYSRTC_RCOSC_CAL_MASK       (0x1)
#define SYSRTC_RCOSC_CAL_SHIFT      (8)

#ifdef __cplusplus
}
#endif
#endif /* _STANDBY_HAL_SYSCTRL_H_ */

