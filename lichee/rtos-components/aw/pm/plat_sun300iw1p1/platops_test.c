/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#include <hal_cmd.h>
#include <sunxi_hal_wuptimer.h>
#include <sunxi_hal_rtc.h>
#include <hal_gpio.h>
#include <hal_interrupt.h>
#include <hal_ccu.h>
#include <hal_log.h>
#include <hal_pwrctrl.h>

#include <pm_base.h>
#include <pm_adapt.h>
#include <pm_debug.h>
#include <pm_mem.h>
#include <pm_testlevel.h>
#include <pm_rpcfunc.h>
#include <pm_state.h>
#include <pm_wakesrc.h>
#include <pm_devops.h>
#include <pm_task.h>
#include <pm_platops.h>
#include <pm_suspend.h>
#include <heap_retain.h>

//#define PM_TEST_FOR_WUPIO
//#define PM_TEST_FOR_WUPTIMER
//#define PM_TEST_FOR_ALARM
//#define PM_TEST_FOR_CPU_CTRL

#define CPUS_WUPIO_IRQ      (MAKE_IRQn(186U, 0))
#define CPUS_WUPTIMER_IRQ   (MAKE_IRQn(181U, 0))
#define CPUS_ALARM0_IRQ     (MAKE_IRQn(182U, 0))
#define CPUS_ALARM1_IRQ     (MAKE_IRQn(183U, 0))
#define CPUS_WLAN_IRQ       (MAKE_IRQn(175U, 0))

#define MS_TO_32K(ms)               (ms * 100000 /3125)

#ifdef CONFIG_PM_HEAP_RETAIN
static int cmd_heap_retain_set_cmp(int argc, char **argv)
{
	uint32_t ext_cmp;
	uint32_t int_cmp;

	if (argc != 3) {
		printf("param error\n");
		return -1;
	}

	ext_cmp = atoi(argv[1]);
	int_cmp = atoi(argv[2]);
	printf("set cmp ext: %d int: %d\n", ext_cmp, int_cmp);
	heap_retain_set_cmp(HEAP_RETAIN_INDEX_EXT, ext_cmp);
	heap_retain_set_cmp(HEAP_RETAIN_INDEX_INT, int_cmp);

	return 0;
}
FINSH_FUNCTION_EXPORT_CMD(cmd_heap_retain_set_cmp, heap_retain_set_cmp, heap_retain_set_cmp)
#endif

#ifdef PM_TEST_FOR_WUPIO
#define TEST_WAKEUP_IO           (GPIO_PL7)
#define TEST_WAKEUP_IO_MASK      (PRCM_WAKE_IO_7)
#define TEST_WAKEUP_IO_WAKEEVT   (PM_WAKEEVT_WAKEUP_IO_7)
#define SUXNI_IRQ_WUPIO          (CPUS_WUPIO_IRQ)
static pm_wakesrc_t *wupio_ws = NULL;
static hal_irqreturn_t hal_wupio_irq(void *dev_id)
{
	uint32_t index;

	if (HAL_PRCM_WakeupIOGetEventDetected(TEST_WAKEUP_IO_MASK)) {
		HAL_PRCM_WakeupIOClearEventDetected(TEST_WAKEUP_IO_MASK);
		hal_log_info("wupio enter irq\n");
		pm_wakesrc_relax(wupio_ws, PM_RELAX_WAKEUP);
		index = HAL_PRCM_WakeupIOxMask2Index(TEST_WAKEUP_IO_MASK);
		HAL_PRCM_EnableWakeupIOx(index, 0);
		HAL_PRCM_WakeupIODisableGlobal();
		hal_disable_irq(SUXNI_IRQ_WUPIO);
		hal_free_irq(SUXNI_IRQ_WUPIO);
	}
	HAL_PRCM_WakeupIOClearEventStatus();
	return HAL_IRQ_OK;
}

