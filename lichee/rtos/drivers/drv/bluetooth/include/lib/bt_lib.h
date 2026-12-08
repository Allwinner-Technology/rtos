/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _BT_LIB_H_
#define _BT_LIB_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "hal_hci.h"
#include "hal_controller.h"

#define BT_FEATURES_BLE    (0x01 << 0)
#define BT_FEATURES_BR     (0x01 << 1)
#define BT_FEATURES_DUAL   (BT_FEATURES_BLE | BT_FEATURES_BR)
#define BT_FEATURES_VS     (0x01 << 2)

typedef struct bt_hc_callbacks {
	int (*data_ind)(const uint8_t *data, uint16_t len);
} bt_hc_callbacks_t;

typedef struct bt_hc_interface {
	int   (*open)(uint8_t features, bt_hc_callbacks_t *p_cb);
	int   (*write)(int id, uint8_t type, uint8_t *data, uint16_t len);
	int   (*read)(int id, uint8_t *data, uint16_t len);
	int   (*close)(int id);
} bt_hc_interface_t;

typedef struct bt_hc_ctrl_interface {
	uint32_t   (*status)(void);
	void       (*set_mac)(uint8_t *mac);
} bt_hc_ctrl_interface_t;

typedef struct bt_lib_interface {
	int   (*init)(void);
	int   (*deinit)(void);
	const bt_hc_interface_t *hci_ops;
	const bt_hc_ctrl_interface_t *hci_ctrl_ops;
} bt_lib_interface_t;

extern const bt_lib_interface_t *bt_lib_get_interface(void);

#ifdef __cplusplus
}
#endif

#endif

