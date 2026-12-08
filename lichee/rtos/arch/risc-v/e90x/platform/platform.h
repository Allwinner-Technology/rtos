/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef _E90X_PLATFORM_H_
#define _E90X_PLATFORM_H_

#ifdef CONFIG_ARCH_SUN55IW3
#include "platform_sun55iw3.h"
#endif

#ifdef CONFIG_ARCH_SUN60IW1
#include "platform_sun60iw1.h"
#endif

#ifdef CONFIG_ARCH_SUN55IW6
#include "platform_sun55iw6.h"
#endif

#ifdef CONFIG_ARCH_SUN300IW1
#include "platform_sun300iw1.h"
#endif

#define PLAT_SYSMAP_BASE_ADDR (PLAT_TCIP_BASE_ADDR + 0xFFFF000)

#endif /* _E90X_PLATFORM_H_ */

