/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef __WUPTIMER_SUN300IW1_H__
#define __WUPTIMER_SUN300IW1_H__

#define SUNXI_WUPTIMER_BASE       (0x4A000400)
#define WUP_TMR_CTRL_REG          (SUNXI_WUPTIMER_BASE + 0x0000)
#define WUP_TMR_VAL_REG           (SUNXI_WUPTIMER_BASE + 0x0004)
#define WUP_TMR_EN_MASK           (1 << 31)
#define WUP_TMR_IRQ_PEND_MASK     (1 << 31)
#define WUP_TMR_INTV_VALUE_MASK   (0x7FFFFFFF)
#define SUXNI_IRQ_WUPTIMER        MAKE_IRQn(181U, 0)
#define WUPTIMER_WAKEUP_MASK      (1 << 0)

#endif /* __WUPTIMER_SUN300IW1_H__ */

