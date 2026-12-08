/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _STANDBY_HAL_CPUX_CFG_H_
#define _STANDBY_HAL_CPUX_CFG_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <hal_def.h>

#define CPUX_CFG                   (0x49100000)
#define RISCV_WFI_MODE_REG          (0X0004)
#define WFI_MODE_SHIFT              (0)
#define WFI_MODE_VMASK              (0x1U)
#define RISCV_STA_ADD_REG           (0X0204)
#define RISCV_STATUS_REG            (0X0248)
#define HART0_CORE_WFI_MODE_SHIFT   (1)
#define HART0_CORE_WFI_MODE_VMASK   (0x1U)

uint32_t HAL_CPUX_CFG_IsEnterWfi(void);
void HAL_CPUX_CFG_EnableWfiMode(uint32_t en);
void HAL_CPUX_CFG_SetStartAddr(uint32_t addr);

#ifdef __cplusplus
}
#endif
#endif /* _STANDBY_HAL_CPUX_CFG_H_ */

