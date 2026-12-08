/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef TRIGGER_MOUDULE_H
#define TRIGGER_MODULE_H

#include <FreeRTOSConfig.h>

#define ARCH_SUPPORT_WATCHPOINT_MAX  2
#define WATCHPOINT_INTIALIZE  0X12345678

enum wp_type {
    WRITE_WATCHPOINT,
    READ_WATCHPOINT,
    ACCESS_WATCHPOINT
};

enum wp_state
{
    WP_FREE,
    WP_BUSY
};

struct watchpoint_status {
    unsigned long       wp_addr;
    enum wp_type type;
    enum wp_state state;
};

struct percpu_watchpoint{
	struct watchpoint_status wp_sta[ARCH_SUPPORT_WATCHPOINT_MAX];
	unsigned int hw_watchpoint;
	unsigned int initialize;
};

int gdb_list_triggers();
void dump_all_watchpoint_info(void);
int gdb_set_hw_watch(unsigned long addr, enum wp_type type);
int gdb_remove_hw_watch(unsigned long addr);

#endif
