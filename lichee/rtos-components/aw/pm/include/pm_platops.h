/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _PM_PLATOPS_H_
#define _PM_PLATOPS_H_

#include "pm_base.h"

typedef enum {
	HARDWARE_WAKESRC_MASK_WUPIO_0  = 0x00000001,
	HARDWARE_WAKESRC_MASK_WUPIO_1  = 0x00000002,
	HARDWARE_WAKESRC_MASK_WUPIO_2  = 0x00000004,
	HARDWARE_WAKESRC_MASK_WUPIO_3  = 0x00000008,
	HARDWARE_WAKESRC_MASK_WUPIO_4  = 0x00000010,
	HARDWARE_WAKESRC_MASK_WUPIO_5  = 0x00000020,
	HARDWARE_WAKESRC_MASK_WUPIO_6  = 0x00000040,
	HARDWARE_WAKESRC_MASK_WUPIO_7  = 0x00000080,
	HARDWARE_WAKESRC_MASK_WUPTIMER = 0x00000100,
	HARDWARE_WAKESRC_MASK_ALARM_0  = 0x00000200,
	HARDWARE_WAKESRC_MASK_ALARM_1  = 0x00000400,
	HARDWARE_WAKESRC_MASK_WLAN     = 0x00000800,
	HARDWARE_WAKESRC_MASK_ALL      = 0x00000FFF,
} hardware_wakesrc_mask_t;

typedef enum {
	PM_CORE_INDEX_CPUX = 0,
	PM_CORE_INDEX_MAX,
} pm_core_index_t;

typedef enum {
	PM_CORE_STATUS_STARTUP = 0,
	PM_CORE_STATUS_OPENED,
	PM_CORE_STATUS_OPENING,
	PM_CORE_STATUS_CLOSED,
	PM_CORE_STATUS_CLOSING,
	PM_CORE_STATUS_MAX,
} pm_core_status_t;

typedef void (*pm_core_status_callback)(pm_core_status_t);
typedef struct {
	char *name;
	int (*open_core)(void);
	int (*close_core)(void);
	pm_core_status_t (*get_core_status)(void);
} pm_core_ctrl_t;

typedef struct {
	char *name;
	int (*valid) (suspend_mode_t mode);
	int (*prepare_notify) (suspend_mode_t mode);
	int (*pre_begin) (suspend_mode_t mode);
	int (*begin) (suspend_mode_t mode);
	int (*prepare) (suspend_mode_t mode);
	int (*prepare_late) (suspend_mode_t mode);
	int (*enter) (suspend_mode_t mode);
	int (*wake) (suspend_mode_t mode);
	int (*finish) (suspend_mode_t mode);
	int (*end) (suspend_mode_t mode);
	int (*post_end) (suspend_mode_t mode);
	int (*recover) (suspend_mode_t mode);
	int (*again) (suspend_mode_t mode);
	int (*again_late) (suspend_mode_t mode);
	int (*finish_notify) (suspend_mode_t mode);
	uint32_t (*get_timestamp)(void);
	hardware_wakesrc_mask_t (*get_hardware_wakesrc_mask)(void);
} suspend_ops_t;

typedef enum {
	PM_SUSPEND_OPS_TYPE_VALID = 0,

	PM_SUSPEND_OPS_TYPE_PREPARED_NOTIFY,
	PM_SUSPEND_OPS_TYPE_PRE_BEGIN,
	PM_SUSPEND_OPS_TYPE_BEGIN,
	PM_SUSPEND_OPS_TYPE_PREPARE,
	PM_SUSPEND_OPS_TYPE_PREPARE_LATE,
	PM_SUSPEND_OPS_TYPE_ENTER,
	PM_SUSPEND_OPS_TYPE_WAKE,
	PM_SUSPEND_OPS_TYPE_FINISH,
	PM_SUSPEND_OPS_TYPE_END,
	PM_SUSPEND_OPS_TYPE_POST_END,
	PM_SUSPEND_OPS_TYPE_RECOVER,
	PM_SUSPEND_OPS_TYPE_AGAIN,
	PM_SUSPEND_OPS_TYPE_AGAIN_LATE,
	PM_SUSPEND_OPS_TYPE_FINISHED_NOTIFY,

	PM_SUSPEND_OPS_TYPE_MAX,
	PM_SUSPEND_OPS_TYPE_BASE = PM_SUSPEND_OPS_TYPE_VALID,
} suspend_ops_type_t;

int pm_platops_register(suspend_ops_t *ops);
int pm_platops_call(suspend_ops_type_t type, suspend_mode_t mode);
void pm_platops_printf(void);
uint32_t pm_platops_get_timestamp(void);
hardware_wakesrc_mask_t pm_platops_get_hardware_wakesrc(void);

/* for pm platops to call */
int pm_platops_register_core_ctrl(pm_core_index_t core, pm_core_ctrl_t *ctrl);
int pm_platops_core_status_callback(pm_core_index_t core, pm_core_status_t status);
/* for user app to call */
int pm_platops_open_core(pm_core_index_t core);
int pm_platops_close_core(pm_core_index_t core);
int pm_platops_register_core_status_callback(pm_core_index_t core, pm_core_status_callback callback);
pm_core_status_t pm_platops_get_core_status(pm_core_index_t core);

#endif

