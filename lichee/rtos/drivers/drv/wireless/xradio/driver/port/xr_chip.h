/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _XR_CHIP_H_
#define _XR_CHIP_H_

enum xr_chip_type {
	XR_CHIP_TYPE_NONE = 0,
	XR_CHIP_TYPE_V821,
	XR_CHIP_TYPE_V821B,
};

enum xr_chip_type xr_get_chip_type(void);

#endif