/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __PLATFORM_TIMER_H__
#define __PLATFORM_TIMER_H__

#if defined(CONFIG_ARCH_SUN8IW18P1)
#include "platform/timer_sun8iw18.h"
#endif

#if defined(CONFIG_ARCH_SUN8IW19)
#include "platform/timer_sun8iw19.h"
#endif

#if defined(CONFIG_ARCH_SUN20IW1)
#include "platform/timer_sun20iw1.h"
#endif

#if defined(CONFIG_ARCH_SUN8IW20)
#include "platform/timer_sun8iw20.h"
#endif

#if defined(CONFIG_ARCH_SUN20IW2)
#include "platform/timer_sun20iw2.h"
#endif

#if defined(CONFIG_ARCH_SUN55IW3)
#include "platform/timer_sun55iw3.h"
#endif

#if defined(CONFIG_ARCH_SUN55IW6)
#include "platform/timer_sun55iw6.h"
#endif

#if defined(CONFIG_ARCH_SUN60IW1)
#include "platform/timer_sun60iw1.h"
#endif

#if defined(CONFIG_ARCH_SUN300IW1)
#include "platform/timer_sun300iw1.h"
#endif

#endif /* __PLATFORM_TIMER_H__ */
