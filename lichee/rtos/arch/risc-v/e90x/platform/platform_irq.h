/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef __PLATFORM_IRQ_H__
#define __PLATFORM_IRQ_H__

#include "platform.h"

#define PLAT_NON_ROOT_IRQ_CONTROLLER_CNT (PLAT_IRQ_CONTROLLER_CNT - 1)

#ifdef CONFIG_ARCH_RISCV_INTERRUPT_NEST
#define IRQSTACK_BOTTOM_MAGIC	(0x55555555)
#define WORD_SUM (36)
#else
#define WORD_SUM (34)
#endif

#endif /* __PLATFORM_IRQ_H__ */