int cmd_rtos_test_wupio(int argc, char **argv)
{
	uint32_t index;
	uint32_t val;
	uint32_t mode;
	uint32_t sub_mode;

	hal_log_info("cmd test wuptimer\n");

	if (argc != 3) {
		hal_log_info("param error\n");
		return -1;
	}

	mode = strtol(argv[1], NULL, 0);
	sub_mode = strtol(argv[2], NULL, 0);

	if (wupio_ws == NULL) {
		wupio_ws = pm_wakesrc_register(CPUS_WUPIO_IRQ, "test_wupio");
		if (wupio_ws == NULL) {
			return -1;
		}
	}

	HAL_CCU_ResetCPUX(0);
	HAL_CCU_EnableCPUXClk(0);
	HAL_CCU_EnableCPUXMtClk(0);
	HAL_PWRCTRL_EnableCPUXPowerDomain(0);
	pm_log("cpux reset and power down\n");

	/* set pwrctrl wakeup mask */
	val = hal_readl(0x4A011020);
	val |= (1 << 2);
	hal_writel(val, 0x4A011020);
	while (!(hal_readl(0x4A011020) & (1 << 2)));

	/* enable irq */
	hal_request_irq(SUXNI_IRQ_WUPIO, hal_wupio_irq, "", NULL);
	hal_enable_irq(SUXNI_IRQ_WUPIO);

	/* pinmux set input */
	hal_gpio_pinmux_set_function(TEST_WAKEUP_IO, GPIO_MUXSEL_IN);
	hal_gpio_set_pull(TEST_WAKEUP_IO, GPIO_PULL_UP);
	hal_gpio_set_direction(TEST_WAKEUP_IO, GPIO_DIRECTION_INPUT);

	/* config wup io */
	index = HAL_PRCM_WakeupIOxMask2Index(TEST_WAKEUP_IO_MASK);
	HAL_PRCM_SetWakeupDebClk0(0);
	HAL_PRCM_SetWakeupIOxDebSrc(index, PRCM_WAKEUP_IOX_DEB_CLK0_SRC);
	HAL_PRCM_SetWakeupIOxDebounce(PRCM_WAKEUP_IO_DEB_CYCLES_L, index, 0);
	HAL_PRCM_WakeupIOEnableCfgHold(TEST_WAKEUP_IO_MASK);
	HAL_PRCM_WakeupIOSetFallingEvent(TEST_WAKEUP_IO_MASK);
	HAL_PRCM_WakeupIOClearEventDetected(TEST_WAKEUP_IO_MASK);
	HAL_PRCM_WakeupIOEnableGlobal();
	HAL_PRCM_EnableWakeupIOx(index, 1);
	pm_log("inti wupio\n");
	/* standby mode is 2, hibernation mode is 3 */
	if (mode == 2) {
		pm_set_standby_mode(sub_mode);
	}
	pm_suspend_request(PM_MODE_STANDBY);
	return 0;
}
FINSH_FUNCTION_EXPORT_CMD(cmd_rtos_test_wupio, rtos_test_wupio, wakeup_test_tools)
#endif

#if PM_TEST_FOR_WUPTIMER
static uint32_t wuptimer_cnt = 0;
static uint32_t wuptimer_times = 0;
static pm_wakesrc_t *wuptimer_ws = NULL;
static int cmd_wuptimer_callback(void)
{
	hal_log_info("wuptimer enter irq\n");
	pm_wakesrc_stay_awake(wuptimer_ws);
	hal_wuptimer_enable(0);
	pm_wakesrc_relax(wuptimer_ws, PM_RELAX_WAKEUP);
	return 0;
}

