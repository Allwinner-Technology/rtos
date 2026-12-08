/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef __WDG_SUN8IW20_H__
#define __WDG_SUN8IW20_H__

#if defined(CONFIG_ARCH_RISCV_C906)
#define WDT_BASE                0x06011000
#elif defined(CONFIG_CORE_DSP0)
#define WDT_BASE                0x01701000
#else
#define WDT_BASE                0x020500A0
#endif

#endif /*__WDG_SUN8IW20_H__  */
