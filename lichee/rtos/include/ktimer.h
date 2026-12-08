/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef KTIMER_H
#define KTIMER_H

#include <sys/time.h>
#include <bits.h>

#include <hal_time.h>

#ifdef CONFIG_ARCH_SUN20IW2
#define NS_PER_TICK     (25)
#else
#define NS_PER_TICK     (41.66666666666667f)
#endif
#define CLOCKSOURCE_MASK(bits) RTOS_GENMASK_ULL((bits) - 1, 0)

typedef uint64_t    cycle_t;

struct timespec64
{
    int64_t  tv_sec;                 /* seconds */
    int32_t  tv_nsec;                /* nanoseconds */
};

struct clocksource
{
    cycle_t (*read)(struct clocksource *cs);
    cycle_t  mask;
    uint32_t mult;
    uint32_t shift;
    uint32_t arch_timer_rate;
    const char *name;
};

int64_t ktime_get(void);
int do_gettimeofday(struct timespec64 *ts);

#endif  /*KTIMER_H*/
