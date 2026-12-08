/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef _DRIVER_CHIP_HAL_DEBUG_H_
#define _DRIVER_CHIP_HAL_DEBUG_H_

#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

/* debug */
#define HAL_SYSLOG      printf

#define HAL_DBG_ON      0
#define HAL_WRN_ON      1
#define HAL_ERR_ON      1
#define HAL_ABORT_ON    0

#define HAL_DBG_TIMER   0
#define HAL_DBG_WDG     0
#define HAL_DBG_MBOX    0
#define HAL_DBG_I2C   	0

#define HAL_ABORT()     sys_abort()

#define HAL_LOG(flags, fmt, arg...) \
    do {                            \
        if (flags)                  \
            HAL_SYSLOG(fmt, ##arg); \
    } while (0)


#define HAL_DBG(fmt, arg...)    HAL_LOG(HAL_DBG_ON, "[HAL] "fmt, ##arg)

#define HAL_TIMER_DBG(fmt, arg...)  \
    HAL_LOG(HAL_DBG_ON && HAL_DBG_TIMER, "[HAL TIMER] "fmt, ##arg)

#define HAL_WDG_DBG(fmt, arg...)    \
    HAL_LOG(HAL_DBG_ON && HAL_DBG_WDG, "[HAL WDG] "fmt, ##arg)

#define HAL_MBOX_DBG(fmt, arg...)   \
    HAL_LOG(HAL_DBG_ON && HAL_DBG_MBOX, "[HAL MBOX] "fmt, ##arg)

#define HAL_I2C_DBG(fmt, arg...)    \
    HAL_LOG(HAL_DBG_ON && HAL_DBG_I2C, "[HAL I2C] "fmt, ##arg)

#define HAL_WRN(fmt, arg...)    HAL_LOG(HAL_WRN_ON, "[HAL WRN] "fmt, ##arg)

#define HAL_ERR(fmt, arg...)                            \
    do {                                                \
        HAL_LOG(HAL_ERR_ON, "[HAL ERR] %s():%d, "fmt,   \
            __func__, __LINE__, ##arg);                 \
        if (HAL_ABORT_ON)                               \
            HAL_ABORT();                                \
    } while (0)

#define HAL_ASSERT_PARAM(exp)                                           \
    do {                                                                \
        if (!(exp)) {                                                   \
            HAL_SYSLOG("Invalid param at %s:%d\n", __func__, __LINE__); \
        }                                                               \
    } while (0)

/* debug in interrupt handler */
#ifdef __CONFIG_XIP_SECTION_FUNC_LEVEL

#define HAL_IT_LOG(flags, fmt, arg...)                  \
    do {                                                \
        if (flags) {                                    \
            __nonxip_data static char __fmt[] = fmt;    \
            HAL_SYSLOG(__fmt, ##arg);                   \
        }                                               \
    } while (0)

#define HAL_IT_DBG(fmt, arg...) HAL_IT_LOG(HAL_DBG_ON, "[HAL] "fmt, ##arg)

#define HAL_IT_MBOX_DBG(fmt, arg...)   \
    HAL_IT_LOG(HAL_DBG_ON && HAL_DBG_MBOX, "[HAL MBOX] "fmt, ##arg)

#define HAL_IT_I2C_DBG(fmt, arg...)    \
    HAL_IT_LOG(HAL_DBG_ON && HAL_DBG_I2C, "[HAL I2C] "fmt, ##arg)

#define HAL_IT_WRN(fmt, arg...) HAL_IT_LOG(HAL_WRN_ON, "[HAL WRN] "fmt, ##arg)

#define HAL_IT_ERR(fmt, arg...)                         	\
    do {                                                	\
        HAL_IT_LOG(HAL_ERR_ON, "[HAL ERR] %s():%d, "fmt,	\
            __s_func, __LINE__, ##arg);                 	\
        if (HAL_ABORT_ON)                               	\
            HAL_ABORT();                                	\
    } while (0)

#else /* __CONFIG_XIP_SECTION_FUNC_LEVEL */

#define __s_func        __func__
#define HAL_IT_DBG      HAL_DBG
#define HAL_IT_I2C_DBG  HAL_I2C_DBG
#define HAL_IT_MBOX_DBG	HAL_MBOX_DBG
#define HAL_IT_WRN      HAL_WRN
#define HAL_IT_ERR      HAL_ERR

#endif /* __CONFIG_XIP_SECTION_FUNC_LEVEL */

#ifdef __cplusplus
}
#endif

#endif /* _DRIVER_CHIP_HAL_DEBUG_H_ */
