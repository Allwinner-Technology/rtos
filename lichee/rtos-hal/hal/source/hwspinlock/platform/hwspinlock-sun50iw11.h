/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __HWSPINLOCK_SUN50IW11_H__
#define __HWSPINLOCK_SUN50IW11_H__

/* config for DSP */
#if defined(CONFIG_CORE_DSP0)
#include <hal_prcm.h>

#define SPIN_LOCK_BASE		(0x03004000)
#define RST_HWSPINLOCK		RST_SPINLOCK
#define CLK_HWSPINLOCK		CLK_BUS_SPINLOCK

/* for prcm and ccmu compatibility */
#define HAL_CLK_PERIPH_SPINLOCK	CCU_MOD_CLK_SPINLOCK
#endif /* CONFIG_CORE_DSP0 */

#endif /*__HWSPINLOCK_SUN50IW11_H__  */
