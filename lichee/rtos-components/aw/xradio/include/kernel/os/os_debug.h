/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */

#ifndef _KERNEL_XR_OS_DEBUG_H_
#define _KERNEL_XR_OS_DEBUG_H_

#include <sys/types.h>
#include <sys/xr_util.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "FreeRTOS.h"
#include "portmacro.h"
#include "irqs.h"
#ifdef CONFIG_ARCH_ARM_CORTEX_M33
//#include "core_cm33.h"
#include "arch/arm/mach/platform.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define XR_OS_DBG_ON           0
#define XR_OS_WRN_ON           1
#define XR_OS_ERR_ON           1
#define XR_OS_ABORT_ON         0

#define XR_OS_HANDLE_CHECK     1
#define XR_OS_RESOURCE_TRACE   0 /* trace OS resource or not */

#define XR_OS_SYSLOG       printf
#define XR_OS_ABORT()      sys_abort()
#define XR_OS_PANIC()      exception_panic(__FILE__, __func__, __LINE__)

/* Define (sn)printf formatters for some types */
#if (defined(CONFIG_DRIVER_V821) || defined(CONFIG_DRIVERS_V821_USE_SIP_WIFI))
#define XR_OS_BASETYPE_F   "d"
#else
#define XR_OS_BASETYPE_F   "ld"
#endif
#define XR_OS_HANDLE_F     "p"

#ifdef CONFIG_ARCH_RISCV_RV64
#define XR_OS_TIME_F       "lu"
#else
#define XR_OS_TIME_F       "u"
#endif

#define XR_OS_LOG(flags, fmt, arg...)  \
    do {                               \
        if (flags)                     \
            XR_OS_SYSLOG(fmt, ##arg);  \
    } while (0)

#define XR_OS_DBG(fmt, arg...)     XR_OS_LOG(XR_OS_DBG_ON, "[os] "fmt, ##arg)
#define XR_OS_WRN(fmt, arg...)     XR_OS_LOG(XR_OS_WRN_ON, "[os W] "fmt, ##arg)
#define XR_OS_ERR(fmt, arg...)                         \
    do {                                               \
        XR_OS_LOG(XR_OS_ERR_ON, "[os E] %s():%d, "fmt, \
               __func__, __LINE__, ##arg);             \
        if (XR_OS_ABORT_ON)                            \
            XR_OS_ABORT();                             \
    } while (0)

#define XR_OS_HANDLE_ASSERT(exp, handle)                 \
    if (XR_OS_HANDLE_CHECK && !(exp)) {                  \
        XR_OS_ERR("handle %"XR_OS_HANDLE_F"\n", handle); \
        return XR_OS_E_PARAM;                            \
    }

#ifdef __cplusplus
}
#endif

#endif /* _KERNEL_XR_OS_DEBUG_H_ */
