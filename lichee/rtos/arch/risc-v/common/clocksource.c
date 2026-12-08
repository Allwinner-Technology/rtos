/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#include <stdint.h>
#include <stddef.h>
#include <ktimer.h>
#include <stdio.h>
#include <timex.h>
#include <inttypes.h>
#include <csr.h>
#include <sunxi_hal_common.h>

#ifdef CONFIG_DRIVERS_CCMU
#include <hal_clk.h>
#endif

#include <hw_timestamp.h>

#define HW_TS_DEV_DEFAULT_COUNT_FREQ (CONFIG_ARCH_TIMER_HZ)
#define HW_TS_DEV_MIN_COUNT_FREQ 1000000

static u64 arch_counter_read(struct clock_source *cs)
{
	(void)cs;

	return get_cycles64();
}

static struct clock_source riscv_arch_timer = {
	.name = "arch_timer",
	.read = arch_counter_read,
	.mask = CLOCKSOURCE_MASK(63),
};

int arch_timestamp_init(void)
{
	int ret = 0;
	uint32_t count_freq = 0;

#ifdef CONFIG_DRIVERS_CCMU
	count_freq = hal_clock_get_hosc_freq();
#endif

	if (!count_freq)
	{
		count_freq = HW_TS_DEV_DEFAULT_COUNT_FREQ;
	}

	if (count_freq < HW_TS_DEV_MIN_COUNT_FREQ)
	{
		ret = -1;
		count_freq = HW_TS_DEV_MIN_COUNT_FREQ;
	}

	riscv_arch_timer.freq = count_freq;

	return ret;
}

void timekeeping_init(void)
{
	arch_timestamp_init();
	hw_timestamp_init(&riscv_arch_timer);
}

/* legacy API, it will be deprecated and removed in the future */
#ifdef CONFIG_ARCH_SUN20IW2P1
uint32_t arch_timer_get_cntfrq(void)
{
	return riscv_arch_timer.freq;
}
#endif

void timestamp(char *tag)
{
	struct timespec64 ts;
	do_gettimeofday(&ts);

	printf("[TSM]: %*.*s]:sec %" PRId64 ", nsec %d.\n", 12, 12, tag, ts.tv_sec, ts.tv_nsec);
}
