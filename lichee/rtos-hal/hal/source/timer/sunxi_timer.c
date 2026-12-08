/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#include "sunxi_timer.h"
#include "platform_timer.h"
#include "aw_common.h"
#include <hal_clk.h>
#include <stdlib.h>
#include <hal_interrupt.h>

static struct sunxi_timer g_timer[SUNXI_TMR_NUM];

static hal_irqreturn_t sunxi_timer_irq_handle(void *dev)
{
	struct sunxi_timer *timer = (struct sunxi_timer *)dev;

	/* clear pending */
	hal_writel((0x1 << timer->timer_id), (unsigned long)TIMER_IRQ_ST_REG);

	/*callback*/
	if (timer->callback != NULL)
	{
		timer->callback(timer->param);
	}

	return 0;
}

static void sunxi_timer_sync(uint32_t timer)
{
	uint32_t old = hal_readl((unsigned long)TIMER_CNTVAL_REG(timer));

	while ((old - hal_readl((unsigned long)TIMER_CNTVAL_REG(timer))) < TIMER_SYNC_TICKS)
	{
		int i = 10;
		while (i--);
		break;
	}
}

void sunxi_timer_stop(uint32_t timer)
{
	uint32_t val = hal_readl((unsigned long)TIMER_CTL_REG(timer));

	hal_writel(val & ~TIMER_CTL_ENABLE, (unsigned long)TIMER_CTL_REG(timer));

	sunxi_timer_sync(timer);
}

void sunxi_timer_start(uint32_t timer, bool periodic)
{
	uint32_t val = hal_readl((unsigned long)TIMER_CTL_REG(timer));

	if (periodic)
	{
		val &= ~TIMER_CTL_ONESHOT;
	}
	else
	{
		val |= TIMER_CTL_ONESHOT;
	}

	val |= TIMER_CTL_CLK_PRES(0);           //24M
	val &= ~TIMER_CTL_CLK_SRC(0x3);
	val |= TIMER_CTL_CLK_SRC(TIMER_CTL_CLK_SRC_OSC24M);

	hal_writel(val | TIMER_CTL_ENABLE | TIMER_CTL_RELOAD, (unsigned long)TIMER_CTL_REG(timer));
}

static void sunxi_timer_setup(uint32_t tick, uint32_t timer)
{
	hal_writel(tick, (unsigned long)TIMER_INTVAL_REG(timer));
}

int sunxi_timer_set_oneshot(uint32_t delay_us, uint32_t timer, timer_callback callback, void *callback_param)
{
	unsigned long irq_flags;
#ifdef TIMER_APB1_CLK
	uint32_t mclk_rate;

	hal_clk_t ahb1 = hal_clock_get(TIMER_APB_CLK_TYPE, TIMER_APB1_CLK);
	if (ahb1) {
		mclk_rate = hal_clk_get_rate(ahb1);
	} else {
		mclk_rate = 24000000;
		printf("hal_clk_get_rate failed, use default rate 24M\n");
	}
	uint32_t tick = delay_us * (mclk_rate / 1000000);
#else
	uint32_t tick = delay_us * 24;
#endif

	if (tick < g_timer[timer].min_delta_ticks || tick > g_timer[timer].max_delta_ticks)
	{
		return -1;
	}

	if (callback != NULL)
	{
		irq_flags = hal_spin_lock_irqsave(&g_timer[timer].spinlock);
		g_timer[timer].callback = callback;
		g_timer[timer].param = callback_param;
		hal_spin_unlock_irqrestore(&g_timer[timer].spinlock, irq_flags);
	}

	sunxi_timer_stop(timer);

	sunxi_timer_setup(tick, timer);

	sunxi_timer_start(timer, false);

	return 0;
}

int sunxi_timer_set_periodic(uint32_t delay_us, uint32_t timer, timer_callback callback, void *callback_param)
{
	unsigned long irq_flags;
#ifdef TIMER_APB1_CLK
	uint32_t mclk_rate;

	hal_clk_t ahb1 = hal_clock_get(TIMER_APB_CLK_TYPE, TIMER_APB1_CLK);
	if (ahb1) {
		mclk_rate = hal_clk_get_rate(ahb1);
	} else {
		mclk_rate = 24000000;
		printf("hal_clk_get_rate failed, use default rate 24M\n");
	}

	uint32_t tick = delay_us * (mclk_rate / 1000000);
#else
	uint32_t tick = delay_us * 24;
#endif

	if (tick < g_timer[timer].min_delta_ticks || tick > g_timer[timer].max_delta_ticks)
	{
		return -1;
	}

	if (callback != NULL)
	{
		irq_flags = hal_spin_lock_irqsave(&g_timer[timer].spinlock);
		g_timer[timer].callback = callback;
		g_timer[timer].param = callback_param;
		hal_spin_unlock_irqrestore(&g_timer[timer].spinlock, irq_flags);
	}

	sunxi_timer_stop(timer);

	sunxi_timer_setup(tick, timer);

	sunxi_timer_start(timer, true);

	return 0;
}

