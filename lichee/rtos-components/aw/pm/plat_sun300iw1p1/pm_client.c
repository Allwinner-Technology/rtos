#include "pm_client.h"
#include <string.h>
#include <hal_status.h>
#include <hal_sem.h>
#include <hal_queue.h>
#include <hal_thread.h>
#include <hal_mem.h>
#include <pm_plat.h>
#include <pm_adapt.h>

#define PM_CLIENT_PRIORITY                     (PM_TASK_PRIORITY + 1)

typedef struct {
	uint8_t type;
	client_send_callback_t callback;
	hal_sem_t sem;
	struct list_head node;
} pm_client_send_t;

static hal_queue_t client_recv_queue;
static hal_thread_t cilent_recv_thread;

static int client_ack_handle(pm_client_handle_t *handle, uint32_t head, uint32_t *param, uint16_t len)
{
	struct list_head *node = NULL;
	struct list_head *save = NULL;
	pm_client_send_t *send;

	list_for_each_safe(node, save,&handle->send_list) {
		send = container_of(node, pm_client_send_t, node);
		if (send->type != HEAD_GET_TYPE(head)) {
			continue;
		}
		if (send->callback) {
			send->callback(head, param, len);
		}
		if (send->sem) {
			/* send sync, sem and send struct handle in send function */
			hal_sem_post(send->sem);
		} else {
			/* send async, no sem and send struct handle in this function */
			list_del(&send->node);
			hal_free(send);
		}
		return 0;
	}
	return -1;
}

static int client_cmd_handle(pm_client_handle_t *handle, uint32_t head, uint32_t *param, uint16_t len)
{
	uint32_t i;

	for (i = 0; i < handle->cmd_table_size; i++) {
		if (handle->cmd_table[i].type == HEAD_GET_TYPE(head)) {
			if (handle->cmd_table[i].callback) {
				handle->cmd_table[i].callback(head, param, len);
				return 0;
			}
		}
	}
	return -1;
}

static int client_recv_handle(pm_client_handle_t *handle, uint32_t head, uint32_t *param, uint16_t len)
{
	int ret = 0;

	ret = client_ack_handle(handle, head, param, len);
	if (!ret) {
		return 0;
	}
	ret = client_cmd_handle(handle, head, param, len);
	if (!ret) {
		return 0;
	}
	return -1;
}

static void client_recv_machine(pm_client_handle_t *handle, uint32_t data)
{
	switch (handle->recv_step) {
	case STEP_RECV_HEAD:
		handle->head = data;
		handle->cnt = 0;
		handle->len = 0;
		handle->recv_step = STEP_RECV_LEN;
		plat_log("STEP_RECV_HEAD state: 0x%02x attr: 0x%02x type: 0x%02x\n",
			   HEAD_GET_STATE(handle->head), HEAD_GET_ATTR(handle->head), HEAD_GET_TYPE(handle->head));
		break;
	case STEP_RECV_LEN:
		handle->len = GET_LEN(data);
		if (handle->len) {
			handle->recv_step = STEP_RECV_PAYLOAD;
		} else {
			client_recv_handle(handle, handle->head, handle->param, handle->len);
			handle->recv_step = STEP_RECV_HEAD;
		}
		plat_log("STEP_RECV_LEN cnt: 0x%04x len: 0x%04x\n", handle->cnt, handle->len);
		break;
	case STEP_RECV_PAYLOAD:
		if (handle->cnt < handle->len) {
			handle->param[handle->cnt++] = data;
			if (handle->cnt == handle->len) {
				client_recv_handle(handle, handle->head, handle->param, handle->len);
				handle->recv_step = STEP_RECV_HEAD;
			}
		} else {
			plat_err("payload len err\n");
			handle->recv_step = STEP_RECV_HEAD;
		}
		break;
	default :
		plat_err("STEP ERROR\n");
		break;
	}
}

static void pm_client_task(void *arg)
{
	client_chan_info_t chan_info;

	while (1) {
		if (hal_queue_recv(client_recv_queue, &chan_info, HAL_WAIT_FOREVER) != HAL_OK) {
			plat_err("client queue recv fail\n");
			continue;
		}
		client_recv_machine(chan_info.handle, chan_info.data);
	}
}

