/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef __SUNXI_TIMER_H__
#define __SUNXI_TIMER_H__

#include <stdint.h>
#include <sunxi_hal_common.h>
#include <sunxi_hal_timer.h>
#ifdef CONFIG_COMPONENTS_PM
#include <pm_devops.h>
#endif

#include <hal_atomic.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TIMER_INFO(fmt, arg...) printf("TIMER : %s()%d "fmt, __func__, __LINE__, ##arg)

#ifndef BIT
#define BIT(_x) (1UL << (_x))
#endif

#define TIMER_IRQ_EN_REG    (SUNXI_TMR_PBASE + 0x00)
#define TIMER_IRQ_EN(val)       BIT(val)
#define TIMER_IRQ_ST_REG    (SUNXI_TMR_PBASE + 0x04)
#define TIMER_IRQ_CLEAR(val)        BIT(val)
#define TIMER_CTL_REG(val)  (SUNXI_TMR_PBASE + 0x10 * val + 0x10)
#define TIMER_CTL_ENABLE        BIT(0)
#define TIMER_CTL_RELOAD        BIT(1)
#define TIMER_CTL_CLK_SRC(val)      (((val) & 0x3) << 2)
#define TIMER_CTL_CLK_SRC_OSC24M        (1)
#define TIMER_CTL_CLK_PRES(val)     (((val) & 0x7) << 4)
#define TIMER_CTL_ONESHOT       BIT(7)
#define TIMER_INTVAL_REG(val)   (SUNXI_TMR_PBASE + 0x10 * (val) + 0x14)
#define TIMER_CNTVAL_REG(val)   (SUNXI_TMR_PBASE + 0x10 * (val) + 0x18)

#define TIMER_SYNC_TICKS            3

struct sunxi_timer
{
    uint32_t timer_id;
    uint32_t ticks;
    uint32_t clk_rate;
    uint32_t irq;
    uint32_t min_delta_ticks;
    uint32_t max_delta_ticks;
    timer_callback callback;
    void *param;
#ifdef CONFIG_COMPONENTS_PM
    struct pm_device pm;
#endif
    hal_spinlock_t spinlock;
};

int sunxi_timer_set_oneshot(uint32_t delay_us, uint32_t timer, timer_callback callback, void *callback_param);
int sunxi_timer_set_periodic(uint32_t delay_us, uint32_t timer, timer_callback callback, void *callback_param);
void sunxi_timer_stop(uint32_t timer);
void sunxi_timer_start(uint32_t timer, bool periodic);
int sunxi_timer_init(hal_timer_id_t id);
int sunxi_timer_uninit(hal_timer_id_t id);

#ifdef CONFIG_DRIVERS_WAKEUP_TIMER
int sunxi_wuptimer_set_oneshot(uint32_t delay_us, uint32_t timer, timer_callback callback, void *callback_param);
int sunxi_wuptimer_set_periodic(uint32_t delay_us, uint32_t timer, timer_callback callback, void *callback_param);
int sunxi_wuptimer_init(hal_timer_id_t id);
void sunxi_wuptimer_start(uint32_t timer, bool periodic);
void sunxi_wuptimer_stop(uint32_t timer);
int sunxi_wuptimer_uninit(hal_timer_id_t id);
#endif

#ifdef __cplusplus
}
#endif

#endif
