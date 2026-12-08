/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _SYS_CTRL_CFG_H_
#define _SYS_CTRL_CFG_H_

#ifdef __cplusplus
extern "C" {
#endif

/* sys ctrl thread priority */
#define PRJCONF_SYS_CTRL_PRIO           XR_OS_THREAD_PRIO_SYS_CTRL

/* sys ctrl stack size */
#if defined(CONFIG_ARCH_RISCV_RV32) || defined(CONFIG_ARCH_RISCV_RV64)
#define PRJCONF_SYS_CTRL_STACK_SIZE     (3 * 1024 + 512)
#else
#define PRJCONF_SYS_CTRL_STACK_SIZE     (2 * 1024)
#endif

/* sys ctrl queue length for receiving message */
#define PRJCONF_SYS_CTRL_QUEUE_LEN      6

#ifdef __cplusplus
}
#endif

#endif /* _SYS_CTRL_CFG_H_ */
