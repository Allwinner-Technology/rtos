/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _SYS_XR_UTIL_H_
#define _SYS_XR_UTIL_H_

#include "compiler.h"
#include "sys/interrupt.h"

#if (defined(CONFIG_OS_RTTHREAD) || defined(CONFIG_OS_YUNOS) \
		|| defined(CONFIG_OS_NUTTX) || defined(CONFIG_OS_TINA))

#define sys_abort()	while (1)

#else

#if defined(__CC_ARM)
  #define arch_breakpoint(value)    __breakpoint(value)
#elif defined(__GNUC__)
  #define arch_breakpoint(value)    __asm volatile ("bkpt "#value)
#endif

#define xr_breakpoint arch_breakpoint

#define sys_abort()         \
    do {                    \
        arch_fiq_disable(); \
        arch_breakpoint(0); \
    } while (0)

#define xr_abort sys_abort

#endif

#endif /* _SYS_XR_UTIL_H_ */
