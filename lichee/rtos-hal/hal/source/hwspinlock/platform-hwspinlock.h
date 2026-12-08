/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __HWSPINLOCK_PLATFORM_H__
#define __HWSPINLOCK_PLATFORM_H__

#if defined(CONFIG_ARCH_SUN50IW11)
#include "platform/hwspinlock-sun50iw11.h"
#endif

#if defined(CONFIG_ARCH_SUN8IW20)
#include "platform/hwspinlock-sun8iw20.h"
#endif

#if defined(CONFIG_ARCH_SUN20IW2)
#include "platform/hwspinlock-sun20iw2.h"
#endif

#if defined(CONFIG_ARCH_SUN55IW3)
#include "platform/hwspinlock-sun55iw3.h"
#endif

#if defined(CONFIG_ARCH_SUN55IW6)
#include "platform/hwspinlock-sun55iw6.h"
#endif

#if defined(CONFIG_ARCH_SUN300IW1)
#include "platform/hwspinlock-sun300iw1.h"
#endif


#endif /* __HWSPINLOCK_PLATFORM_H__ */
