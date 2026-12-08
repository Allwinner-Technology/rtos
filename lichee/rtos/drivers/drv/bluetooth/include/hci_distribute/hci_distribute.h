/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _BT_DISTRIBUTE_H_
#define _BT_DISTRIBUTE_H_

#ifdef __cplusplus
extern "C" {
#endif

int hci_distribute(const unsigned char *buff);
void hci_distribute_enter_list(uint8_t feature, uint8_t ocf, uint8_t ogf, uint8_t hci_type);
int hci_distribute_init(void);
void hci_distribute_deinit(void);
#if defined(CONFIG_BT_DIST_MODE_CORRESPOND_DEBUG)
void hci_record_show(void);
void hci_recive_record(uint8_t feature);
void hci_send_record(uint8_t feature);
#endif

#ifdef __cplusplus
}
#endif

#endif