int cmd_rtos_test_wuptimer(int argc, char **argv)
{
	uint32_t interval;
	uint32_t mode;
	uint32_t sub_mode;

	hal_log_info("cmd test wuptimer\n");

	if (argc != 5) {
		hal_log_info("param error\n");
		return -1;
	}

	mode = strtol(argv[1], NULL, 0);
	sub_mode = strtol(argv[2], NULL, 0);
	interval = strtol(argv[3], NULL, 0);
	wuptimer_times = strtol(argv[4], NULL, 0);
	wuptimer_cnt = 0;

	if (wuptimer_ws == NULL) {
		wuptimer_ws = pm_wakesrc_register(CPUS_WUPTIMER_IRQ, "test_wuptimer");
		if (wuptimer_ws == NULL) {
			return -1;
		}
	}

	HAL_CCU_ResetCPUX(0);
	HAL_CCU_EnableCPUXClk(0);
	HAL_CCU_EnableCPUXMtClk(0);
	HAL_PWRCTRL_EnableCPUXPowerDomain(0);
	pm_log("cpux reset and power down\n");

	hal_wuptimer_init();
	hal_wuptimer_register_callback(cmd_wuptimer_callback);
	hal_wuptimer_set_interval(MS_TO_32K(interval));
	hal_wuptimer_enable(1);
	pm_log("init wuptimer\n");
	/* standby mode is 2, hibernation mode is 3 */
	if (mode == 2) {
		pm_set_standby_mode(sub_mode);
	}
	pm_suspend_request(PM_MODE_STANDBY);
	return 0;
}
FINSH_FUNCTION_EXPORT_CMD(cmd_rtos_test_wuptimer, rtos_test_wuptimer, wakeup_test_tools)
#endif

#ifdef PM_TEST_FOR_ALARM
#ifdef CONFIG_DRIVERS_RTC
static pm_wakesrc_t *rtc_alarm_ws = NULL;

static int rtc_alarm_callback(void)
{
	hal_log_info("rtc alarm interrupt\n");
	pm_wakesrc_relax(rtc_alarm_ws, PM_RELAX_WAKEUP);
	return 0;
}

static int cmd_rtos_test_alarm(int argc, char **argv)
{
	unsigned int enable = 1;
	unsigned int sec = 0;
	struct rtc_time rtc_tm;
	struct rtc_wkalrm wkalrm;

	if (argc != 2) {
		hal_log_info("param error\n");
		return -1;
	}

	sec = atoi(argv[1]);
	if (sec > 60) {
		hal_log_info("please take less than 60 seconds\n");
	}
	hal_log_info("rtc alarm sec: %d\n", sec);

	if (rtc_alarm_ws == NULL) {
		rtc_alarm_ws = pm_wakesrc_register(CPUS_ALARM0_IRQ, "rtc_alarm_ws");
		if (rtc_alarm_ws  == NULL) {
			hal_log_info("rtc_alarm_ws create fail\n");
		}
	}

	hal_rtc_init();
	hal_rtc_register_callback(rtc_alarm_callback);

	if (hal_rtc_gettime(&rtc_tm))
		hal_log_info("sunxi rtc gettime error\n");

	wkalrm.enabled = 1;
	wkalrm.time = rtc_tm;
	wkalrm.time.tm_sec = 0;
	wkalrm.time.tm_sec += sec;
	rtc_tm.tm_sec = 0;

	hal_log_info("set rtc time %04d-%02d-%02d %02d:%02d:%02d\n",
			rtc_tm.tm_year + 1900, rtc_tm.tm_mon + 1, rtc_tm.tm_mday,
			rtc_tm.tm_hour, rtc_tm.tm_min, rtc_tm.tm_sec);

	if (hal_rtc_settime(&rtc_tm))
		hal_log_info("sunxi rtc settime error\n");

	hal_log_info("set alarm time %04d-%02d-%02d %02d:%02d:%02d\n",
			wkalrm.time.tm_year + 1900, wkalrm.time.tm_mon + 1, wkalrm.time.tm_mday,
			wkalrm.time.tm_hour, wkalrm.time.tm_min, wkalrm.time.tm_sec);

	if (hal_rtc_setalarm(&wkalrm))
		hal_log_info("sunxi rtc setalarm error\n");

	hal_rtc_alarm_irq_enable(enable);

	return 0;
}
FINSH_FUNCTION_EXPORT_CMD(cmd_rtos_test_alarm, rtos_test_alarm, wakeup_test_tools)
#endif
#endif

#ifdef PM_TEST_FOR_CPU_CTRL
static void cmd_core_ctrl_callback(pm_core_status_t status)
{
	if (status == PM_CORE_STATUS_OPENED) {
		printf("open core 0 finish\n");
	} else if (status == PM_CORE_STATUS_CLOSED) {
		printf("close core 0 finish\n");
	}
}

