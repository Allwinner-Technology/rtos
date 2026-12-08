/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */



#ifndef LOOPER_H_
#define LOOPER_H_

#include "sys/list.h"
#include "kernel/os/os.h"
#include "event_queue.h"

typedef void *(*looper_extend)(struct event_msg *, void *);
#define LOOP_HANDLE(handler, msg, arg) (looper_extend)(handler)(msg, arg)

typedef struct looper_base looper_base;

typedef struct looper_factory
{
	looper_base *looper;
	XR_OS_Priority prio;
	uint32_t stack;
	struct looper_factory *(*set_thread_param)(struct looper_factory *ctor, XR_OS_Priority prio, uint32_t stack);
	struct looper_factory *(*set_msg_size)(struct looper_factory *ctor, uint32_t size);
	struct looper_factory *(*set_extend_function)(struct looper_factory *ctor, looper_extend extend, void *arg);
	looper_base *(*create_looper)(struct looper_factory *ctor);
} looper_factory;

/* a simple looper create function. */
looper_base *looper_create(struct event_queue *queue);

/* a factory config looper for create looper. */
struct looper_factory *looper_factory_create(struct event_queue *queue);


#endif /* LOOPER_H_ */
