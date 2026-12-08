/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _XR_COMPILER_H_
#define _XR_COMPILER_H_

#if (defined CONFIG_CHIP_XRADIO)

#if defined(__CC_ARM)
/* ARM Compiler */

#define inline		__inline
//#define __inline	__inline
#define __inline__	__inline

#ifndef __always_inline
#define __always_inline	__forceinline
#endif

#ifndef __noinline
#define __noinline
#endif

#ifdef __CHECKER__
# define __iomem	__attribute__((noderef, address_space(2)))
#else
# define __iomem
#endif

#if defined(__GNUC__)
/* ARM Compiler support GNU */
#define __packed	__attribute__((__packed__))
#else
//#define __packed	__packed
#endif
//#define __asm		__asm
//#define __weak	__weak

#elif defined(__GNUC__)
/* GNU Compiler */

#include <sys/cdefs.h>

//#define inline	inline
#define __inline	inline
#define __inline__	inline

#ifdef __always_inline
#undef __always_inline	/* already defined in <sys/cdefs.h> */
#define __always_inline	inline __attribute__((always_inline))
#endif

#ifndef __noinline
#define __noinline	__attribute__((__noinline__))
#endif

#define __packed	__attribute__((__packed__))
#define __asm		asm
#ifndef __weak
#define __weak		__attribute__((weak))
#endif

#ifdef CONFIG_SECTION_ATTRIBUTE_XIP
#define __xip_text      __attribute__((section (".xip_text")))
#define __xip_rodata    __attribute__((section (".xip_rodata")))
#else
#define __xip_text
#define __xip_rodata
#endif

#ifdef CONFIG_SECTION_ATTRIBUTE_NONXIP
#define __nonxip_text   __attribute__((section (".nonxip_text")))
#define __nonxip_rodata __attribute__((section (".nonxip_rodata")))
#define __nonxip_data   __attribute__((section (".nonxip_data")))
#define __nonxip_bss    __attribute__((section (".nonxip_bss")))
#else
#define __nonxip_text
#define __nonxip_rodata
#define __nonxip_data
#define __nonxip_bss
#endif

#ifdef CONFIG_SECTION_ATTRIBUTE_SRAM
#define __sram_text     __attribute__((section (".sram_text")))
#define __sram_rodata   __attribute__((section (".sram_rodata")))
#define __sram_data     __attribute__((section (".sram_data")))
#define __sram_bss      __attribute__((section (".sram_bss")))
#else
#define __sram_text
#define __sram_rodata
#define __sram_data
#define __sram_bss
#endif

#ifdef CONFIG_SECTION_ATTRIBUTE_PSRAM
#define __psram_text    __attribute__((section (".psram_text")))
#define __psram_rodata  __attribute__((section (".psram_rodata")))
#define __psram_data    __attribute__((section (".psram_data")))
#define __psram_bss     __attribute__((section (".psram_bss")))
#else
#define __psram_text
#define __psram_rodata
#define __psram_data
#define __psram_bss
#endif

#else
#error "Compiler not supported."
#endif
#elif defined(CONFIG_OS_TINA)
#include "compiler.h"
#else

#include <sys/cdefs.h>

#define __inline            inline
#define __inline__          inline

#ifndef __noinline
#define __noinline          __attribute__((__noinline__))
#endif

#define __packed            __attribute__((__packed__))
#define __asm               asm
#ifndef __weak
#define __weak              __attribute__((weak))
#endif

#define __xip_text
#define __xip_rodata

#define __nonxip_text
#define __nonxip_rodata
#define __nonxip_data
#define __nonxip_bss

#define __sram_text
#define __sram_rodata
#define __sram_data
#define __sram_bss

#define __psram_text
#define __psram_rodata
#define __psram_data
#define __psram_bss
#endif
#endif /* _XR_COMPILER_H_ */
