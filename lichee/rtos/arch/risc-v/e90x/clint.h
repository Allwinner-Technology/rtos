/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef __RV_CLINT_H__
#define __RV_CLINT_H__

#include <stdint.h>

/* RISC-V CLINT register offset */
#define CLINT_MSIP_REG_OFF 0x0000
#define CLINT_MTIMECMPLO_REG_OFF 0x4000
#define CLINT_MTIMECMPHI_REG_OFF 0x4004
#define CLINT_MTIMELO_REG_OFF 0xBFF8
#define CLINT_MTIMEHI_REG_OFF 0xBFFC

unsigned int rv_get_arch_counter_clk_freq(void);
uint64_t rv_read_arch_counter(void);

void rv_arch_timer_init(void);
void rv_arch_timer_set_compare_value(uint64_t value);
uint64_t rv_arch_timer_get_compare_value(void);

void rv_trigger_soft_interrupt(void);

void rv_arch_timer_irq_handler_non_vec_mode(void);
void rv_soft_irq_handler_non_vec_mode(void);

void rv_arch_timer_irq_handler(void);
void rv_soft_irq_handler(void);

#if defined(CONFIG_COMPONENTS_PM)
int clint_pm_init(void);
#endif
#endif /* __RV_CLINT_H__ */