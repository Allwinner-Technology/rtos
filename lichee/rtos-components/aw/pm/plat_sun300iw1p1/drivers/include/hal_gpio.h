/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _STANDBY_HAL_GPIO_H_
#define _STANDBY_HAL_GPIO_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <hal_def.h>

#define RTC_GPIO           (0x42000540)
#define PL_CFG0            (0x0000)
#define PL6_SELECT_SHIFT   (24)
#define PL7_SELECT_SHIFT   (28)
#define PL_SELECT_VMASK    (0xFU)
#define PL_DAT             (0x0010)

#ifdef __cplusplus
}
#endif
#endif /* _STANDBY_HAL_GPIO_H_ */

