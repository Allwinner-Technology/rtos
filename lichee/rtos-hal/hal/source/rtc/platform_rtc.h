/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __RTC_PLATFORM_H__
#define __RTC_PLATFORM_H__

#if defined(CONFIG_ARCH_SUN8IW19)
#include "platform/rtc_sun8iw19.h"
#endif
#if defined(CONFIG_ARCH_SUN8IW18P1)
#include "platform/rtc_sun8iw18.h"
#endif
#if defined(CONFIG_ARCH_SUN50IW11)
#include "platform/rtc_sun50iw11.h"
#endif
#if defined(CONFIG_ARCH_SUN20IW1) || defined(CONFIG_ARCH_SUN8IW20)
#include "platform/rtc_sun20iw1.h"
#endif
#if defined(CONFIG_ARCH_SUN20IW2)
#include "platform/rtc_sun20iw2.h"
#endif
#if defined(CONFIG_ARCH_SUN55IW3)
#include "platform/rtc_sun55iw3.h"
#endif
#if defined(CONFIG_ARCH_SUN60IW1)
#include "platform/rtc_sun60iw1.h"
#endif
#if defined(CONFIG_ARCH_SUN55IW6)
#include "platform/rtc_sun55iw6.h"
#endif
#if defined(CONFIG_ARCH_SUN300IW1)
#include "platform/rtc_sun300iw1.h"
#endif

#endif
