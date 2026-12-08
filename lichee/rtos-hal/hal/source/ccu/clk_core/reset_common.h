/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */



#ifndef __RESET_COMMON_H__
#define __RESET_COMMON_H__

#include "clk_common.h"

#define rst_udelay hal_udelay

typedef clk_controller_id_t rst_controller_id_t;
typedef uint16_t rst_id_t;

typedef rst_controller_id_t hal_reset_type_t;
typedef rst_id_t hal_reset_id_t;

typedef void *hal_rst_t;

#endif /* __RESET_COMMON_H__ */

