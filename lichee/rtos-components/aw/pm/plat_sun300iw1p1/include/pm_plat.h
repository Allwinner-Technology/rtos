/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef __PM_PLAT__
#define __PM_PLAT__

#include <pm_base.h>
#include <pm_platops.h>

#define PM_PLAT_INF_EN      (0)
#define PM_PLAT_LOG_EN      (1)
#define PM_PLAT_ERR_EN      (1)
#if PM_PLAT_INF_EN
#define plat_inf(fmt,...)   printf("[PLAT_INF]" fmt,##__VA_ARGS__)
#else
#define plat_inf(fmt,...)
#endif
#if PM_PLAT_LOG_EN
#define plat_log(fmt,...)   printf("[PLAT_LOG]" fmt,##__VA_ARGS__)
#else
#define plat_log(fmt,...)
#endif
#if PM_PLAT_ERR_EN
#define plat_err(fmt,...)   printf("[PLAT_ERR]" fmt,##__VA_ARGS__)
#else
#define plat_err(fmt,...)
#endif

#define HARDWARE_WAKESRC_REGISTER   (0x4A000214)
#define WLAN_IRQ_STATUS0_REG        (0x7AA80090)
#define WLAN_IRQ_STATUS1_REG        (0x7AA80094)
#define WLAN_IRQ_PENDING_MASK       (0x00000002)

typedef enum {
	STANDBY_ENTER_ERR_NONE          = 0,
	STANDBY_ENTER_ERR_SRAM_OVERFLOW = -1,
	STANDBY_ENTER_ERR_DECOMPRESS    = -2,
} standby_enter_err_t;

typedef enum {
	PWR_CFG_MASK_LDO_1V8 = (1 << 0),
	PWR_CFG_MASK_LDO_2V8 = (1 << 1),
}pwr_cfg_mask_t;

int pm_plat_platops_init(void);
int pm_plat_platops_deinit(void);

void pm_systeminit(void);
int pm_client_init(void);

int pm_trigger_suspend(suspend_mode_t mode);

int pm_client_init(void);

void plat_suspend(void);
void plat_resume(void);

int set_finished_dummy(void);
int clear_finished_dummy(void);
int suspend_is_finished(void);
#endif
