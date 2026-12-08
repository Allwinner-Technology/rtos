/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef SUNXI_HAL_CMD_H
#define SUNXI_HAL_CMD_H

#ifdef __cplusplus
extern "C"
{
#endif

/* include me to supprot FINSH_FUNCTION_EXPORT_CMD */
#ifdef CONFIG_KERNEL_FREERTOS
#include <console.h>
#elif defined(CONFIG_RTTKERNEL)
#include <rtthread.h>
#else
#error "can not support the RTOS!!"
#endif

#ifdef __cplusplus
}
#endif

#endif
