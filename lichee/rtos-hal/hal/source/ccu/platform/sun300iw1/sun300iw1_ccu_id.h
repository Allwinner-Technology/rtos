/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */



#ifndef _SUN300IW1_CCU_ID_H_
#define _SUN300IW1_CCU_ID_H_

enum clk_controller_id
{
	AW_SRC_CCU = 0,
	AW_AON_CCU,
	AW_APP_CCU,
	AW_RTC_CCU,
	AW_CCU_NUMBER,
};

/* Provide legacy macros */
#define HAL_SUNXI_CCU AW_APP_CCU
#define HAL_SUNXI_AON_CCU AW_AON_CCU

/* not exist in this platfomr but UART driver used it directly!!! */
#define HAL_SUNXI_R_CCU AW_CCU_NUMBER

#define HAL_SUNXI_RESET AW_APP_CCU
#define HAL_SUNXI_R_RESET AW_AON_CCU

#if 0
HAL_SUNXI_FIXED_CCU = 0,
HAL_SUNXI_RTC_CCU,
HAL_SUNXI_CCU,
HAL_SUNXI_AON_CCU,
HAL_SUNXI_R_CCU,
HAL_SUNXI_DSP,
HAL_SUNXI_CCU_NUMBER,


HAL_SUNXI_RESET = 0,
HAL_SUNXI_R_RESET,
HAL_SUNXI_DSP_RESET,
HAL_SUNXI_MCU_RESET,
HAL_SUNXI_AON_RESET,
HAL_SUNXI_RESET_NUMBER,

#endif

#endif  /* _SUN300IW1_CCU_ID_H_ */
