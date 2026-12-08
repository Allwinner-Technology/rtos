/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _CTRL_MSG_DEBUG_H_
#define _CTRL_MSG_DEBUG_H_

#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

#define CTRL_MSG_DBG_ON     0
#define CTRL_MSG_WRN_ON     1
#define CTRL_MSG_ERR_ON     1
#define CTRL_MSG_ABORT_ON   0

#define CTRL_MSG_VALIDITY_CHECK 0

#define CTRL_MSG_SYSLOG     printf
#define CTRL_MSG_ABORT()    do { } while (0)

#define CTRL_MSG_LOG(flags, fmt, arg...)    \
	do {                                    \
		if (flags)                          \
			CTRL_MSG_SYSLOG(fmt, ##arg);    \
	} while (0)

#define CTRL_MSG_DBG(fmt, arg...)   \
	CTRL_MSG_LOG(CTRL_MSG_DBG_ON, "[ctrlmsg] "fmt, ##arg)

#define CTRL_MSG_WRN(fmt, arg...)   \
	CTRL_MSG_LOG(CTRL_MSG_WRN_ON, "[ctrlmsg WRN] "fmt, ##arg)

#define CTRL_MSG_ERR(fmt, arg...)                                   \
	do {                                                            \
		CTRL_MSG_LOG(CTRL_MSG_ERR_ON, "[ctrlmsg ERR] %s():%d, "fmt, \
			   __func__, __LINE__, ##arg);                          \
		if (CTRL_MSG_ABORT_ON)                                      \
			CTRL_MSG_ABORT();                                       \
	} while (0)

#ifdef __cplusplus
}
#endif

#endif /* _CTRL_MSG_DEBUG_H_ */
