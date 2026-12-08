/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#include "sys/interrupt.h"
#include "sys/atomic.h"

static __inline int atomic_return(int i, atomic_t *v, unsigned char type)
{
	unsigned long flags;
	int val;

	flags = arch_irq_save();
	val = v->counter;
	if (type == 1)
		v->counter = val += i;
	else
		v->counter = val -= i;
	arch_irq_restore(flags);

	return val;
}

int atomic_add_return(int i, atomic_t *v)
{
	return atomic_return(i, v, 1);
}

int atomic_sub_return(int i, atomic_t *v)
{
	return atomic_return(i, v, 0);
}