static int cmd_open_core(int argc, char **argv)
{
	uint32_t core_index;

	if (argc != 2) {
		printf("param error\n");
		return -1;
	}

	core_index = atoi(argv[1]);
	pm_platops_register_core_status_callback(core_index, cmd_core_ctrl_callback);
	if (pm_platops_open_core(core_index)) {
		printf("open core_%d fail\n", core_index);
		return -1;
	}
	printf("open core_%d start\n", core_index);

	return 0;
}
FINSH_FUNCTION_EXPORT_CMD(cmd_open_core, open_core, open_core)

static int cmd_close_core(int argc, char **argv)
{
	uint32_t core_index;

	if (argc != 2) {
		printf("param error\n");
		return -1;
	}

	core_index = atoi(argv[1]);
	pm_platops_register_core_status_callback(core_index, cmd_core_ctrl_callback);
	if (pm_platops_close_core(core_index)) {
		printf("close core_%d fail\n", core_index);
		return -1;
	}
	printf("close core_%d start\n", core_index);

	return 0;
}
FINSH_FUNCTION_EXPORT_CMD(cmd_close_core, close_core, close_core)

static int cmd_set_core_callback(int argc, char **argv)
{
	uint32_t core_index;

	if (argc != 2) {
		printf("param error\n");
		return -1;
	}

	core_index = atoi(argv[1]);
	pm_platops_register_core_status_callback(core_index, cmd_core_ctrl_callback);
	printf("set core_%d callback\n", core_index);

	return 0;
}
FINSH_FUNCTION_EXPORT_CMD(cmd_set_core_callback, set_core_callback, set_core_callback)

static pm_wakesrc_t *cpux_wuptimer_ws = NULL;
static int cmd_cpux_wuptimer_callback(void)
{
	hal_log_info("cpux wuptimer interrupt\n");
	pm_wakesrc_relax(cpux_wuptimer_ws, PM_RELAX_WAKEUP);
	return 0;
}

static int cmd_set_wuptimer(int argc, char **argv)
{
	uint32_t time_ms;

	if (argc != 2) {
		printf("param error\n");
		return -1;
	}

	time_ms = atoi(argv[1]);
	if (cpux_wuptimer_ws == NULL) {
		cpux_wuptimer_ws = pm_wakesrc_register(CPUS_WUPTIMER_IRQ, "cpux_wuptimer_ws");
		if (cpux_wuptimer_ws  == NULL) {
			hal_log_info("cpux_wuptimer_ws create fail\n");
		}
	}
	hal_wuptimer_init();
	hal_wuptimer_register_callback(cmd_cpux_wuptimer_callback);
	hal_wuptimer_enable(0);
	hal_wuptimer_set_interval(time_ms * 32);
	hal_wuptimer_enable(1);

	return 0;
}
FINSH_FUNCTION_EXPORT_CMD(cmd_set_wuptimer, set_wuptimer, set_wuptimer)


static int cmd_enter_suspend(int argc, char **argv)
{
	uint32_t mode;

	if (argc != 2) {
		printf("param error\n");
		return -1;
	}

	mode = atoi(argv[1]);
	if (mode == 0) {
		/* enter supeer standby */
		printf("enter super standby\n");
		pm_set_standby_mode(PM_STANDBY_MODE_SUPER);
		pm_suspend_request(PM_MODE_STANDBY);
	} else if (mode == 1) {
		/* enter ultra standby */
		printf("enter ultra standby\n");
		pm_set_standby_mode(PM_STANDBY_MODE_ULTRA);
		pm_suspend_request(PM_MODE_STANDBY);
	} else if (mode == 2) {
		/* enter hibernation */
		printf("enter hibernation\n");
		pm_suspend_request(PM_MODE_HIBERNATION);
	} else {
		printf("enter suspend fail\n");
		return -1;
	}

	return 0;
}
FINSH_FUNCTION_EXPORT_CMD(cmd_enter_suspend, enter_suspend, enter_suspend)
#endif

