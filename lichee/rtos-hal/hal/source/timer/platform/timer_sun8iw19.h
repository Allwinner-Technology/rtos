/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __TMR_SUN8IW19_H__
#define __TMR_SUN8IW19_H__

#include <hal_clk.h>

#define SUNXI_TMR_PBASE 0x03009000

#define SUNXI_GIC_START 32
#define SUNXI_IRQ_TMR(id) (SUNXI_GIC_START + 60 + (id))

#define SUNXI_AVS_CLK_TYPE -1
#define SUNXI_AVS_CLK   HAL_CLK_PERIPH_AVS
#endif /*__TWI_SUN8IW19_H__  */
