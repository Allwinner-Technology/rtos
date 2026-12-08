/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _SYSINFO_DEBUG_H_
#define _SYSINFO_DEBUG_H_

#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

#define SYSINFO_DBG_ON      1
#define SYSINFO_WRN_ON      1
#define SYSINFO_ERR_ON      1
#define SYSINFO_ABORT_ON    1

#define SYSINFO_SYSLOG      printf
#define SYSINFO_ABORT()     do { } while (0)

#define SYSINFO_LOG(flags, fmt, arg...) \
    do {                                \
        if (flags)                      \
            SYSINFO_SYSLOG(fmt, ##arg); \
    } while (0)

#define SYSINFO_DBG(fmt, arg...) \
    SYSINFO_LOG(SYSINFO_DBG_ON, "[sysinfo] "fmt, ##arg)

#define SYSINFO_WRN(fmt, arg...) \
    SYSINFO_LOG(SYSINFO_WRN_ON, "[sysinfo WRN] "fmt, ##arg)

#define SYSINFO_ERR(fmt, arg...)                                    \
    do {                                                            \
        SYSINFO_LOG(SYSINFO_ERR_ON, "[sysinfo ERR] %s():%d, "fmt,   \
               __func__, __LINE__, ##arg);                          \
        if (SYSINFO_ABORT_ON)                                       \
            SYSINFO_ABORT();                                        \
    } while (0)

#ifdef __cplusplus
}
#endif

#endif /* _SYSINFO_DEBUG_H_ */
