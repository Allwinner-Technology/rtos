/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _STANDBY_HAL_ALARM_H_
#define _STANDBY_HAL_ALARM_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <hal_def.h>

#define ALARM                   (0x4A000C00)
#define ALARM0_IRQST            (0x0030)
#define ALARM1_IRQST            (0x004C)
#define ALARM_IRQ_STA_SHIFT     (0)
#define ALARM_IRQ_STA_VMASK     (0x1U)

#ifdef __cplusplus
}
#endif
#endif /* _STANDBY_HAL_WAKEUP_H_ */

