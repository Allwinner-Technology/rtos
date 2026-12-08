/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#include <include/pm_base.h>
#include <include/pm_devops.h>
#include <include/pm_task.h>
#include <include/pm_wakecnt.h>
#include <include/pm_wakelock.h>
#include <include/pm_wakesrc.h>
#include <include/pm_state.h>
#include <include/pm_subsys.h>
#include <osal/hal_timer.h>

/* wakesrc */
pm_wakesrc_t *pm_wakesrc_register(const int irq, const char *name)
{
	return NULL;
}

int pm_wakesrc_unregister(pm_wakesrc_t *ws)
{
	return 0;
}

void pm_wakesrc_stay_awake(pm_wakesrc_t *ws)
{

}

void pm_wakesrc_relax(pm_wakesrc_t *ws, pm_relax_type_t type)
{

}

void pm_wakesrc_set_mode(pm_wakesrc_t *ws, pm_wakesrc_mode_t mode)
{

}

/* wakelock */
int  pm_wakelocks_acquire(struct wakelock *wl, enum pm_wakelock_t type, uint32_t timeout)
{
	return 0;
}
int  pm_wakelocks_release(struct wakelock *wl)
{
	return 0;
}

/* task */
int pm_task_register(TaskHandle_t xHandle, pm_task_type_t type)
{
	return 0;
}

int pm_task_unregister(TaskHandle_t xHandle)
{
	return 0;
}

/* devops */
int pm_devops_register(struct pm_device *dev)
{
	return 0;
}

int pm_devops_unregister(struct pm_device *dev)
{
	return 0;
}
