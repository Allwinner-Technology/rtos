/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

/**
  * @file  hal_gpio.h
  * @author  ALLWINNERTECH IOT WLAN Team
  */

#ifndef _DRIVER_CHIP_HAL_GPIO_H_
#define _DRIVER_CHIP_HAL_GPIO_H_

#include "hal_def.h"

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




/**
 * @brief GPIO port definition
 */
typedef enum {
    GPIO_PORT_A = 0U,
    GPIO_PORT_B = 1U,
    GPIO_PORT_NUM
} GPIO_Port;


/******************************************************************************/

/**
 * @brief GPIO pin state definition
 */
typedef enum {
    GPIO_PIN_LOW  = 0,
    GPIO_PIN_HIGH = 1,
} GPIO_PinState;

/**
 * @brief GPIO pin number definition
 */
typedef enum {
    GPIO_PIN_0  = 0U,
} GPIO_Pin;




#ifdef __cplusplus
}
#endif

#endif /* _DRIVER_CHIP_HAL_GPIO_H_ */
