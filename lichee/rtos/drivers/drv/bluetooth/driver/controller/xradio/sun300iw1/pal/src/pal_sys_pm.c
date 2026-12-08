/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */
 
#include "pm_base.h"
#include "pm_devops.h"
#include "pm_task.h"
#include "pm_wakecnt.h"
#include "pm_wakelock.h"
#include "pm_wakesrc.h"
#include "pm_state.h"
#include "pm_subsys.h"
#include "irqs-sun300iw1.h"
#include "pal_dbg_io.h"
#include "pal_sys_pm.h"
#include "pal_irq.h"
#include "errno.h"

extern int btc_resume(pal_suspend_mode_t mode);
extern int btc_suspend_noirq(pal_suspend_mode_t mode);
extern int btc_resume_noirq(pal_suspend_mode_t mode);
static int pal_resume(struct pm_device *dev, suspend_mode_t mode);
static int pal_suspend_noirq(struct pm_device *dev, suspend_mode_t mode);
static int pal_resume_noirq(struct pm_device *dev, suspend_mode_t mode);

static struct pm_devops btc_pm_devops = {
	.suspend_noirq = pal_suspend_noirq,
	.resume_noirq = pal_resume_noirq,
};

static struct pm_device btc_pm_device = {
	.name = "btc",
	.ops = &btc_pm_devops,
};


struct wakelock btc_wakelock = {
	.name = "btc_wakelock",
	.ref = 0,
};

struct wakelock ltask_wakelock = {
	.name = "ltask_wakelock",
	.ref = 0,
};

struct wakelock hcitx_wakelock = {
	.name = "hcitx_wakelock",
	.ref = 0,
};

struct wakelock hcirx_wakelock = {
	.name = "hcirx_wakelock",
	.ref = 0,
};

struct wakelock btc_bb_wakelock = {
	.name = "btc_bb_wakelock",
	.ref = 0,
};

struct pm_wakesrc *btc_wakesrc = NULL;

static struct wakelock *PalPmGetWakelock(pal_wakelock_id_t wl)
{
	struct wakelock *twl = NULL;

	if (PAL_WAKELOCK_ID_MAX >= PAL_WAKELOCK_ID_MAX) {
		return NULL;
	}
	switch (wl) {
	case PAL_WAKELOCK_ID_BTC:
		twl = &btc_wakelock;
		break;
	case PAL_WAKELOCK_ID_LTASK:
		twl = &ltask_wakelock;
		break;
	case PAL_WAKELOCK_ID_HCITX:
		twl = &hcitx_wakelock;
		break;
	case PAL_WAKELOCK_ID_HCIRX:
		twl = &hcirx_wakelock;
		break;
	case PAL_WAKELOCK_ID_BTC_BB:
		twl = &btc_bb_wakelock;
		break;
	default:
		break;
	}
	return twl;
}

static int pal_resume(struct pm_device *dev, suspend_mode_t mode)
{
	btc_resume((suspend_mode_t)mode);
	return 0;
}

static int pal_suspend_noirq(struct pm_device *dev, suspend_mode_t mode)
{
	btc_suspend_noirq((suspend_mode_t)mode);
	return 0;
}

static int pal_resume_noirq(struct pm_device *dev, suspend_mode_t mode)
{
	btc_resume_noirq((suspend_mode_t)mode);
	return 0;
}

int32_t PalPmDevopsRegister(void)
{
#if 0
	if (btc_wakesrc == NULL) {
		btc_wakesrc = pm_wakesrc_register(BTC_SLPTMR_IRQn, "btc_slptmr", PM_WAKESRC_MIGHT_WAKEUP);
		pm_set_wakeirq(btc_wakesrc);
	}
	return pm_devops_register(&btc_pm_device);
#endif
	
	return 0;
}
int32_t PalPmDevopsUnregister(void)
{
#if 0
	if (btc_wakesrc) {
		pm_clear_wakeirq(btc_wakesrc);
		pm_wakesrc_unregister(btc_wakesrc);
		btc_wakesrc = NULL;
	}
	return pm_devops_unregister(&btc_pm_device);
#endif
	
	return 0;
}

