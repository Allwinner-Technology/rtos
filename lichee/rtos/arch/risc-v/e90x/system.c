/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#include <hal_interrupt.h>
#include <compiler.h>

#include "irq_core.h"
#include "clint.h"

#define RV_SOFT_INTERRUPT_ID 3
#define RV_ARCH_TIMER_INTERRUPT_ID 7

__weak void arch_plat_system_init_early(void) { }

void system_init_early(void)
{
	uint32_t irq_num;

	irq_core_init();

	rv_arch_timer_init();

	irq_num = MAKE_IRQn(RV_ARCH_TIMER_INTERRUPT_ID, 0);
	irq_core_request_system_irq(irq_num, (void *)rv_arch_timer_irq_handler, NULL);

	irq_num = MAKE_IRQn(RV_SOFT_INTERRUPT_ID, 0);
	irq_core_set_irq_trigger_type(irq_num, IRQ_TRIGGER_TYPE_EDGE_RISING);
	irq_core_request_system_irq(irq_num, (void *)rv_soft_irq_handler, NULL);

	arch_plat_system_init_early();

}

