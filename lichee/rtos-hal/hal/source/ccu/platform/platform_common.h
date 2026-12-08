/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */



#ifndef __PLATFORM_CCU_COMMON_H__
#define __PLATFORM_CCU_COMMON_H__

#include "platform_ccu.h"

#ifndef PLAT_CLK_CONTROLLER_NUMBER
#define PLAT_CLK_CONTROLLER_NUMBER AW_CCU_NUMBER
#endif

#ifndef PLAT_CLK_SRC_CONTROLLER_ID
#define PLAT_CLK_SRC_CONTROLLER_ID AW_SRC_CCU
#endif

#ifndef PLAT_CLK_SRC_NUMBER
#define PLAT_CLK_SRC_NUMBER CLK_SRC_NUMBER
#endif

#ifndef PLAT_HIGH_FREQ_CRYSTAL_CC_ID
#define PLAT_HIGH_FREQ_CRYSTAL_CC_ID -1
#endif

#ifndef PLAT_HIGH_FREQ_CRYSTAL_CLK_ID
#define PLAT_HIGH_FREQ_CRYSTAL_CLK_ID -1
#endif

struct clk_controller *platform_get_controller(uint32_t id);

#endif  /* __PLATFORM_CCU_COMMON_H__ */