int32_t PalPmWakelockAcquire(pal_wakelock_id_t wl)
{
#if 0
	struct wakelock *twl;

	twl = PalPmGetWakelock(wl);
	return pm_wakelocks_acquire(twl, PM_WL_TYPE_WAIT_ONCE, PAL_OS_WAIT_FOREVER);
#endif
	
	return 0;
}

int32_t PalPmWakelockRelease(pal_wakelock_id_t wl)
{
#if 0
	struct wakelock *twl;

	twl = PalPmGetWakelock(wl);
	return pm_wakelocks_release(twl);
#endif
	
	return 0;
}

int32_t PalPmWakelockGetRefer(pal_wakelock_id_t wl)
{
#if 0
	struct wakelock *twl;

	twl = PalPmGetWakelock(wl);
	if(twl == NULL) {
		return -EINVAL;
	}
	return (int32_t)twl->ref;
#endif
	
	return 0;
}

void PalPmWakesrcAcquire(pal_wakesrc_id_t ws)
{
#if 0
	switch (ws) {
	case PAL_WAKESRC_ID_SLPTMR:
		pm_stay_awake(btc_wakesrc);
		break;
	default:
		break ;
	}
#endif
}

void PalPmWakesrcReleaseSleepy(pal_wakesrc_id_t ws)
{
#if 0
	switch (ws) {
	case PAL_WAKESRC_ID_SLPTMR:
		pm_relax(btc_wakesrc, PM_RELAX_SLEEPY);
		break;
	default:
		break ;
	}
#endif
}
void PalPmWakesrcReleaseWakeup(pal_wakesrc_id_t ws)
{
#if 0
	switch (ws) {
	case PAL_WAKESRC_ID_SLPTMR:
		pm_wakecnt_inc(btc_wakesrc);
		break;
	default:
		break ;
	}
#endif
}

int32_t PalPmTaskRegister(pal_task_handle_t handle)
{
#if 0
	return pm_task_register(handle, PM_TASK_TYPE_BT);
#endif
	
	return 0;
}

int32_t PalPmTaskUnregister(pal_task_handle_t handle)
{
#if 0
	return pm_task_unregister(handle);
#endif
	
	return 0;
}

int32_t PalPmIsHostReady(void)
{
#if 0
	if (pm_subsys_check_in_status(PM_SUBSYS_STATUS_NORMAL) & (1 << PM_SUBSYS_ID_RISCV)) {
		return 1;
	}
	return 0;
#endif
	
	return 1;
}

int32_t PalPmGetInterval(pal_pm_interval_t *interval)
{
#if 0
	if(pm_moment_has_been_recorded(PM_MOMENT_IRQ_DISABLE) &&
	   pm_moment_has_been_recorded(PM_MOMENT_SUSPEND_NOIRQ_END) &&
	   pm_moment_has_been_recorded(PM_MOMENT_ENTER_WFI) &&
	   pm_moment_has_been_recorded(PM_MOMENT_EXIT_WFI) &&
	   pm_moment_has_been_recorded(PM_MOMENT_RESUME_NOIRQ_BEGIN) &&
	   pm_moment_has_been_recorded(PM_MOMENT_IRQ_ENABLE)) {
		interval->suspend_noirq_interval = pm_moment_interval_us(PM_MOMENT_IRQ_DISABLE, PM_MOMENT_SUSPEND_NOIRQ_END);
		interval->enter_standby_interval = pm_moment_interval_us(PM_MOMENT_SUSPEND_NOIRQ_END, PM_MOMENT_ENTER_WFI);
		interval->exit_standby_interval = pm_moment_interval_us(PM_MOMENT_EXIT_WFI, PM_MOMENT_RESUME_NOIRQ_BEGIN);
		interval->resume_noirq_interval = pm_moment_interval_us(PM_MOMENT_RESUME_NOIRQ_BEGIN, PM_MOMENT_IRQ_ENABLE);
		return 1;
	}
	return 0;
#endif
	
	return 0;
}

void PalPmClearInterval(void)
{
	(void)PalPmGetWakelock;
	(void)btc_pm_device;
	(void)pal_resume;
#if 0
	pm_moment_clear(0xFFFFFFFF);
#endif
}
