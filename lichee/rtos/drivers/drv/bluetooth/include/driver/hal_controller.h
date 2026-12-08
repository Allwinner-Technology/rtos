/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */

#ifndef _HAL_CONTROLLER_
#define _HAL_CONTROLLER_

#include <stdint.h>
#include <stdbool.h>
//#include "xrbtc.h"

#ifdef __cplusplus
 extern "C" {
#endif

/**
 * @brief           This function is called to init bluetooth controller.
 *
 * @return
 *                  - 0 : Succeed
 *                  - 1 : init controller failed
 */
int hal_controller_init();

/**
 * @brief           This function is called to deinit bluetooth controller.
 *
 * @return
 *                  - 0 : Succeed
 *                  - 1 : deinit controller failed
 */
int hal_controller_deinit();

/**
 * @brief           This function is called to judge bluetooth controller is ready or not.
 *                  If controller is ready, return the type of drivers.
 *
 * @return
 *                  - 0 : controller is not ready
 *                  - 1 : controller is ready by vhci
 *                  - others : Reserved
 */
uint32_t hal_controller_ready(void);

/**
 * @brief           This function is called to set bluetooth controller mac address.
 *
 * @param[in]       mac - mac address
 */
void hal_controller_set_mac(uint8_t *mac);

#ifdef __cplusplus
 }
#endif

#endif /* _R128_FW_H_ */

