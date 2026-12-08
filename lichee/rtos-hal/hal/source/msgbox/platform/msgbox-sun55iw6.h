/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef __MSGBOX_SUN55IW6_H
#define __MSGBOX_SUN55IW6_H

#include <hal_clk.h>

#define MSGBOX_ARM           0
#define MSGBOX_ARM_BASE      0x03003000

#define MSGBOX_CPUS          1
#define MSGBOX_CPUS_BASE     0x07094000

#define MSGBOX_RISCV         2
#define MSGBOX_RISCV_BASE    0x01a06000

#if defined(CONFIG_ARCH_ARM)
#define MSGBOX_CORE0         0
#define MSGBOX_CORE0_BASE    0x03600000

#define MSGBOX_CORE1         1
#define MSGBOX_CORE1_BASE    0x03601000

#define MSGBOX_CORE2         2
#define MSGBOX_CORE2_BASE    0x03602000

#define MSGBOX_CORE3         3
#define MSGBOX_CORE3_BASE    0x03603000
#endif

/* DSP does not exist, this configuration is to solve compilation errors */
#define MSGBOX_DSP           -1
#define MSGBOX_DSP_BASE      -1

#if defined(CONFIG_ARCH_RISCV)
#define MBOX_BGR_REG         0x0200276c
#define THIS_MSGBOX_USE      MSGBOX_RISCV
#define R_MBOX_RST           (0x1 << 16)
#define R_MBOX_GATINGA       (0x1)
#define IRQ_MSGBOX           MAKE_IRQn(200, 0)
#define IRQ_WR_MSGBOX        MAKE_IRQn(240, 0)
#define RST_MSGBOX_TYPE      HAL_SUNXI_RESET
#define RST_MSGBOX           RST_BUS_MSGBOX_RV
#define CLK_MSGBOX_TYPE      HAL_SUNXI_CCU
#define CLK_MSGBOX           CLK_MSGBOX_RV
/* CONFIG_ARCH_RISCV */
#elif defined(CONFIG_ARCH_ARM)
#define MBOX_BGR_REG         0x02002764
#define THIS_MSGBOX_USE      MSGBOX_CORE3
#define R_MBOX_RST           (0x1 << 16)
#define R_MBOX_GATINGA       (0x1)
#define IRQ_MSGBOX           (201)
//#define IRQ_WR_MSGBOX      MAKE_IRQn(240, 0)
#define RST_MSGBOX_TYPE      HAL_SUNXI_RESET
#define RST_MSGBOX           RST_BUS_MSGBOX_CORE3
#define CLK_MSGBOX_TYPE      HAL_SUNXI_CCU
#define CLK_MSGBOX           CLK_MSGBOX_CORE3
#endif /* CONFIG_ARCH_ARM */

#endif  /* __MSGBOX_SUN55IW6_H */
