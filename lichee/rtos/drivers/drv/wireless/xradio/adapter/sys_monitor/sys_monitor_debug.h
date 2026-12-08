/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _SYS_MONITOR_DEBUG_H_
#define _SYS_MONITOR_DEBUG_H_

#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

#define SYS_MONITOR_DBG_ON      0
#define SYS_MONITOR_WRN_ON      0
#define SYS_MONITOR_ERR_ON      1
#define SYS_MONITOR_ABORT_ON    0

#define SYS_MONITOR_SYSLOG      printf
#define SYS_MONITOR_ABORT()     do { } while (0)

#define SYS_MONITOR_LOG(flags, fmt, arg...) \
	do {                                    \
		if (flags)                          \
			SYS_MONITOR_SYSLOG(fmt, ##arg); \
	} while (0)

#define SYS_MONITOR_DBG(fmt, arg...) \
	SYS_MONITOR_LOG(SYS_MONITOR_DBG_ON, "[sys_mon] "fmt, ##arg)

#define SYS_MONITOR_WRN(fmt, arg...) \
	SYS_MONITOR_LOG(SYS_MONITOR_WRN_ON, "[sys_mon WRN] "fmt, ##arg)

#define SYS_MONITOR_ERR(fmt, arg...)                                      \
	do {                                                                  \
		SYS_MONITOR_LOG(SYS_MONITOR_ERR_ON, "[sys_mon ERR] %s():%d, "fmt, \
		                __func__, __LINE__, ##arg);                       \
		if (SYS_MONITOR_ABORT_ON)                                         \
			SYS_MONITOR_ABORT();                                          \
	} while (0)

#ifdef __cplusplus
}
#endif

#endif /* _SYS_MONITOR_DEBUG_H_ */
