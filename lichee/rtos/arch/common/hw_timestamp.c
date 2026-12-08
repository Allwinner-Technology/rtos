/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#include <hw_timestamp.h>
#include <ktimer.h>
#include <sunxi_hal_common.h>
#include <compiler.h>
#include <limits.h>
#include <awlog.h>
#include <console.h>

//#define CONFIG_TIMESTAMP_DEBUG

static clock_source_t *g_cs;
/*
 * mul_u64_u32_shr - safe 64-bit multiplication with shift
 *
 * Computes (a * mul) >> shift without overflow.
 * Linux kernel implementation from include/linux/math64.h.
 */
static inline uint64_t mul_u64_u32_shr(uint64_t a, uint32_t mul, uint8_t shift)
{
	uint32_t ah, al;
	uint64_t ret;

	al = a;
	ah = a >> 32;

	ret = ((uint64_t)al * mul) >> shift;
	if (ah)
		ret += ((uint64_t)ah * mul) << (32 - shift);

	return ret;
}

static inline uint64_t clocksource_cyc2ns(clock_source_t *cs, uint64_t cycles)
{
	return mul_u64_u32_shr(cycles, cs->cyc2ns.mult, cs->cyc2ns.shift);
}

static inline uint64_t clocksource_cyc2us(clock_source_t *cs, uint64_t cycles)
{
	return mul_u64_u32_shr(cycles, cs->cyc2us.mult, cs->cyc2us.shift);
}

static inline uint64_t clocksource_ns2cyc(clock_source_t *cs, uint64_t ns)
{
	return mul_u64_u32_shr(ns, cs->ns2cyc.mult, cs->ns2cyc.shift);
}

static inline uint64_t clocksource_us2cyc(clock_source_t *cs, uint64_t us)
{
	return mul_u64_u32_shr(us, cs->us2cyc.mult, cs->us2cyc.shift);
}

static void clocks_calc_mult_shift(uint32_t *mult, uint32_t *shift, uint32_t from, uint32_t to, uint32_t maxsec)
{
	uint64_t tmp;
	uint32_t sft, sftacc= 32;

	/*
	 * Calculate the shift factor which is limiting the conversion
	 * range:
	 */
	tmp = ((uint64_t)maxsec * from) >> 32;
	while (tmp) {
		tmp >>=1;
		sftacc--;
	}

	/*
	 * Find the conversion shift/mult pair which has the best
	 * accuracy and fits the maxsec conversion range:
	 */
	for (sft = 32; sft > 0; sft--) {
		tmp = (uint64_t) to << sft;
		tmp += from / 2;
		tmp /= from;
		if ((tmp >> sftacc) == 0)
			break;
	}
	*mult = tmp;
	*shift = sft;
}

static int clocksource_init_scale(clock_source_t *cs)
{
	uint64_t sec;
	uint32_t freq = cs->freq;

	if (g_cs) {
		pr_info("current clocksource is %s, ignore %s\n", g_cs->name, cs->name);
		return 0;
	}

	if (freq) {
		sec = cs->mask;
		sec /= freq;

		if (!sec)
			sec = 1;
		else if (sec > 600 && cs->mask > UINT_MAX)
			sec = 600;

		clocks_calc_mult_shift(&cs->cyc2ns.mult, &cs->cyc2ns.shift, freq, NSEC_PER_SEC, sec);
		clocks_calc_mult_shift(&cs->cyc2us.mult, &cs->cyc2us.shift, freq, USEC_PER_SEC, sec);

		clocks_calc_mult_shift(&cs->ns2cyc.mult, &cs->ns2cyc.shift, NSEC_PER_SEC, freq, sec);
		clocks_calc_mult_shift(&cs->us2cyc.mult, &cs->us2cyc.shift, USEC_PER_SEC, freq, sec);
	}

	g_cs = cs;

	return 0;
}

uint64_t hw_get_count_value(void)
{
	if (unlikely(!g_cs)) {
		return 0;
	}

	return g_cs->read(g_cs);
}

uint64_t hw_get_timestamp_us(void)
{
	uint64_t cyc;

	if (unlikely(!g_cs)) {
		return 0;
	}

	cyc = g_cs->read(g_cs);
	return clocksource_cyc2us(g_cs, cyc);
}

uint64_t hw_get_timestamp_ns(void)
{
	uint64_t cyc;

	if (unlikely(!g_cs)) {
		return 0;
	}

	cyc = g_cs->read(g_cs);
	return clocksource_cyc2ns(g_cs, cyc);
}

uint32_t hw_get_count_freq(void)
{
	if (unlikely(!g_cs)) {
		return 0;
	}

	return g_cs->freq;
}

void udelay(unsigned int us)
{
	uint64_t cyc = 0;

	if (unlikely(!g_cs)) {
		pr_err("no available clock_source\n");
		return;
	}

	cyc = g_cs->read(g_cs);
	cyc += clocksource_us2cyc(g_cs, us);

	while (hw_get_count_value() <= cyc);
}

void mdelay(uint32_t ms)
{
	udelay(ms * 1000);
}

void sdelay(uint32_t sec)
{
	mdelay(sec * 1000);
}

int64_t ktime_get(void)
{
	return hw_get_timestamp_ns();
}

int do_gettimeofday(struct timespec64 *ts)
{
	hal_assert(ts != NULL);

	int64_t nsecs = hw_get_timestamp_ns();

	ts->tv_sec  = nsecs / NSEC_PER_SEC;
	ts->tv_nsec = nsecs % NSEC_PER_SEC;

	return 0;
}

int hw_timestamp_init(clock_source_t *cs)
{
	return clocksource_init_scale(cs);
}

#ifdef CONFIG_TIMESTAMP_DEBUG
int cmd_timestamp(int argc, char *argv[])
{
	clock_source_t *cs = g_cs;

	(void)cs;
	(void)argc;
	(void)argv;

	pr_info("clock_source name : %s\n", cs->name);
	pr_info("    freq : %u mask: 0x%llx\n", cs->freq, (unsigned long long)cs->mask);
	pr_info("    cyc2ns: mult: %u, shift: %u\n", cs->cyc2ns.mult, cs->cyc2ns.shift);
	pr_info("    cyc2us: mult: %u, shift: %u\n", cs->cyc2us.mult, cs->cyc2us.shift);
	pr_info("    ns2cyc: mult: %u, shift: %u\n", cs->ns2cyc.mult, cs->ns2cyc.shift);
	pr_info("    us2cyc: mult: %u, shift: %u\n", cs->us2cyc.mult, cs->us2cyc.shift);

	return 0;
}
FINSH_FUNCTION_EXPORT_CMD(cmd_timestamp, timestamp_info, print timestamp info)
#endif