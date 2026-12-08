/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#include <stdlib.h>
#include <string.h>
#include <osal/hal_interrupt.h>
#include <errno.h>

#include "pm_base.h"
#include "pm_debug.h"
#include "pm_suspend.h"
#include "pm_wakesrc.h"
#include "pm_wakelock.h"

#undef  PM_DEBUG_MODULE
#define PM_DEBUG_MODULE  PM_DEBUG_BASE

struct pm_wakeup_ops *pm_wakeup_ops = NULL;
static unsigned int wakeup_timer_ms;

static const char *const_mode_string[] = {
	"PM_MODE_ON",
	"PM_MODE_SLEEP",
	"PM_MODE_STANDBY",
	"PM_MODE_HIBERNATION",
	"PM_MODE_INVALID",
};

const char *pm_mode2string(int mode)
{
	if (pm_suspend_mode_valid(mode))
		return const_mode_string[mode];
	else
		return const_mode_string[PM_MODE_MAX];
}

int pm_set_wakeup_timer_ms(unsigned int ms)
{
	wakeup_timer_ms = ms;
	return 0;
}

