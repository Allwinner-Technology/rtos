/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _STANDBY_HAL_TS_H_
#define _STANDBY_HAL_TS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <hal_def.h>

void HAL_TS_Enable(uint32_t en);
uint32_t HAL_TS_Gettick(void);
uint32_t HAL_TS_GetUs(void);
void HAL_TS_Udelay(uint32_t us);
void HAL_TS_Mdelay(uint32_t us);
void HAL_TS_Tdelay(uint32_t tick);
uint32_t HAL_TS_UsToTick(uint32_t us);
uint32_t HAL_TS_TickToUs(uint32_t tick);

#ifdef __cplusplus
}
#endif
#endif /* _STANDBY_HAL_TS_H_ */

