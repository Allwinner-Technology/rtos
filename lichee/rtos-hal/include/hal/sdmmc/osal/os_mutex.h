/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef _KERNEL_OS_OS_MUTEX_H_
#define _KERNEL_OS_OS_MUTEX_H_

#if defined(CONFIG_KERNEL_FREERTOS)
#include "FreeRTOS/_os_mutex.h"
#elif defined(CONFIG_RTTKERNEL)
#include "RT-Thread/_os_mutex.h"
#else
#error "No OS defined!"
#endif

#endif /* _KERNEL_OS_OS_MUTEX_H_ */
