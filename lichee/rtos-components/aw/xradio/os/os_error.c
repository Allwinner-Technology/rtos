/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#include <kernel/os/os_errno.h>

#if (configUSE_POSIX_ERRNO == 1)

extern int FreeRTOS_errno;

int XR_OS_GetErrno(void)
{
	return FreeRTOS_errno;
}

void XR_OS_SetErrno(int err)
{
	FreeRTOS_errno = err;
}

#elif (configNUM_THREAD_LOCAL_STORAGE_POINTERS != 0)

#define XR_OS_ERRNO_LOCATION_IDX    0

int XR_OS_GetErrno(void)
{
	return (int)pvTaskGetThreadLocalStoragePointer(NULL, XR_OS_ERRNO_LOCATION_IDX);
}

void XR_OS_SetErrno(int err)
{
	vTaskSetThreadLocalStoragePointer(NULL, XR_OS_ERRNO_LOCATION_IDX, (void *)err);
}

#endif