#ifdef CONFIG_COMPONENTS_PM
static u32 regs_addr[] = {
	TIMER_IRQ_EN_REG,
	TIMER_CTL_REG(0),
	TIMER_INTVAL_REG(0),
	TIMER_CNTVAL_REG(0),
	TIMER_CTL_REG(1),
	TIMER_INTVAL_REG(1),
	TIMER_CNTVAL_REG(1),
};
static u32 regs_backup[ARRAY_SIZE(regs_addr)];
static inline void save_regs(void)
{
	int i;
	for (i = 0; i < ARRAY_SIZE(regs_addr); i++)
		regs_backup[i] = readl(regs_addr[i]);
}

static inline void restore_regs(void)
{
	int i;
	for (i = 0; i < ARRAY_SIZE(regs_addr); i++)
		writel(regs_backup[i], regs_addr[i]);
}
static int hal_timer_suspend(struct pm_device *dev, suspend_mode_t mode)
{
	uint32_t timer = (uint32_t)((uintptr_t)dev->data);
	save_regs();
	sunxi_timer_stop(timer);
	printf("timer suspend end\n");
	return 0;
}

static int hal_timer_resume(struct pm_device *dev, suspend_mode_t mode)
{
	uint32_t timer = (uint32_t)((uintptr_t)dev->data);
	restore_regs();
	sunxi_timer_start(timer, 0);
	printf("timer resume end\n");
	return 0;
}

struct pm_devops pm_timer_ops = {
	.suspend = hal_timer_suspend,
	.resume = hal_timer_resume,
};
#endif

int sunxi_timer_init(hal_timer_id_t id)
{
	uint32_t val;
	char name[32];

	hal_spin_lock_init(&g_timer[id].spinlock);
	/* disable all hrtimer */
	val = hal_readl((unsigned long)TIMER_CTL_REG(id));
	hal_writel(val & ~TIMER_CTL_ENABLE, (unsigned long)TIMER_CTL_REG(id));

	/* clear pending */
	hal_writel((0x1 << id), (unsigned long)TIMER_IRQ_ST_REG);

	g_timer[id].timer_id = id;
	g_timer[id].clk_rate = 24000000;      //ahb1,should get form clk driver
#ifdef TIMER_APB1_CLK
	hal_clk_t ahb1 = hal_clock_get(TIMER_APB_CLK_TYPE, TIMER_APB1_CLK);
	if (ahb1)
		g_timer[id].clk_rate = hal_clk_get_rate(ahb1);
	hal_clock_put(ahb1);
#endif

#ifdef TIMER_CLK_CTRL_T
	hal_clk_t ahb = hal_clock_get(TIMER_APP_CLK_TYPE, TIMER_CLK_ID);
	hal_clk_status_t ret = hal_clock_enable(ahb);
	if (ret < 0) {
		printf("fail to enable timer bus gate clk , status : %d\n", ret);
	}
	hal_clock_put(ahb);

	struct reset_control *reset = hal_reset_control_get(TIMER_APP_RESET_TYPE, TIMER_RESET_ID);
	if (!reset) {
		printf("Failed to get reset control\n");
	}

	int ret_set = hal_reset_control_deassert(reset);
	if (ret_set) {
		printf("Failed to set reset control\n");
	}
	hal_reset_control_put(reset);
#endif

	g_timer[id].irq = SUNXI_IRQ_TMR(id);
	g_timer[id].min_delta_ticks = TIMER_SYNC_TICKS;
	g_timer[id].max_delta_ticks = 0xffffffff;
	g_timer[id].callback = NULL;
	g_timer[id].param = NULL;

	snprintf(name, 32, "timer%d", id);

	if (hal_request_irq(g_timer[id].irq, sunxi_timer_irq_handle,
				name, &g_timer[id]) < 0)
	{
		return -1;
	}

	/*enable timer irq*/
	val = hal_readl((unsigned long)TIMER_IRQ_EN_REG);
	val |= TIMER_IRQ_EN(id);
	hal_writel(val, (unsigned long)TIMER_IRQ_EN_REG);

	/* enable irq */
	hal_enable_irq(g_timer[id].irq);
#ifdef CONFIG_COMPONENTS_PM
	g_timer[id].pm.data = (void *)id;
	g_timer[id].pm.name = "sunxi_timer";
	g_timer[id].pm.ops = &pm_timer_ops;
	pm_devops_register(&g_timer[id].pm);
#endif
	return 0;
}

int sunxi_timer_uninit(hal_timer_id_t id)
{
#ifdef CONFIG_COMPONENTS_PM
	pm_devops_unregister(&g_timer[id].pm);
#endif

	hal_disable_irq(g_timer[id].irq);
	hal_free_irq(g_timer[id].irq);

	hal_spin_lock_deinit(&g_timer[id].spinlock);

#ifdef TIMER_CLK_CTRL_T
	struct reset_control *reset = hal_reset_control_get(TIMER_APP_RESET_TYPE, TIMER_RESET_ID);
	if (!reset) {
		printf("Failed to get reset control\n");
		return -1;
	}

	int ret_set = hal_reset_control_assert(reset);
	if (ret_set) {
		printf("Failed to set reset control\n");
		return -1;
	}
	hal_reset_control_put(reset);

	hal_clk_t ahb = hal_clock_get(TIMER_APP_CLK_TYPE, TIMER_CLK_ID);
	if (ahb) {
		hal_clk_status_t ret = hal_clock_disable(ahb);
		if (ret < 0) {
		printf("Failed to disable timer bus gate clk , status : %d\n", ret);
		return ret;
		}
	}
	hal_clock_put(ahb);
#endif
	return 0;
}
