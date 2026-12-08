/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _DRIVER_CHIP_HAL_TRNG_H_
#define _DRIVER_CHIP_HAL_TRNG_H_

/**
 * @brief Drv Status value
 */
typedef enum
{
    HAL_TRNG_STATUS_OK      = 0,	/* success */
    HAL_TRNG_STATUS_ERROR   = -1,	/* general error */
    HAL_TRNG_STATUS_BUSY    = -2,	/* device or resource busy */
    HAL_TRNG_STATUS_TIMEOUT = -3,	/* wait timeout */
    HAL_TRNG_STATUS_INVALID = -4	/* invalid argument */
} HAL_TRNG_Status;


/**
 * @brief get trng random number.
 * @param type    : crypto method.
 * @param random: return random numer
 * @retval HAL_Status:  the status of driver
 */
HAL_TRNG_Status HAL_TRNG_Extract(uint8_t type, uint32_t random[4]);

#endif
