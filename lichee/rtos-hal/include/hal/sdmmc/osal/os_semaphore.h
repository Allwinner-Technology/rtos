/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef _KERNEL_OS_OS_SEMAPHORE_H_
#define _KERNEL_OS_OS_SEMAPHORE_H_

#if defined(CONFIG_KERNEL_FREERTOS)
#include "FreeRTOS/_os_semaphore.h"
#elif defined(CONFIG_RTTKERNEL)
#include "RT-Thread/_os_semaphore.h"
#else
#error "No OS defined!"
#endif

#endif /* _KERNEL_OS_OS_SEMAPHORE_H_ */
