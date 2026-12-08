/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __MSGBOX_PLATFORM_H__
#define __MSGBOX_PLATFORM_H__

#if defined(CONFIG_ARCH_SUN50IW11)
#include "platform/msgbox-sun50iw11.h"
#endif

#if defined(CONFIG_ARCH_SUN8IW20)
#include "platform/msgbox-sun8iw20.h"
#endif

#if defined(CONFIG_ARCH_SUN20IW3)
#include "platform/msgbox-sun20iw3.h"
#endif

#if defined(CONFIG_ARCH_SUN20IW2)
#include "platform/msgbox-sun20iw2.h"
#endif

#if defined(CONFIG_ARCH_SUN55IW3)
#include "platform/msgbox-sun55iw3.h"
#endif

#if defined(CONFIG_ARCH_SUN60IW1)
#include "platform/msgbox-sun60iw1.h"
#endif

#if defined(CONFIG_ARCH_SUN55IW6)
#include "platform/msgbox-sun55iw6.h"
#endif

#if defined(CONFIG_ARCH_SUN300IW1)
#include "platform/msgbox-sun300iw1.h"
#endif

#endif /* __MSGBOX_PLATFORM_H__ */
