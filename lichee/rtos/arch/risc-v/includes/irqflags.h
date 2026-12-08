/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _RISCV_IRQFLAGS_H
#define _RISCV_IRQFLAGS_H

#include "csr.h"

static inline unsigned long riscv_arch_local_save_flags(void)
{
    return csr_read(CSR_MSTATUS);
}

static inline int riscv_irqs_disabled_flags(unsigned long flags)
{
    return !(flags & SR_MIE);
}

static inline int riscv_irqs_disabled(void)
{
    return riscv_irqs_disabled_flags(riscv_arch_local_save_flags());
}

static inline void riscv_local_irq_enable(void)
{
    csr_set(CSR_MSTATUS, SR_MIE);
}

static inline void riscv_local_irq_disable(void)
{
    csr_clear(CSR_MSTATUS, SR_MIE);
}

static inline unsigned long riscv_local_irq_save(void)
{
    return csr_read_clear(CSR_MSTATUS, SR_MIE);
}

static inline void riscv_local_irq_restore(unsigned long flags)
{
    csr_set(CSR_MSTATUS, flags & SR_MIE);
}

static inline void riscv_wait_for_interrupt(void)
{
    __asm__ __volatile__("wfi \n:::memory");
}

#endif /* _RISCV_IRQFLAGS_H */
