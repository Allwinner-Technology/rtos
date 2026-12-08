/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __XRADIO_ATOMIC_H
#define __XRADIO_ATOMIC_H

typedef struct {
	volatile int counter;
} atomic_t;


#define atomic_read(v)	(*(volatile int *)&(v)->counter)
#define atomic_set(v,i)	(((v)->counter) = (i))

int atomic_add_return(int i, atomic_t *v);
int atomic_sub_return(int i, atomic_t *v);

#define atomic_add(i, v)	(void) atomic_add_return(i, v)
#define atomic_sub(i, v)	(void) atomic_sub_return(i, v)

static __inline void atomic_inc(atomic_t *v)
{
	atomic_add_return(1, v);
}

static __inline void atomic_dec(atomic_t *v)
{
	atomic_sub_return(1, v);
}

#define atomic_dec_return(v)		atomic_sub_return(1, (v))
#define atomic_inc_return(v)		atomic_add_return(1, (v))

#define atomic_sub_and_test(i, v)	(atomic_sub_return((i), (v)) == 0)
#define atomic_dec_and_test(v)		(atomic_dec_return(v) == 0)
#define atomic_inc_and_test(v)		(atomic_inc_return(v) == 0)

#endif
