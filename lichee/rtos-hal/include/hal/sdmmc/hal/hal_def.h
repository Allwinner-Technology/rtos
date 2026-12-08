/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef _DRIVER_CHIP_HAL_DEF_H_
#define _DRIVER_CHIP_HAL_DEF_H_

#include "chip.h"
#include "../sys/compiler.h"
//#include "kernel/os/os_common.h"
#include "stdint.h"
#include <hal_status.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
    #define   __I     volatile             /*!< Defines 'read only' permissions                 */
#else
    #define   __I     volatile const       /*!< Defines 'read only' permissions                 */
#endif
#define     __O     volatile             /*!< Defines 'write only' permissions                */
#define     __IO    volatile             /*!< Defines 'read / write' permissions              */


/*
 * Bitwise operation
 */
#define HAL_BIT(pos)                        (1U << (pos))

#define HAL_SET_BIT(reg, mask)              ((reg) |= (mask))
#define HAL_CLR_BIT(reg, mask)              ((reg) &= ~(mask))
#define HAL_GET_BIT(reg, mask)              ((reg) & (mask))
#define HAL_GET_BIT_VAL(reg, shift, vmask)  (((reg) >> (shift)) & (vmask))

#define HAL_MODIFY_REG(reg, clr_mask, set_mask) \
    ((reg) = (((reg) & (~(clr_mask))) | (set_mask)))

/*
 * Macros for accessing LSBs of a 32-bit register (little endian only)
 */
#define HAL_REG_32BIT(reg_addr)  (*((__IO uint32_t *)(reg_addr)))
#define HAL_REG_16BIT(reg_addr)  (*((__IO uint16_t *)(reg_addr)))
#define HAL_REG_8BIT(reg_addr)   (*((__IO uint8_t  *)(reg_addr)))

/* Macro for counting the element number of an array */
#define HAL_ARRAY_SIZE(a)   (sizeof((a)) / sizeof((a)[0]))

/* Wait forever timeout value */
// #define HAL_WAIT_FOREVER    OS_WAIT_FOREVER

#define HAL_SIZE_T 		(unsigned long)
#define HAL_PT_TO_U(v)		(HAL_SIZE_T(v))

/*use to prinf and sscanf function to avoid compiler error*/
#define HAL_PR_SZ_L(v)		(HAL_SIZE_T(v))
#define HAL_PR_SZ(v)		((unsigned int)(v))
#define HAL_PR_SZ_P(v)		((unsigned int *)(v))


#define HAL_WMB() 		{dsb(0xf);}

typedef hal_status_t HAL_Status;

#ifdef __cplusplus
}
#endif

#endif /* _DRIVER_CHIP_HAL_DEF_H_ */
