/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef __WUPIO_SUN300IW1_H__
#define __WUPIO_SUN300IW1_H__

#define WUP_IO_EN_REG             (0x4a000050)
#define WUP_IO_DEB_CLK_REG        (0x4a000054)
#define WUP_IO_STA_REG            (0x4a000058)
#define WUP_IO_HOLD_REG           (0x4a00005C)
#define WUP_IO_WUP_GEN_REG        (0x4a000060)
#define WUP_IO_WUP_CYC0_REG       (0x4a000064)
#define WUP_IO_WUP_CYC1_REG       (0x4a000068)

#define WUP_IO_DEB_CLK_SET1_SHIFT (28)
#define WUP_IO_DEB_CLK_SET1_MASK  (0xF << WUP_IO_DEB_CLK_SET1_SHIFT)
#define WUP_IO_DEB_CLK_SET0_SHIFT (24)
#define WUP_IO_DEB_CLK_SET0_MASK  (0xF << WUP_IO_DEB_CLK_SET0_SHIFT)
#define WUP_IO_MODE_SHIFT         (16)
#define WUP_IO_DEB_CLK_SEL_SHIFT  (0)
#define WUP_IO_DEB_CYC_OFFSET     (4)
#define WUP_IO_DEB_CYC_SHIFT      (0)
#define WUP_IO_DEB_CYC_VMASK      (0xF)
#define WUP_IO_HOLD_SHIFT         (0)
#define WUP_IO_EN_SHIFT           (0)
#define WUP_IO_GEN_MASK           (0x00000001)

#define SUXNI_IRQ_WUPIO           MAKE_IRQn(186U, 0)
#define WUP_IO_NUN                (8)
#define WUP_IO_MASK               (0x000000FF)

#endif /* __WUPIO_SUN300IW1_H__ */

