/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef _KERNEL_OS_OS_CPUUSAGE_H_
#define _KERNEL_OS_OS_CPUUSAGE_H_

#ifdef __CONFIG_OS_FREERTOS
#include "_cpuusage.h"
#else
#error "No OS defined!"
#endif

#endif /* _KERNEL_OS_OS_CPUUSAGE_H_ */
