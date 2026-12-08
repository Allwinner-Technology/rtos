/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */

#ifndef _HCI_LIST_H
#define _HCI_LIST_H
#include <stdbool.h>

#define HCI_PKT_TYPE 1
#define HCI_OPCODE_TYPE 2
#define HCI_HANDLE_TYPE 3

typedef struct hci_pkt {
    uint8_t *buff;
    uint32_t len;
} hci_pkt_t;

typedef union data {
    hci_pkt_t *pkt;
    uint32_t opcode;
    uint32_t handle;
} data_u;

struct hci_list_node_t {
    struct hci_list_node_t *next;
    data_u data;
};
typedef struct hci_list_node_t hci_list_node_t;
typedef struct hci_list_t {
    hci_list_node_t *head;
    hci_list_node_t *tail;
    uint8_t type;
    uint32_t length;
} hci_list_t;

void hci_free_node(hci_list_node_t *node, uint8_t type);

hci_list_t *hci_list_new(uint8_t type);

void hci_list_clear(hci_list_t *list);

void hci_list_free(hci_list_t *list);

bool hci_list_is_empty(const hci_list_t *list);

uint32_t hci_list_length(const hci_list_t *list);

bool hci_list_append(hci_list_t *list, void *data);

uint32_t hci_list_value_exist(hci_list_t *list, uint32_t data);

bool hci_list_remove_node(hci_list_t *list, uint32_t num);

#endif
