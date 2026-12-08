/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */



#ifndef EVENT_QUEUE_H_
#define EVENT_QUEUE_H_

#include <stdint.h>

typedef struct event_msg event_msg;
struct event_msg {
	void (*execute)(event_msg *msg);
	void (*destruct)(event_msg *msg);
	uint32_t 	event	/* subtype = 0 means all subtype */;
	uint32_t	data;
	uint32_t	extra[0];
};

typedef struct event_queue
{
//	int (*init)(struct event_queue *base, uint32_t queue_len);
	int (*deinit)(struct event_queue *base);
	int (*send)(struct event_queue *base, struct event_msg *msg, uint32_t wait_ms);
	int (*recv)(struct event_queue *base, struct event_msg *msg, uint32_t wait_ms);
} event_queue;


struct event_queue *prio_event_queue_create(uint32_t queue_len, uint32_t msg_size);

struct event_queue *normal_event_queue_create(uint32_t queue_len, uint32_t msg_size);

#endif /* EVENT_QUEUE_H_ */
