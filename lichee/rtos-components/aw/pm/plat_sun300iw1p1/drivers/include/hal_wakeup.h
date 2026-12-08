/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _STANDBY_HAL_WAKEUP_H_
#define _STANDBY_HAL_WAKEUP_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <hal_def.h>

#define WAKEUP_TIMER            (0x4A000400)
#define WUP_TMR_CTRL            (0x0000)
#define TMR_EN_SHIFT            (31)
#define TMR_EN_VMASK            (0x1U)
#define WUP_TMR_VAL             (0x0004)
#define TMR_IRQ_PENDING_SHIFT   (31)
#define TMR_IRQ_PENDING_VMASK   (0x1U)
#define TMR_INTV_VALUE_SHIFT    (0)
#define TMR_INTV_VALUE_VMASK    (0x7FFFFFFF)

#define RTC_ALARM               (0x4A000C00)
#define ALM0_CNT                (0x0020)
#define ALM0_EN                 (0x0028)
#define ALM0_EN_SHIFT           (0)
#define ALM0_EN_VMASK           (0x1U)

void HAL_WUPTIMER_Release(void);
void HAL_WUPTIMER_Reset(void);
void HAL_WUPTIMER_ClrIrqPending(void);
uint32_t HAL_WUPTIMER_IsIrqPending(void);
void HAL_WUPTIMER_SetInterval(uint32_t intv);
uint32_t HAL_WUPTIMER_GetInterval(void);
void HAL_WUPTIMER_Enable(uint32_t en);
int32_t HAL_WUPTIMER_IsEnable(void);
uint32_t HAL_RTCALARM_GetInterval(void);
int32_t HAL_RTCALARM_IsEnable(void);
uint32_t HAL_WUPIO_IsIrqPending(uint8_t idx);
uint32_t HAL_ALARM_IsIrqPending(uint8_t idx);
void HAL_WAKEUP_SetWakeupMask(uint32_t mask);
void HAL_WAKEUP_ClrWakeupMask(uint32_t mask);
void HAL_WAKEUP_DisableRccal(void);

#ifdef __cplusplus
}
#endif
#endif /* _STANDBY_HAL_WAKEUP_H_ */

