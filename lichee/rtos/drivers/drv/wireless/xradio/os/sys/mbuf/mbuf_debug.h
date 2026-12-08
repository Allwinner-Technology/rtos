/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _MBUF_DEBUG_H_
#define _MBUF_DEBUG_H_

#include <stdio.h>
#include "sys/xr_util.h"

/*
 * Debug
 */
#define MBUF_DBG_ON     0
#define MBUF_WRN_ON     0
#define MBUF_ERR_ON     1
#define MBUF_ABORT_ON   0

#define MBUF_SYSLOG     printf
#define MBUF_ABORT()    sys_abort()

#define MBUF_LOG(flags, fmt, arg...)    \
    do {                                \
        if (flags)                      \
            MBUF_SYSLOG(fmt, ##arg);    \
    } while (0)

#define MBUF_DBG(fmt, arg...)   MBUF_LOG(MBUF_DBG_ON, "[mbuf] "fmt, ##arg)
#define MBUF_WRN(fmt, arg...)   MBUF_LOG(MBUF_WRN_ON, "[mbuf WRN] "fmt, ##arg)
#define MBUF_ERR(fmt, arg...)                               \
    do {                                                    \
        MBUF_LOG(MBUF_ERR_ON, "[mbuf ERR] %s():%d, "fmt,    \
               __func__, __LINE__, ##arg);                  \
        if (MBUF_ABORT_ON)                                  \
            MBUF_ABORT();                                   \
    } while (0)

#endif /* _MBUF_DEBUG_H_ */
