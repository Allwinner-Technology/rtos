/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _TIMEX_H
#define _TIMEX_H

#include <stdint.h>
#include <stddef.h>
#include "csr.h"

typedef unsigned long cycle_count_t;

static inline cycle_count_t get_cycles(void)
{
    return csr_read(CSR_TIME);
}

#ifdef CONFIG_ARCH_RISCV_RV64
static inline uint64_t get_cycles64(void)
{
    return get_cycles();
}
#else
static inline uint32_t get_cycles_high(void)
{
    return csr_read(CSR_TIMEH);
}

static inline uint64_t get_cycles64(void)
{
    uint32_t high, low;

    do
    {
        high = get_cycles_high();
        low = get_cycles();
    } while (high != get_cycles_high());

    return ((uint64_t)high << 32) | low;
}
#endif

#endif /* _TIMEX_H */
