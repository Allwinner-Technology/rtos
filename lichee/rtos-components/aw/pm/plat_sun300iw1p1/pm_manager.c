/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#include <stdlib.h>
#include <string.h>
#include <osal/hal_interrupt.h>
#include <errno.h>
#include <pm_adapt.h>
#include <pm_debug.h>
#include <pm_suspend.h>
#include <pm_wakesrc.h>
#include <pm_wakelock.h>
#include <pm_testlevel.h>
#include <pm_devops.h>
#include <pm_syscore.h>
#include <pm_notify.h>
#include <pm_task.h>
#include <pm_platops.h>
#include <pm_subsys.h>
#include <pm_init.h>
#include <pm_rpcfunc.h>
#include <pm_plat.h>
#ifdef CONFIG_COMPONENTS_VIRT_LOG
#include <virt_log.h>
#endif

int pm_trigger_suspend(suspend_mode_t mode)
{
	if (!pm_suspend_mode_valid(mode))
		return -EINVAL;

	return pm_suspend_request(mode);
}

int pm_init(int argc, char **argv)
{
	/* init wakesrc*/
	pm_wakesrc_init();

	/* init wakelock */
	pm_wakelocks_init();

	/* creat mutex*/
	pm_notify_init();

	/* protect Idle/Timer task */
	pm_task_init();

	/* register ops  */
	pm_plat_platops_init();

	/* creat pm_task and register it, then create queue*/
	pm_suspend_init();

#ifdef CONFIG_COMPONENTS_VIRT_LOG
	virt_log_init();
#endif

	return 0;
}

