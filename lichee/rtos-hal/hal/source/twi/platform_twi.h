/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __PLATFORM_TWI_H__
#define __PLATFORM_TWI_H__

#if defined(CONFIG_ARCH_SUN8IW18P1)
#include "platform/twi_sun8iw18.h"
#endif

#if defined(CONFIG_ARCH_SUN8IW19)
#include "platform/twi_sun8iw19.h"
#endif

#if (defined(CONFIG_ARCH_SUN8IW20) || defined(CONFIG_ARCH_SUN20IW1))
#include "platform/twi_sun8iw20.h"
#endif

#if defined(CONFIG_ARCH_SUN20IW2)
#include "platform/twi_sun20iw2.h"
#endif

#if defined(CONFIG_ARCH_SUN20IW3)
#include "platform/twi_sun20iw3.h"
#endif

#if defined(CONFIG_ARCH_SUN55IW3)
#include "platform/twi_sun55iw3.h"
#endif

#if defined(CONFIG_ARCH_SUN55IW6)
#include "platform/twi_sun55iw6.h"
#endif

#if defined(CONFIG_ARCH_SUN300IW1)
#include "platform/twi_sun300iw1.h"
#endif

#endif /* __PLATFORM_TWI_H__ */
