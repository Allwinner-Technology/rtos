/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __PRCM_PLATFORM_H__
#define __PRCM_PLATFORM_H__

#if defined(CONFIG_ARCH_SUN20IW2)
#include "prcm-sun20iw2/prcm.h"
#endif
#if defined(CONFIG_ARCH_SUN300IW1)
#include "prcm-sun300iw1/prcm.h"
#endif

#endif
