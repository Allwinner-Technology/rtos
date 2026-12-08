/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _CMD_DEBUG_H_
#define _CMD_DEBUG_H_

#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

#define CMD_DBG_ON  1
#define CMD_WRN_ON  1
#define CMD_ERR_ON  1

#define CMD_SYSLOG  printf

#define CMD_LOG(flags, fmt, arg...) \
    do {                            \
        if (flags)                  \
            CMD_SYSLOG(fmt, ##arg); \
    } while (0)

#define CMD_DBG(fmt, arg...) \
    CMD_LOG(CMD_DBG_ON, "[cmd] "fmt, ##arg)

#define CMD_WRN(fmt, arg...) \
    CMD_LOG(CMD_WRN_ON, "[cmd WRN] "fmt, ##arg)

#define CMD_ERR(fmt, arg...) \
    CMD_LOG(CMD_ERR_ON, "[cmd ERR] %s():%d, "fmt, __func__, __LINE__, ##arg)

#ifdef __cplusplus
}
#endif

#endif /* _CMD_DEBUG_H_ */
