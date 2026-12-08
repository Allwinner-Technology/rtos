/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _PM_WAKELOCK_H_
#define _PM_WAKELOCK_H_

#include <hal/aw_list.h>
#include <pm_wakesrc.h>

#ifdef __cplusplus
extern "C" {
#endif

enum pm_wakelock_t {
        PM_WL_TYPE_UNKOWN = 0,
        PM_WL_TYPE_WAIT_ONCE,
        PM_WL_TYPE_WAIT_INC,
        PM_WL_TYPE_WAIT_TIMEOUT,
};

struct wakelock {
	const char *name;
	uint16_t ref;
	uint8_t wrap;
	uint32_t expired;
	enum pm_wakelock_t type;
	pm_wakesrc_mode_t ws_mode;
	pm_wakesrc_t *ws;
	struct list_head node;
	struct list_head timer_node;
};

#define PM_WAKELOCK_USE_GLOBE_CNT
#define OS_WAIT_FOREVER		0xffffffffU

int pm_wakelocks_init(void);
int pm_wakelocks_deinit(void);
void pm_wakelocks_setname(struct wakelock *wl, const char *name);
int  pm_wakelocks_acquire(struct wakelock *wl, enum pm_wakelock_t type, uint32_t timeout);
int  pm_wakelocks_release(struct wakelock *wl);
void pm_wakelock_break_link(void);
void pm_show_wakelocks(uint8_t active);
void pm_wakelock_take_mutex(void);
void pm_wakelock_give_mutex(void);

#ifdef __cplusplus
}
#endif
#endif

