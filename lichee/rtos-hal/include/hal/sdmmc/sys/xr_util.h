/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _SYS_XR_UTIL_H_
#define _SYS_XR_UTIL_H_

#include "compiler.h"
#include "sys/interrupt.h"

#ifdef __CONFIG_OS_RTTHREAD
	/*#define sys_abort()	while (1)*/
#else

#if defined(__CC_ARM)
  #define arch_breakpoint(value)    __breakpoint(value)
#elif defined(__GNUC__)
  #define arch_breakpoint(value)    __asm volatile ("bkpt "#value)
#endif

#define xr_breakpoint arch_breakpoint

#ifndef sys_abort
#define sys_abort()         \
    do {                    \
        arch_fiq_disable(); \
        arch_breakpoint(0); \
    } while (0)
#endif

#define xr_abort sys_abort


#endif

#endif /* _SYS_XR_UTIL_H_ */
