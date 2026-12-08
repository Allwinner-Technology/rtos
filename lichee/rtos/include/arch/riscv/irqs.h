/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __SUNXI_MACH_IRQS_H_
#define __SUNXI_MACH_IRQS_H_

#ifdef __cplusplus
extern "C" {
#endif

#if defined CONFIG_ARCH_SUN300IW1
#include "sun300iw1/irqs-sun300iw1.h"
#endif

#define NR_IRQS         (SUNXI_IRQ_MAX)

#ifdef __cplusplus
}
#endif

#endif /* __SUNXI_MACH_IRQS_H_ */
