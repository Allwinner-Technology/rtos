/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _BT_CTRL_H_
#define _BT_CTRL_H_


#ifdef __cplusplus
extern "C" {
#endif

//#include "driver/chip/chip.h"

#ifdef CONFIG_BLE_FEATURE

#define BT_PUBLIC_ADDR_NONE			(0x0U)
#define BT_PUBLIC_ADDR_BY_WLAN		(0x1U)
#define BT_PUBLIC_ADDR_BY_EFUSE		(0x2U)

/**
 * @brief Modify the address from wlan address.
 * @note Default bt public address is wlan mac address +1 if
 *       BT_PUBLIC_ADDR_BY_WLAN is selected. Redefine this function
 *       can redefine the rule of difference between bt & wlan address.
 * @param addr: Wlan mac address
 */
void bt_public_addr_modify(uint8_t *addr);

/**
 * @brief Enable Bluetooth Controller
 * @retval int: 0 is success
 */
int bt_ctrl_enable();

/**
 * @brief Disable Bluetooth Controller
 * @retval int: 0 is success
 */
int bt_ctrl_disable(void);

/**
 * @brief Set Bluetooth Controller Mac
 */
void bt_ctrl_set_mac(uint8_t *mac);

int bt_zephyr_adapter_register(void);
int bt_zephyr_adapter_unregister(void);
int bt_bluedroid_adapter_register(void);
int bt_bluedroid_adapter_unregister(void);

#endif /* CONFIG_BLE_FEATURE */

#ifdef __cplusplus
}
#endif

#endif /* _BT_CTRL_H_ */
