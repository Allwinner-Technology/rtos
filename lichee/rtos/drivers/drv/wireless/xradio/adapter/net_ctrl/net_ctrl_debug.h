/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _NET_CTRL_DEBUG_H_
#define _NET_CTRL_DEBUG_H_

#include "prj_config.h"

#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifdef CONFIG_ARCH_SUN20IW2P1
#define NET_DBG_ON      0 /* for r128 */
#else
#define NET_DBG_ON      1
#endif
#define NET_INF_ON      1
#define NET_WRN_ON      1
#define NET_ERR_ON      1
#define NET_ABORT_ON    0

#define NET_SYSLOG      printf
#define NET_ABORT()     do { } while (0)

#define NET_LOG(flags, fmt, arg...) \
    do {                            \
        if (flags)                  \
            NET_SYSLOG(fmt, ##arg); \
    } while (0)

#define NET_DBG(fmt, arg...)    \
    NET_LOG(NET_DBG_ON, "[net DBG] "fmt, ##arg)

#define NET_INF(fmt, arg...)    \
    NET_LOG(NET_INF_ON, "[net INF] "fmt, ##arg)

#define NET_WRN(fmt, arg...)    \
    NET_LOG(NET_WRN_ON, "[net WRN] "fmt, ##arg)

#define NET_ERR(fmt, arg...)                            \
    do {                                                \
        NET_LOG(NET_ERR_ON, "[net ERR] %s():%d, "fmt,   \
               __func__, __LINE__, ##arg);              \
        if (NET_ABORT_ON)                               \
            NET_ABORT();                                \
    } while (0)

#ifdef __cplusplus
}
#endif

#endif /* _NET_CTRL_DEBUG_H_ */
