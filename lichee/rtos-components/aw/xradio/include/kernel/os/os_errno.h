/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _KERNEL_XR_OS_ERRNO_H_
#define _KERNEL_XR_OS_ERRNO_H_

#include "kernel/os/os_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Thread safe errno handling functions
 */

/**
 * @brief Get error number of the current thread
 * @return Error number of the current thread
 */
int XR_OS_GetErrno(void);

/**
 * @brief Set error number of the current thread
 * @param[in] Error number to be set
 * @return None
 */
void XR_OS_SetErrno(int err);

#ifdef __cplusplus
}
#endif
#endif /* _KERNEL_XR_OS_ERRNO_H_ */
