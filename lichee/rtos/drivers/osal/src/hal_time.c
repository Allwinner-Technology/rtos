/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#include <string.h>

#include <ktimer.h>
#include <hal_time.h>
#include <hal_status.h>
#include <hw_timestamp.h>

extern void sleep(int seconds);
extern int usleep(int usecs);
extern void udelay(unsigned int us);

int msleep(unsigned int msecs)
{
    usleep(msecs * 1000);

    return HAL_OK;
}

int hal_sleep(unsigned int secs)
{
    sleep(secs);
    return HAL_OK;
}

int hal_usleep(unsigned int usecs)
{
    usleep(usecs);
    return HAL_OK;
}

int hal_msleep(unsigned int msecs)
{
    msleep(msecs);
    return HAL_OK;
}

void hal_udelay(unsigned int us)
{
    udelay(us);
}

void hal_mdelay(unsigned int ms)
{
    hal_udelay(ms * 1000);
}

void hal_sdelay(unsigned int s)
{
    hal_mdelay(s * 1000);
}

uint64_t hal_get_timestamp(void)
{
    return hw_get_timestamp_us();
}

uint64_t hal_get_timestamp_ns(void)
{
    return hw_get_timestamp_ns();
}

uint64_t hal_get_count_value(void)
{
    return hw_get_count_value();
}

uint32_t hal_get_count_freq(void)
{
    return hw_get_count_freq();
}

/* legacy API, it will be deprecated and removed in the future */
uint64_t hal_gettime_ns(void)
{
    return hw_get_timestamp_ns();
}
