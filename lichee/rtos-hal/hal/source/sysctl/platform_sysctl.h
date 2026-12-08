/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef PLATFORM_SYSCTL_H
#define PLATFORM_SYSCTL_H

#if defined(CONFIG_ARCH_SUN20IW2)
#include "platform/sysctl_sun20iw2.h"
#endif

#if defined(CONFIG_ARCH_SUN300IW1)
#include "platform/sysctl_sun300iw1.h"
#endif

#endif  /*PLATFORM_SYSCTL_H*/
