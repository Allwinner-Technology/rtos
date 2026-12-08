/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __BT_ATOMIC_H__
#define __BT_ATOMIC_H__

#include <stdbool.h>
#include <FreeRTOS-orig/Source/include/atomic.h>

typedef uint32_t volatile bt_atomic_t;

#define BT_ATOMIC_BITS (sizeof(bt_atomic_t) * 8)
#define BT_ATOMIC_MASK(bit) (1 << ((uint32_t)(bit) & (BT_ATOMIC_BITS - 1)))

static inline bool bt_atomic_test_bit(bt_atomic_t *target, int bit)
{
	uint32_t val = *target;

	return (1 & (val >> (bit & (BT_ATOMIC_BITS - 1)))) != 0;
}

static inline void bt_atomic_clear_bit(bt_atomic_t *target, int bit)
{
	uint32_t mask = BT_ATOMIC_MASK(bit);
	(void)Atomic_AND_u32(target, ~mask);
}

static inline void bt_atomic_set_bit(bt_atomic_t *target, int bit)
{
	uint32_t mask = BT_ATOMIC_MASK(bit);
	(void)Atomic_OR_u32(target, mask);
}

static portFORCE_INLINE uint32_t bt_atomic_set_val( uint32_t volatile * pulAddend,
                                                  uint32_t ulCount )
{
	uint32_t ulCurrent = 0;

	ATOMIC_ENTER_CRITICAL();
	{
		*pulAddend = ulCurrent;
		*pulAddend |= ulCount;
	}
	ATOMIC_EXIT_CRITICAL();

	return ulCurrent;
}

#endif