int pm_client_send(pm_client_handle_t *handle, uint32_t head, uint32_t *param, uint32_t len, client_send_callback_t callback)
{
	int ret = 0;
	pm_client_send_t *send;

	/* set client send struct */
	send = hal_malloc(sizeof(*send));
	if (send == NULL) {
		ret = -1;
		goto exit;
	}
	send->sem = hal_sem_create(0);
	if (send->sem == NULL) {
		ret = -1;
		plat_err("create ack sem fail\n");
		goto sem_error;
	}
	send->type = HEAD_GET_TYPE(head);
	send->callback = callback;
	list_add_tail(&send->node, &handle->send_list);

	/* send data by msgbox */
	handle->chan_send((uint8_t *)&head, sizeof(head));
	handle->chan_send((uint8_t *)&len, sizeof(len));
	if (param && len) {
		handle->chan_send((uint8_t *)param, sizeof(*param) * len);
	}

	/* wait ack */
	if (hal_sem_wait(send->sem) != HAL_OK) {
		plat_err("wait kernel ack timeout\n");
	}
	hal_sem_delete(send->sem);
	list_del(&send->node);
sem_error:
	hal_free(send);
exit:
	return ret;
}

int pm_client_send_async(pm_client_handle_t *handle, uint32_t head, uint32_t *param, uint32_t len, client_send_callback_t callback)
{
	int ret = 0;
	pm_client_send_t *send;

	/* set client send struct */
	send = hal_malloc(sizeof(*send));
	if (send == NULL) {
		ret = -1;
		goto exit;
	}
	send->sem = NULL;
	send->type = HEAD_GET_TYPE(head);
	send->callback = callback;
	list_add_tail(&send->node, &handle->send_list);

	/* send data by msgbox */
	handle->chan_send((uint8_t *)&head, sizeof(head));
	handle->chan_send((uint8_t *)&len, sizeof(len));
	if (param && len) {
		handle->chan_send((uint8_t *)param, sizeof(*param) * len);
	}
exit:
	return ret;
}

int pm_client_ack(pm_client_handle_t *handle, uint32_t head, uint32_t *param, uint32_t len)
{
	/* send data by msgbox */
	HEAD_CLR_RESULT(head);
	handle->chan_send((uint8_t *)&head, sizeof(head));
	handle->chan_send((uint8_t *)&len, sizeof(len));
	if (param && len) {
		handle->chan_send((uint8_t *)param, sizeof(*param) * len);
	}
	return 0;
}

int pm_client_recv(pm_client_handle_t *handle, uint32_t data)
{
	int ret;
	client_chan_info_t chan_info;

	//plat_log("kernel rec data: 0x%08x\n", data);
	chan_info.handle = handle;
	chan_info.data = data;
	ret = hal_queue_send(client_recv_queue, &chan_info);
	if (ret != 0) {
		plat_err("client send queue failed\n");
		return -1;
	}
	return 0;
}

pm_client_handle_t *pm_client_create(chan_send_t chan_send, const pm_client_recv_t *cmd_table, uint32_t cmd_table_size)
{
	pm_client_handle_t *handle;

	handle = (pm_client_handle_t *)hal_malloc(sizeof(*handle));
	if (handle == NULL) {
		return NULL;
	}
	memset(handle, 0, sizeof(*handle));
	INIT_LIST_HEAD(&handle->send_list);
	handle->chan_send = chan_send;
	handle->cmd_table = cmd_table;
	handle->cmd_table_size = cmd_table_size;
	handle->recv_step = STEP_RECV_HEAD;
	return handle;
}

int pm_client_delete(pm_client_handle_t *handle)
{
	if (handle) {
		hal_free(handle);
	}
	return 0;
}

int pm_client_init(void)
{
	int ret = 0;

	client_recv_queue = hal_queue_create("client_queue", sizeof(client_chan_info_t), 8);
	if (!client_recv_queue) {
		ret = -1;
		goto exit;
	}
	cilent_recv_thread = hal_thread_create(pm_client_task, NULL, "client_thread", 1024, PM_CLIENT_PRIORITY);
	if (cilent_recv_thread == NULL) {
		ret = -1;
		goto thread_err;
	}
	goto exit;

thread_err:
	hal_queue_delete(client_recv_queue);
	client_recv_queue = NULL;
exit:
	return ret;
}

int pm_client_deinit(void)
{
	if (cilent_recv_thread) {
		hal_thread_stop(cilent_recv_thread);
		cilent_recv_thread = NULL;
	}
	if (client_recv_queue) {
		hal_queue_delete(client_recv_queue);
		client_recv_queue = NULL;
	}
	return 0;
}
