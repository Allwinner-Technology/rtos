/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#include <string.h>
#include <hal_osal.h>
#include <hal_atomic.h>
#include <trace_event.h>

unsigned long hal_spin_lock_irqsave(hal_spinlock_t *lock)
{
	unsigned long cpu_sr;

	cpu_sr = freert_spin_lock_irqsave((freert_spinlock_t *)lock);
	if (hal_interrupt_get_nest() == 0)
		hal_thread_scheduler_suspend();
	trace_event_begin(EV_SPIN, "", ARG_PTR(lock), ARG_ULONG_RENAME(flags, cpu_sr));

	return cpu_sr;
}

int hal_spin_lock_init(hal_spinlock_t *lock)
{
    trace_event(EV_SPIN, "init", ARG_PTR(lock));
    memset(lock, 0, sizeof(hal_spinlock_t));
    return HAL_OK;
}

int hal_spin_lock_deinit(hal_spinlock_t *lock)
{
    trace_event(EV_SPIN, "deinit", ARG_PTR(lock));
    return HAL_OK;
}

void hal_spin_unlock_irqrestore(hal_spinlock_t *lock, unsigned long __cpsr)
{
	trace_event_end(EV_SPIN, "", ARG_PTR(lock), ARG_ULONG_RENAME(flags, __cpsr));
	if (hal_interrupt_get_nest() == 0)
		hal_thread_scheduler_resume();
	freert_spin_unlock_irqrestore((freert_spinlock_t *)lock, __cpsr);
}

void hal_spin_lock(hal_spinlock_t *lock)
{
	trace_event_begin(EV_SPIN, "", ARG_PTR(lock));
	freert_spin_lock((freert_spinlock_t *)lock);
}

void hal_spin_unlock(hal_spinlock_t *lock)
{
	trace_event_end(EV_SPIN, "", ARG_PTR(lock));
	freert_spin_unlock((freert_spinlock_t *)lock);
}

unsigned long hal_enter_critical(void)
{
	unsigned long flag = 0;

	trace_event_begin(EV_SYS, "critical");
	if (hal_interrupt_get_nest() == 0) {
#ifndef CONFIG_SMP
		taskENTER_CRITICAL();
#else
		taskENTER_CRITICAL(flag);
#endif
	} else {
		flag = taskENTER_CRITICAL_FROM_ISR();
	}
	return flag;
}

void hal_exit_critical(unsigned long flag)
{
	trace_event_end(EV_SYS, "critical");
	if (hal_interrupt_get_nest() == 0) {
#ifndef CONFIG_SMP
		taskEXIT_CRITICAL();
#else
		taskEXIT_CRITICAL(flag);
#endif
	} else {
		taskEXIT_CRITICAL_FROM_ISR(flag);
	}
}
