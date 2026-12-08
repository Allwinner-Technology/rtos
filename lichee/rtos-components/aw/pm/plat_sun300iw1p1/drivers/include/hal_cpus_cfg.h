/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _STANDBY_HAL_CPUS_CFG_H_
#define _STANDBY_HAL_CPUS_CFG_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <hal_def.h>

#define RISCV_CFG              (0x43030000)
#define RISCV_IRQ_ENABLE_REG   (0x0304)
#define IRQ_ENABLE_SHIFT       (0)
#define IRQ_ENABLE_VMASK       (0x1U)

uint32_t HAL_CPUS_CFG_EnableIrq(uint32_t en);

#ifdef __cplusplus
}
#endif
#endif /* _STANDBY_HAL_CPUS_CFG_H_ */

