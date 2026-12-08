/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __XRADIO_MUTEX_H
#define __XRADIO_MUTEX_H

#include "semaphore.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef xr_drv_sema_t xr_drv_mtx_t;

#define xr_drv_mutex_init(mtx)  do {xr_drv_sema_init(mtx, 1); } while (0)
#define xr_drv_mutex_destroy(mtx)  xr_drv_sema_destroy(mtx)
#define xr_drv_mutex_lock(mtx) do {xr_drv_sema_wait(mtx, XR_DRV_WAIT_FOREVER); } while (0)
#define xr_drv_mutex_trylock(mtx) (xr_drv_sema_wait(mtx, 0) >= 1 ? 1 : 0)
#define xr_drv_mutex_unlock(mtx) do {xr_drv_sema_release(mtx); } while (0)

#ifdef __cplusplus
}
#endif

#endif /* __LINUX_MUTEX_H */
