/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef SUNXI_HAL_SYSCTL_H
#define SUNXI_HAL_SYSCTL_H

#include <sysctl/platform_sysctl.h>

void HAL_SYSCTL_SetSipFlashTestMapMode(uint32_t en);
void HAL_SYSCTL_RamUseAsBT(uint32_t en);
void HAL_SYSCTL_RamUseAsCSI(uint32_t en);
void HAL_SYSCTL_RomSecureSel(uint32_t en);
void HAL_SYSCTL_SetPsensorControl(uint32_t PsensorId, uint32_t OSCSelect,
		uint32_t ps_n, uint32_t en);
void HAL_SYSCTL_WaitPsensorRdyAndClean(void);
uint32_t HAL_SYSCTL_GetPsensorCnt(void);
void HAL_SYSCTL_SetDbgData(uint32_t id, uint32_t data);
uint32_t HAL_SYSCTL_GetDegData(uint32_t id);
uint32_t HAL_SYSCTL_GetPsensor(uint32_t PsensorId, uint32_t OSCSelect,
		uint32_t ps_n);

#endif  /*SUNXI_HAL_SYSCTL_H*/
