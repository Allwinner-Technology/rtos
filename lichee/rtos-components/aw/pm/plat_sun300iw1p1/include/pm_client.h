/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */

#ifndef _PM_CLIENT_H_
#define _PM_CLIENT_H_

#include <stdint.h>
#include <hal/aw_list.h>

#ifdef __cplusplus
extern "C" {
#endif

#define HEAD_SET(result, type, attr, state) \
((((uint32_t)result & 0xff) << 24) | (((uint32_t)type & 0xff) << 16) |\
(((uint32_t)attr & 0xff) << 8) | (((uint32_t)state & 0xff)))
#define HEAD_GET_STATE(head)                   ((uint8_t)((head >> 0) & 0xff))
#define HEAD_GET_ATTR(head)                    ((uint8_t)((head >> 8) & 0xff))
#define HEAD_GET_TYPE(head)                    ((uint8_t)((head >> 16) & 0xff))
#define GET_LEN(data)                          ((uint16_t)(data & 0xffff))
#define HEAD_CLR_RESULT(head)                  ((head) &= ~(0xff << 24))

#define RECV_PARAM_SIZE                        (5)

typedef int (*client_send_callback_t)(uint32_t head, uint32_t *param, uint16_t len);
typedef int (*client_recv_callback_t)(uint32_t head, uint32_t *param, uint16_t len);
typedef int (*chan_send_t)(uint8_t *data, uint32_t len);

typedef enum {
	STEP_RECV_HEAD = 0,
	STEP_RECV_LEN,
	STEP_RECV_PAYLOAD,
	STEP_RECV_MAX,
} recv_step_t;

typedef struct {
	uint8_t type;
	client_recv_callback_t callback;
} pm_client_recv_t;

typedef struct {
	/* send */
	struct list_head send_list;
	chan_send_t chan_send;
	/* recv */
	const pm_client_recv_t *cmd_table;
	uint32_t cmd_table_size;
	/* recv status machine */
	recv_step_t recv_step;
	uint32_t head;
	uint32_t cnt;
	uint32_t len;
	uint32_t param[RECV_PARAM_SIZE];
} pm_client_handle_t;

typedef struct {
	pm_client_handle_t *handle;
	uint32_t data;
} client_chan_info_t;

int pm_client_send(pm_client_handle_t *handle, uint32_t head, uint32_t *param, uint32_t len, client_send_callback_t callback);
int pm_client_send_async(pm_client_handle_t *handle, uint32_t head, uint32_t *param, uint32_t len, client_send_callback_t callback);
int pm_client_ack(pm_client_handle_t *handle, uint32_t head, uint32_t *param, uint32_t len);
int pm_client_recv(pm_client_handle_t *handle, uint32_t data);
pm_client_handle_t *pm_client_create(chan_send_t chan_send, const pm_client_recv_t *cmd_table, uint32_t cmd_table_size);
int pm_client_delete(pm_client_handle_t *handle);
int pm_client_init(void);
int pm_client_deinit(void);

#ifdef __cplusplus
}
#endif

#endif

