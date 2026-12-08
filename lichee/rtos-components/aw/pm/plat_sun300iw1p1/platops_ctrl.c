/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */

#include <string.h>
#include <errno.h>
#include <sunxi-chips.h>
#include <hal_def.h>
#include <hal_osal.h>
#include <hal_interrupt.h>
#include <hal_cpux_cfg.h>
#include <hal_sysctrl.h>
#include <hal_pwrctrl.h>
#include <hal_ccu.h>
#include <hal_ts.h>
#include <hal_rtcwdg.h>
#include <hal_wakeup.h>
#include <hal_sram.h>
#include <hal_msgbox.h>
#include <hal_alarm.h>
#include <hal_queue.h>
#include <hal_cfg.h>
#include <hal_prcm.h>
#include <heap_backup.h>
#include <heap_retain.h>
#ifdef CONFIG_PM_HEAP_LEAK
#include <heap_leak.h>
#endif
#include <head.h>
#include <pm_base.h>
#include <pm_debug.h>
#include <pm_adapt.h>
#include <pm_plat.h>
#include <pm_task.h>
#include <pm_platops.h>
#include <pm_wakelock.h>
#include <pm_wakesrc.h>
#include <pm_suspend.h>
#include <pm_syscore.h>
#include <pm_client.h>
#include <load_image.h>
#include <hal_clk.h>
#include <flash_read.h>
#ifdef CONFIG_PM_STANDBY_MEMORY
#include <hal_mem.h>
#include <pm_mem.h>
#endif
#ifdef CONFIG_PM_STANDBY_COMPRESS
#include <pm_standby_compress.h>
#endif
#ifdef CONFIG_COMPONENTS_VIRT_LOG
#include <virt_log.h>
#endif
#ifdef CONFIG_PM_PLAT_DEBUG
#include <pm_plat_debug.h>
#endif
#include "sys/wlan_pm.h"
#include "standby_param_override.h"
#include "standby_uart_parse.h"

#define PMBOOT_ITEM_NAME                       ("pmboot")
#define PM_CLIENT_PRIORITY                     (PM_TASK_PRIORITY + 1)
#define PM_UBOOT_SHUTDOWN_PRIORITY             (PM_TASK_PRIORITY + 1)
#define PM_CPUX_CTRL_PRIORITY                 (PM_TASK_PRIORITY + 1)

#define WAKEUP_IO_MAX                          (8)
#define WAKEUP_ALARM_MAX                       (2)

#define MSGBOX_PM_REMOTE                       (1)
#define MSGBOX_PM_RECV_CHANNEL                 (3)
#define MSGBOX_PM_SEND_CHANNEL                 (3)

#define MSGBOX_PM_NOTIFY_RECV_CHANNEL          (2)
#define MSGBOX_PM_NOTIFY_SEND_CHANNEL          (2)
#define REMOTE_NOTIFY_PM_SUSPEND_PREPARE       (0xdbdb0011)
#define REMOTE_NOTIFY_PM_POST_SUSPEND          (0xdbdb0021)

#define CLIENT_CHANNEL_OPENSBI                 (0)
#define CLIENT_CHANNEL_KERNEL                  (1)

#define STEP_REC_HEAD                          (0)
#define STEP_REC_LEN                           (1)
#define STEP_REC_PAYLOAD                       (2)
#define RECV_PARAM_SIZE                        (5)

#define ARISC_MESSAGE_INITIALIZED              (0x02)
#define ARISC_MESSAGE_ATTR_SOFTSYN             (1 << 0)
#define ARISC_MESSAGE_ATTR_HARDSYN             (1 << 1)
#define HEAD_CLR_RESULT(head)                  ((head) &= ~(0xff << 24))
#define ARISC_CPU_OP_REQ                       (0x22)
#define ARISC_SYS_OP_REQ                       (0x24)
#define ARISC_STANDBY_RESTORE_NOTIFY           (0x11)
#define ARISC_REQUIRE_WAKEUP_SRC_REQ           (0x23)
#define ARISC_CLEAR_WAKEUP_SRC_REQ             (0x25)
#define ARISC_SET_WAKEUP_SRC_REQ               (0x26)
#define ARISC_WAKEUP_IO_NUM                    (0x28)
#define ARISC_PWR_CFG                          (0x29)
#define ARISC_CPU_OP_SHUTDOWN_TYPE             (0x30)
#define ARISC_SET_WDG_PERIOD                   (0x17)

#define KERNEL_POST_SUSPEND_MSG                (0x80)
#define KERNEL_SUSPEND_PREARE_MSG              (0x81)
#define KERNEL_FLASH_INFO_MSG                  (0x82)
#define KERNEL_ENABLE_AOV_TIMER_MSG            (0x83)
#define KERNEL_TRIGGER_CPUX_SUSPEND            (0x84)
#define KERNEL_CPUX_OPEN_FINISH                (0x85)
#define KERNEL_STANDBY_PARAM_MSG               (0x86)

#define MS_TO_32K(ms)                          (ms * 32)

#define HEAD_GET_STATE(head)                   ((uint8_t)((head >> 0) & 0xff))
#define HEAD_GET_ATTR(head)                    ((uint8_t)((head >> 8) & 0xff))
#define HEAD_GET_TYPE(head)                    ((uint8_t)((head >> 16) & 0xff))
#define GET_LEN(data)                          ((uint16_t)(data & 0xffff))
#define GET_ROOT_IRQ(data)                     ((uint16_t)(data & 0x3ff))
#define GET_WAKESRC_TYPE(data)                 ((uint8_t)((data >> 30) & 0x3))
#define GET_WAKESRC_PARAM(data)                ((uint32_t)((data) & 0x3FFFFFFF))
#define GET_DEBUG_TIME(data)                   ((uint32_t)(data & 0x3fffffff))
#define DRAM_PARAM_ENTRY(name)                 {.string = #name, .offset = offsetof(__dram_para_t, name)}

typedef enum {
	PM_CPUX_EVENT_TRIGGER_OPEN = 0,
	PM_CPUX_EVENT_OPEN_FINISH,
	PM_CPUX_EVENT_TRIGGER_CLOSE,
	PM_CPUX_EVENT_CLOSE_FINISH,
	PM_CPUX_EVENT_MAX,
} pm_cpux_event_t;

struct sunxi_pm {
	struct msg_endpoint ept;
	struct msg_endpoint remote_notify_ept;
};

typedef struct {
	char *string;
	uint8_t offset;
} dram_param_t;

typedef struct {
	uint32_t reg_addr;   //register address
	uint32_t reg_def;    //register default value
	uint32_t reg_mask;   //cpus used register mask
} ccu_spc_reg_t;

extern uint32_t __StackLimit;
extern uint32_t __StackTop;
extern uint32_t __data_start__;
extern uint32_t __data_end__;
extern uint32_t __bss_start__;
extern uint32_t __bss_end__;
extern uint32_t __heap_start__;
extern uint32_t __heap_end__;
extern uint32_t __stby_unsaved_bss_start__;
extern uint32_t __stby_unsaved_bss_end__;
extern uint32_t __stby_unsaved_data_start__;
extern uint32_t __stby_unsaved_data_end__;
extern uint32_t __stby_saved_data_start__;
extern uint32_t __stby_saved_data_end__;
extern uint32_t __stby_saved_bss_start__;
extern uint32_t __stby_saved_bss_end__;
extern unsigned char _standby_bin_start[];
extern uint32_t __flash_driver_start__;
extern uint32_t __flash_driver_end__;

static int opensbi_chan_ack(uint32_t head, uint32_t *param, uint16_t len);
static int kernel_chan_ack(uint32_t head);
static int cpux_crtl_init(void);
static int cpux_crtl_deinit(void);
static int pm_cpus_enter(suspend_mode_t mode);
#ifndef CONFIG_COMPONENTS_PM_CORE_DSP
extern void arch_disable_all_irq(void);
extern void arch_enable_all_irq(void);
#endif
#ifdef CONFIG_COMPONENTS_OPENAMP
extern int deinit_openamp_sync(void);
#endif
#ifdef CONFIG_MULTI_CONSOLE
extern void multiple_console_early_deinit(void);
#endif
#ifdef CONFIG_MULTI_CONSOLE
extern int multiple_console_early_init(void);
#endif
#ifdef CONFIG_COMPONENTS_OPENAMP
extern int init_openamp(void);
#endif
#if defined(CONFIG_PRELOAD_RAMDISK) || defined(CONFIG_PRELOAD_ROOTFS)
extern int rpmsg_notify(char *name, void *data, int len);
extern void rpmsg_notify_init();
#endif
#ifdef CONFIG_DRIVERS_BLUETOOTH_XRADIO
extern void bt_xradio_link_deinit(int is_ultra_standby);
#endif
#ifdef CONFIG_DRIVERS_V821_USE_SIP_WIFI
extern void wlan_smac_rpmsg_deinit(int is_ultra_standby);
#endif
#ifdef CONFIG_INIT_NET_STACK
extern int wlan_fmac_xrlink_deinit(int is_ultra_standby);
#endif
#ifdef CONFIG_VIN_USE_PM
extern int csi_rpmsg_link_deinit(void);
extern int csi_rpmsg_link_init(void);
extern int load_isp_param_from_flash(void);
#endif
__attribute__((weak)) void platform_fastboot_init_early(void) { }

static standby_head_t *dram_standby_head = (standby_head_t *)_standby_bin_start;
static bin_info pmboot_info = {0};
static rproc_info rtos_rproc_info = {0};
static uint32_t dram_size = 0;
static uint32_t standby_param_shmem_base;
static uint32_t standby_param_shmem_size;
static uint32_t boot0_dram_cache[STANDBY_DRAM_PARA_MAPPED];
static int boot0_params_valid;
static struct sunxi_pm *pm_inst;
static uint32_t cpux_start_address = 0;
static uint32_t sp_reg_backup = 0;
static uint32_t cpux_clk_reg_backup = 0;
static uint32_t cpux_mt_clk_reg_backup = 0;
static uint32_t ccu_app_clk_reg_backup = 0;
static uint32_t rtc_ctrl_backup = 0;
static uint32_t *ccu_app_reg = NULL;
pm_client_handle_t *opensbi_chan_handle = NULL;
pm_client_handle_t *kernel_chan_handle = NULL;
pm_core_status_t pm_cpux_status = PM_CORE_STATUS_STARTUP;
static hal_thread_t cpux_ctrl_thread;
static hal_queue_t cpux_ctrl_queue;

const uint32_t ccu_app_invalid_regaddr[] = {
	CCU_APP + 0x0000,
	CCU_APP + 0x0008,
	CCU_APP + 0x0078,
	CCU_APP + 0x008c,
};
#define CCU_APP_REG_LAST_OFFSET_FOR_V821       (0x009C)
#define CCU_APP_REG_LAST_OFFSET_FOR_V821B      (0x00A4)
#define CCU_APP_REG_NUM_FOR_V821               (((CCU_APP_REG_LAST_OFFSET_FOR_V821 + 4) >> 2) - (ARRAY_SIZE(ccu_app_invalid_regaddr)))
#define CCU_APP_REG_NUM_FOR_V821B              (((CCU_APP_REG_LAST_OFFSET_FOR_V821B + 4) >> 2) - (ARRAY_SIZE(ccu_app_invalid_regaddr)))

const ccu_spc_reg_t ccu_spc_reg[] = {
	{0x4200107c, 0x00000118, 0x00000100},   //reg 0x4200107c
	{0x42001080, 0x5f080088, 0x40000089},   //reg 0x42001080
	{0x42001084, 0x4003e00c, 0x00000000},   //reg 0x42001084
	{0x42001088, 0x00000412, 0x00000400},   //reg 0x42001088
	{0x42001090, 0x08080080, 0x0000008b},   //reg 0x42001090
	{0x42001094, 0x00001008, 0x00001000},   //reg 0x42001094
	{0x42001098, 0x00000001, 0x00000000},   //reg 0x42001098
};

const dram_param_t dram_param[] = {
	DRAM_PARAM_ENTRY(dram_clk),
	DRAM_PARAM_ENTRY(dram_type),
	DRAM_PARAM_ENTRY(dram_zq),
	DRAM_PARAM_ENTRY(dram_odt_en),
	DRAM_PARAM_ENTRY(dram_para1),
	DRAM_PARAM_ENTRY(dram_para2),
	DRAM_PARAM_ENTRY(dram_mr0),
	DRAM_PARAM_ENTRY(dram_mr1),
	DRAM_PARAM_ENTRY(dram_mr2),
	DRAM_PARAM_ENTRY(dram_mr3),
	DRAM_PARAM_ENTRY(dram_tpr0),
	DRAM_PARAM_ENTRY(dram_tpr1),
	DRAM_PARAM_ENTRY(dram_tpr2),
	DRAM_PARAM_ENTRY(dram_tpr3),
	DRAM_PARAM_ENTRY(dram_tpr4),
	DRAM_PARAM_ENTRY(dram_tpr5),
	DRAM_PARAM_ENTRY(dram_tpr6),
	DRAM_PARAM_ENTRY(dram_tpr7),
	DRAM_PARAM_ENTRY(dram_tpr8),
	DRAM_PARAM_ENTRY(dram_tpr9),
	DRAM_PARAM_ENTRY(dram_tpr10),
	DRAM_PARAM_ENTRY(dram_tpr11),
	DRAM_PARAM_ENTRY(dram_tpr12),
	DRAM_PARAM_ENTRY(dram_tpr13),
};

static int cpux_ctrl_post_sync(pm_cpux_event_t event)
{
	if (cpux_ctrl_queue == NULL ){
		plat_err("cpux_ctrl_queue post fail\n");
		return -1;
	}
	hal_queue_send(cpux_ctrl_queue, &event);
	return 0;
}

static int opensbi_chan_shutdown_handle(uint32_t head, uint32_t *param, uint16_t len)
{
	plat_log("client_shutdown_handle\n");
	opensbi_chan_ack(head, param, len);
	cpux_ctrl_post_sync(PM_CPUX_EVENT_CLOSE_FINISH);
	return 0;
}

const pm_client_recv_t opensbi_cmd_table[] = {
	{ARISC_SYS_OP_REQ,            opensbi_chan_shutdown_handle},
};


static int kernel_chan_flash_info_msg(uint32_t head, uint32_t *param, uint16_t len)
{
	kernel_chan_ack(head);
	bootpkg_set_start_sector(param[0]);
	gpt_set_start_sector(param[1]);
	dram_standby_head->efuse_start = (void *)param[2];
	dram_standby_head->efuse_size = param[3];
	return 0;
}

static int kernel_chan_cpux_open_finish(uint32_t head, uint32_t *param, uint16_t len)
{
	plat_log("kernel_chan_cpux_open_finish\n");
	kernel_chan_ack(head);
	cpux_ctrl_post_sync(PM_CPUX_EVENT_OPEN_FINISH);
	return 0;
}

static int kernel_chan_standby_param_msg(uint32_t head, uint32_t *param, uint16_t len)
{
	if (len >= 2) {
		standby_param_shmem_base = param[0];
		standby_param_shmem_size = param[1];
		plat_log("kernel_chan_standby_param_msg: shmem base=0x%08x size=0x%x\n",
			 standby_param_shmem_base, standby_param_shmem_size);

		/*
		 * Parse Boot0 params into local cache at boot time (one-time).
		 * Cache invalidate ensures coherency with Linux (which uses MEMREMAP_WC).
		 * Subsequent suspends use the cached values without re-reading shmem.
		 */
		if (standby_param_shmem_base) {
			struct standby_param_info *info;
			uint32_t calc_sum = 0;
			int i;

			info = (struct standby_param_info *)standby_param_shmem_base;
			HAL_CACHE_InvalidDcache(standby_param_shmem_base,
						sizeof(struct standby_param_info));

			if (info->magic != STANDBY_PARAM_MAGIC) {
				plat_log("boot0 param no magic (0x%08x)\n",
					 info->magic);
				boot0_params_valid = 0;
			} else {
				for (i = 0; i < STANDBY_DRAM_PARA_MAPPED; i++)
					calc_sum ^= info->dram_param[i];
				if (calc_sum != info->checksum) {
					plat_log("boot0 param checksum mismatch\n");
					boot0_params_valid = 0;
				} else {
					for (i = 0; i < STANDBY_DRAM_PARA_MAPPED; i++)
						boot0_dram_cache[i] = info->dram_param[i];
					boot0_params_valid = 1;

					/* Print parsed DRAM params */
					plat_log("Boot0 DRAM params cached from shmem at 0x%08x:\n",
						 standby_param_shmem_base);
					for (i = 0; i < STANDBY_DRAM_PARA_MAPPED; i++) {
						if (i < 4)
							plat_log("  [%2d] %s = %u\n",
								 i, dram_param[i].string,
								 boot0_dram_cache[i]);
						else
							plat_log("  [%2d] %s = 0x%08x\n",
								 i, dram_param[i].string,
								 boot0_dram_cache[i]);
					}
				}
			}
		}
	} else {
		plat_err("kernel_chan_standby_param_msg: too short (len=%u)\n", len);
	}
	kernel_chan_ack(head);
	return 0;
}

const pm_client_recv_t kernel_cmd_table[] = {
	{KERNEL_FLASH_INFO_MSG,       kernel_chan_flash_info_msg},
	{KERNEL_CPUX_OPEN_FINISH,     kernel_chan_cpux_open_finish},
	{KERNEL_STANDBY_PARAM_MSG,    kernel_chan_standby_param_msg},
};

static int opensbi_chan_ack(uint32_t head, uint32_t *param, uint16_t len)
{
	return pm_client_ack(opensbi_chan_handle, head, param, len);
}

static int opensbi_msgbox_send(uint8_t *data, uint32_t len)
{
	hal_msgbox_channel_send(&pm_inst->ept, (uint8_t *)data, len);
	return 0;
}

static void opensbi_msgbox_recv_callback(uint32_t data, void *priv)
{
	pm_client_recv(opensbi_chan_handle, data);
}

static int opensbi_client_create(void)
{
	opensbi_chan_handle = pm_client_create(opensbi_msgbox_send, opensbi_cmd_table, ARRAY_SIZE(opensbi_cmd_table));
	if (opensbi_chan_handle == NULL) {
		return -1;
	}
	return 0;
}

static int opensbi_client_delete(void)
{
	pm_client_delete(opensbi_chan_handle);
	opensbi_chan_handle = NULL;
	return 0;
}

static int kernel_chan_ack(uint32_t head)
{
	return pm_client_ack(kernel_chan_handle, head, NULL, 0);
}

static int kernel_msgbox_send(uint8_t *data, uint32_t len)
{
	hal_msgbox_channel_send(&pm_inst->remote_notify_ept, (uint8_t *)data, len);
	return 0;
}

static void kernel_msgbox_recv_callback(uint32_t data, void *priv)
{
	pm_client_recv(kernel_chan_handle, data);
}

static int kernel_client_create(void)
{
	kernel_chan_handle = pm_client_create(kernel_msgbox_send, kernel_cmd_table, ARRAY_SIZE(kernel_cmd_table));
	if (kernel_chan_handle == NULL) {
		return -1;
	}
	return 0;
}

static int kernel_client_delete(void)
{
	pm_client_delete(kernel_chan_handle);
	kernel_chan_handle = NULL;
	return 0;
}

int cpus_client_init(void)
{
	int ret;

	pm_inst = hal_malloc(sizeof(*pm_inst));
	if (!pm_inst) {
		plat_err("pm_inst alloc failed\r\n");
		ret = -ENOMEM;
		goto exit;
	}
	pm_inst->ept.rec = opensbi_msgbox_recv_callback;
	pm_inst->ept.private = NULL;
	 /* used msgbox channel p=3 */
	ret = hal_msgbox_alloc_channel(&pm_inst->ept, MSGBOX_PM_REMOTE, MSGBOX_PM_RECV_CHANNEL, MSGBOX_PM_SEND_CHANNEL);
	if (ret) {
		plat_err("channel alloc failed(remote:%d rx:%d tx:%d)\n",
					MSGBOX_PM_REMOTE, MSGBOX_PM_RECV_CHANNEL, MSGBOX_PM_SEND_CHANNEL);
		ret = -EINVAL;
		goto channel_err;
	}

	pm_inst->remote_notify_ept.rec = kernel_msgbox_recv_callback;
	pm_inst->remote_notify_ept.private = NULL;
	ret = hal_msgbox_alloc_channel(&pm_inst->remote_notify_ept, MSGBOX_PM_REMOTE, MSGBOX_PM_NOTIFY_RECV_CHANNEL, MSGBOX_PM_NOTIFY_SEND_CHANNEL);
	if (ret) {
		plat_err("channel alloc failed(remote:%d rx:%d tx:%d)\n",
					MSGBOX_PM_REMOTE, MSGBOX_PM_NOTIFY_RECV_CHANNEL, MSGBOX_PM_NOTIFY_SEND_CHANNEL);
		ret = -EINVAL;
		goto notify_channel_err;
	}

	ret = pm_client_init();
	if (ret) {
		goto client_err;
	}
	ret = opensbi_client_create();
	if (ret) {
		goto opensbi_create_err;
	}

	ret = kernel_client_create();
	if (ret) {
		goto kernel_create_err;
	}
	goto exit;

kernel_create_err:
	opensbi_client_delete();
opensbi_create_err:
	pm_client_deinit();
client_err:
	hal_msgbox_free_channel(&pm_inst->remote_notify_ept);
notify_channel_err:
	hal_msgbox_free_channel(&pm_inst->ept);
channel_err:
	hal_free(pm_inst);
	pm_inst = NULL;
exit:
	return ret;
}

int cpus_client_deinit(void)
{
	kernel_client_delete();
	opensbi_client_delete();
	pm_client_deinit();

	if (pm_inst == NULL) {
		return -ENOMEM;
	}
	hal_msgbox_free_channel(&pm_inst->remote_notify_ept);
	hal_msgbox_free_channel(&pm_inst->ept);

	hal_free(pm_inst);
	pm_inst = NULL;
	return 0;
}

int adjust_rtos_info(elf_info *info)
{
	uint32_t i;
	uint32_t offset;

	/*
	 * flash driver must at the first of rtos image,
	 * because rtos and standby firmware will share flash driver,
	 * standby firmware should load rtos without flash driver,
	 * so we should check whether flash driver info is right,
	 * and adjust the rtos info.
	 */
	if (info->section_num == 0) {
		return -1;
	}
	for (i = 0; i < info->section_num; i++) {
		if ((info->section[i].dst_addr == (uint32_t)&__flash_driver_start__) &&
			(info->section[i].file_size >= ((uint32_t)&__flash_driver_end__ - (uint32_t)&__flash_driver_start__))) {
			offset = (uint32_t)&__flash_driver_end__ - (uint32_t)&__flash_driver_start__;
			info->section[i].src_addr += offset;
			info->section[i].dst_addr += offset;
			info->section[i].file_size -= offset;
			info->section[i].mem_size -= offset;
			return 0;
		}
	}
	return -1;
}

char* get_rtos_partition_name(void)
{
	if (HAL_GET_BIT_VAL(HAL_REG_32BIT(PRCM + PRCM_SYS_PRIV0),
		PRCM_RTOS_PARTITION_SHIFT, PRCM_RTOS_PARTITION_VMASK) == 1) {
		return "riscv0-r";
	}
	return "riscv0";
}

int get_rtos_info(elf_info *rtos, rproc_info *rproc)
{
	int ret = 0;
	uint32_t sector, sector_num;
	char* name;

	name = get_rtos_partition_name();
	gpt_init();
	ret = get_partition_by_name(name, &sector, &sector_num);
	if (ret) {
		plat_err("get rtos partition fail\n");
		goto exit;
	}
	ret = parse_rtos_fw(sector, sector_num, rtos, rproc);
	if (ret) {
		plat_err("parse rtos elf fail\n");
		goto exit;
	}
	ret = adjust_rtos_info(rtos);
	if (ret) {
		plat_err("adjust rtos info fail\n");
	}

exit:
	gpt_deinit();
	return ret;
}

int get_standby_pmboot_info(bin_info *info)
{
	int ret = 0;
	uint32_t pmboot_addr, pmboot_size;

	bootpkg_init();
	ret = get_bootpkg_by_name(PMBOOT_ITEM_NAME, &pmboot_addr, &pmboot_size);
	bootpkg_deinit();
	if (ret) {
		plat_err("get pmboot fail\n");
		goto exit;
	}

	ret = parse_standby_pmboot_info(pmboot_addr, pmboot_size, info);
	if (ret) {
		plat_err("parse pmboot fail\n");
		goto exit;
	}
exit:
	return ret;
}

static int pll_restore_late(void)
{
	pll_param_t pll_param;

	/* open csi pll */
	HAL_CCU_ClosePll(PLL_IDX_CSI);
	if (HAL_CCU_GetHoscFreq() == HOSC_CLOCK_40M) {
		HAL_CCU_ConfigPll(&pll_param, PLL_N_67, PLL_CSI_D_4);
		HAL_CLR_SET_BITS(CCU_AON + PLL_CSI_PAT0_REG, SPR_FREQ_MODE_MASK, 0x3 << SPR_FREQ_MODE_SHIFT);
		HAL_CLR_SET_BITS(CCU_AON + PLL_CSI_PAT0_REG, WAVE_BOT_MASK, 0x10000 << WAVE_BOT_SHIFT);
	} else {
		HAL_CCU_ConfigPll(&pll_param, PLL_N_56, PLL_D_2);
		HAL_CLR_SET_BITS(CCU_AON + PLL_CSI_PAT0_REG, SPR_FREQ_MODE_MASK, 0x3 << SPR_FREQ_MODE_SHIFT);
		HAL_CLR_SET_BITS(CCU_AON + PLL_CSI_PAT0_REG, WAVE_BOT_MASK, 0x8000 << WAVE_BOT_SHIFT);
	}
	HAL_CLR_SET_BITS(CCU_AON + PLL_CSI_PAT1_REG, SIG_DELT_PAT_EN_MASK, 1 << SIG_DELT_PAT_EN_SHIFT);
	HAL_CCU_OpenPll(PLL_IDX_CSI, &pll_param);
	/* open video pll */
	HAL_CCU_ClosePll(PLL_IDX_VIDEO);
	if (HAL_CCU_GetHoscFreq() == HOSC_CLOCK_40M) {
		HAL_CCU_ConfigPll(&pll_param, PLL_N_30, PLL_D_1);
	} else {
		HAL_CCU_ConfigPll(&pll_param, PLL_N_50, PLL_D_1);
	}
	HAL_CCU_OpenPll(PLL_IDX_VIDEO, &pll_param);
	return 0;
}

static int32_t ccu_is_invalid_app_registers(uint32_t addr)
{
	uint32_t i;

	for (i = 0; i < ARRAY_SIZE(ccu_app_invalid_regaddr); i++) {
		if (ccu_app_invalid_regaddr[i] == addr) {
			return 1;
		}
	}
	return 0;
}

static int ccu_backup_app_registers(void)
{
	uint32_t offset;
	uint32_t cnt;
	uint32_t reg_addr;
	uint32_t reg_last_offset;
	uint32_t reg_num;

	if (sunxi_chip_alter_version() == SUNXI_CHIP_ALTER_VERSION_V821B) {
		reg_last_offset = CCU_APP_REG_LAST_OFFSET_FOR_V821B;
		reg_num = CCU_APP_REG_NUM_FOR_V821B;
	} else {
		reg_last_offset = CCU_APP_REG_LAST_OFFSET_FOR_V821;
		reg_num = CCU_APP_REG_NUM_FOR_V821;
	}

	ccu_app_reg = hal_malloc(sizeof(uint32_t) * reg_num);
	if (ccu_app_reg == NULL) {
		return -1;
	}
	cnt = 0;
	for (offset = 0; offset <= reg_last_offset; offset += 4) {
		reg_addr = CCU_APP + offset;
		if (ccu_is_invalid_app_registers(reg_addr)) {
			continue;
		}
		ccu_app_reg[cnt++] = HAL_REG_32BIT(reg_addr);
	}
	return 0;
}

static int ccu_restore_app_registers(void)
{
	uint32_t offset;
	uint32_t cnt;
	uint32_t reg_addr;
	uint32_t i;
	uint32_t reg_last_offset;

	if (sunxi_chip_alter_version() == SUNXI_CHIP_ALTER_VERSION_V821B) {
		reg_last_offset = CCU_APP_REG_LAST_OFFSET_FOR_V821B;
	} else {
		reg_last_offset = CCU_APP_REG_LAST_OFFSET_FOR_V821;
	}

	cnt = 0;
	for (offset = 0; offset <= reg_last_offset; offset += 4) {
		reg_addr = CCU_APP + offset;
		if (ccu_is_invalid_app_registers(reg_addr)) {
			continue;
		}
		for (i = 0; i < ARRAY_SIZE(ccu_spc_reg); i++) {
			if (ccu_spc_reg[i].reg_addr == reg_addr) {
				break;
			}
		}
		if (i == ARRAY_SIZE(ccu_spc_reg)) {
			HAL_REG_32BIT(reg_addr) = ccu_app_reg[cnt++];
		} else {
			HAL_REG_32BIT(ccu_spc_reg[i].reg_addr) = ccu_app_reg[cnt++] & ccu_spc_reg[i].reg_mask;
		}
	}
	if (ccu_app_reg) {
		hal_free(ccu_app_reg);
		ccu_app_reg = NULL;
	}
	return 0;
}

static int ccu_restore_app_registers_late(void)
{
	uint32_t i;

	/* restore ccu registers to default value */
	for (i = 0; i < ARRAY_SIZE(ccu_spc_reg); i++) {
		HAL_REG_32BIT(ccu_spc_reg[i].reg_addr) = ((ccu_spc_reg[i].reg_def | HAL_REG_32BIT(ccu_spc_reg[i].reg_addr)) & ~ccu_spc_reg[i].reg_mask) |
			                                     (HAL_REG_32BIT(ccu_spc_reg[i].reg_addr) & ccu_spc_reg[i].reg_mask);
	}
	return 0;
}

static void rtc_rcsrc_cal_set(uint32_t bak)
{
	uint32_t val;

	val = HAL_REG_32BIT(SYSRTC_CTRL_REG);

	if (bak) {
		/* close rtc rcosc cal because of DCXO off when rtc clk from rcosc */
		if ((val & (SYSRTC_CLK_SRC_MASK << SYSRTC_LFCLK_SRC_SEL_SHIFT)) == 0x0) {
			rtc_ctrl_backup = val;
			HAL_REG_32BIT(SYSRTC_CTRL_REG) = rtc_ctrl_backup & ~(SYSRTC_RCOSC_CAL_MASK << SYSRTC_RCOSC_CAL_SHIFT);
		}
	} else {
		if ((val & (SYSRTC_CLK_SRC_MASK << SYSRTC_LFCLK_SRC_SEL_SHIFT)) == 0x0)
			HAL_REG_32BIT(SYSRTC_CTRL_REG) = val | (rtc_ctrl_backup & (SYSRTC_RCOSC_CAL_MASK << SYSRTC_RCOSC_CAL_SHIFT));
	}
}

static void debug_image_info(void)
{
	uint32_t i;

	plat_inf("##image pmboot info##\n");
	plat_inf("dst_addr: 0x%08x\n", pmboot_info.dst_addr);
	plat_inf("src_addr: 0x%08x\n", pmboot_info.src_addr);
	plat_inf("size: 0x%08x\n", pmboot_info.size);

	plat_inf("##image rtos fw info##\n");
	plat_inf("flash_rtos_addr: 0x%08x\n", rtos_rproc_info.flash_rtos_addr);
	plat_inf("rsvmem_rtos_addr: 0x%08x\n", rtos_rproc_info.rsvmem_rtos_addr);
	plat_inf("runmem_rtos_addr: 0x%08x\n", rtos_rproc_info.runmem_rtos_addr);
	plat_inf("header_size: 0x%08x\n", rtos_rproc_info.ehdr_size);
	plat_inf("header_size: 0x%08x\n", rtos_rproc_info.shdr_offset);
	plat_inf("header_size: 0x%08x\n", rtos_rproc_info.shdr_size);
	plat_inf("strtab_offset: 0x%08x\n", rtos_rproc_info.strtab_offset);
	plat_inf("strtab_size: 0x%08x\n", rtos_rproc_info.strtab_size);
	plat_inf("rsctab_offset: 0x%08x\n", rtos_rproc_info.rsctab_offset);
	plat_inf("rsctab_size: 0x%08x\n", rtos_rproc_info.rsctab_size);
	plat_inf("runmem_rsctab_offset: 0x%08x\n", rtos_rproc_info.runmem_rsctab_offset);

	plat_inf("##image rtos elf info##\n");
	plat_inf("section_num: 0x%08x\n", dram_standby_head->rtos_info.section_num);
	for (i = 0; i < dram_standby_head->rtos_info.section_num; i++) {
		plat_inf("section[%u].dst_addr: 0x%08x\n", i, dram_standby_head->rtos_info.section[i].dst_addr);
		plat_inf("section[%u].src_addr: 0x%08x\n", i, dram_standby_head->rtos_info.section[i].src_addr);
		plat_inf("section[%u].file_size: 0x%08x\n", i, dram_standby_head->rtos_info.section[i].file_size);
		plat_inf("section[%u].mem_size: 0x%08x\n", i, dram_standby_head->rtos_info.section[i].mem_size);
	}
	plat_inf("dram_size: 0x%08x\n", dram_size);
}

static void debug_memory_backup_info(suspend_mode_t mode, struct heap_backup_info *info)
{
	if (mode == PM_MODE_STANDBY && pm_get_standby_mode() == PM_STANDBY_MODE_ULTRA) {
		plat_log("##memory backup info##\n");
		plat_inf("firmware_size: 0x%x\n", dram_standby_head->sram_stack_top - dram_standby_head->sram_head_start);
		plat_inf("flash_driver_size: 0x%x\n", dram_standby_head->flash_driver_end - dram_standby_head->flash_driver_start);
		plat_inf("efuse_memory_size: 0x%x\n", dram_standby_head->efuse_size);
		plat_log("data_size: 0x%x\n", (uint32_t)&__data_end__ - (uint32_t)&__data_start__);
		plat_log("bss_size: 0x%x\n", (uint32_t)&__bss_end__ - (uint32_t)&__bss_start__);
		plat_log("data_saved_size: 0x%x\n", (uint32_t)&__stby_saved_data_end__ - (uint32_t)&__stby_saved_data_start__);
		plat_log("bss_saved_size: 0x%x\n", (uint32_t)&__stby_saved_bss_end__ - (uint32_t)&__stby_saved_bss_start__);
		plat_log("heap_backup_size: 0x%x\n", info->backup_size);
		plat_inf("heap_header_num: %u\n", info->header_num);
		plat_inf("heap_payload_num: %u\n", info->payload_num);
#ifdef CONFIG_PM_STANDBY_COMPRESS
		plat_log("backup_uncompressed: 0x%x\n", dram_standby_head->backup_uncompressed_size);
		plat_log("backup_compressed: 0x%x\n", dram_standby_head->backup_compressed_size);
		plat_log("compress_time: %u us\n", dram_standby_head->compress_us);
		plat_log("decompress_time: %u us\n", dram_standby_head->decompress_us);
		plat_log("sram_backup_size: 0x%x\n", (dram_standby_head->sram_stack_top - dram_standby_head->sram_head_start) + \
			                                 dram_standby_head->backup_compressed_size);
#else
		plat_log("sram_backup_size: 0x%x\n", (dram_standby_head->sram_stack_top - dram_standby_head->sram_head_start) + \
			                                 (dram_standby_head->flash_driver_end - dram_standby_head->flash_driver_start) + \
			                                 (dram_standby_head->efuse_size) +\
			                                 ((uint32_t)&__data_end__ - (uint32_t)&__data_start__) + \
			                                 ((uint32_t)&__bss_end__ - (uint32_t)&__bss_start__) + \
			                                 ((uint32_t)&__stby_saved_data_end__ - (uint32_t)&__stby_saved_data_start__) + \
			                                 ((uint32_t)&__stby_saved_bss_end__ - (uint32_t)&__stby_saved_bss_start__) + \
			                                 (info->backup_size));
#endif

		plat_inf("data_unsaved_size: 0x%x\n", (uint32_t)&__stby_unsaved_data_end__ - (uint32_t)&__stby_unsaved_data_start__);
		plat_inf("bss_unsaved_size: 0x%x\n", (uint32_t)&__stby_unsaved_bss_end__ - (uint32_t)&__stby_unsaved_bss_start__);
	}
}

static int debug_standby_main_check(uint32_t err)
{
	if (err == STANDBY_ENTER_ERR_NONE) {
		return 0;
	}
	if (err == STANDBY_ENTER_ERR_SRAM_OVERFLOW) {
		plat_err("##sram overflow##\n");
#ifdef CONFIG_PM_HEAP_LEAK
		heap_leak_stop();
		heap_leak_show();
		heap_leak_deinit();
#endif
	}
	if (err == STANDBY_ENTER_ERR_DECOMPRESS) {
		plat_err("##decompress failed##, reboot now!\n");
		HAL_RTCWDG_Reboot();
		while (1)
			;
	}
	return -1;
}

static int pm_cpus_prepare_notify(suspend_mode_t mode)
{
#ifdef CONFIG_PM_HEAP_RETAIN
	heap_retain_inc(HEAP_RETAIN_INDEX_EXT, 1);
#endif

	cpux_crtl_deinit();

#ifdef CONFIG_PM_DEBUG_WATCHDOG_RESET
	pm_dbg_start_watchdog();
#endif
#ifdef CONFIG_MULTI_CONSOLE
	multiple_console_early_deinit();
#endif

	return 0;
}

static int pm_cpus_finish_notify(suspend_mode_t mode)
{
#ifdef CONFIG_MULTI_CONSOLE
	multiple_console_early_init();
#endif
#ifdef CONFIG_PM_DEBUG_WATCHDOG_RESET
	pm_dbg_stop_watchdog();
#endif

	cpux_crtl_init();

	return 0;
}

static int pm_enter_standby_main(suspend_mode_t mode)
{
	int ret = 0;

#ifdef CONFIG_PM_HEAP_RETAIN
	if (heap_retain_is_trigger()) {
		heap_retain_stop();
		return -1;
	}
#endif
#ifdef CONFIG_PM_DEBUG_POWERON_REGS_SHOW
	pm_pwron_regs_record(1);
	return -2;
#endif

	/* backup sp */
	__asm__ volatile("mv %0, sp\n" : "=r"(sp_reg_backup));
	/* switch sp */
	__asm__ volatile("mv sp, %0\n" ::"r"(dram_standby_head->sram_stack_top));
	/* sync instruction */
	__asm__ volatile("fence.i");

	ret = dram_standby_head->standby_main();

	/* sync instruction */
	__asm__ volatile("fence.i");
	/* restore sp */
	__asm__ volatile("mv sp, %0\n" ::"r"(sp_reg_backup));

	return ret;
}

static int pm_cpus_enter(suspend_mode_t mode)
{
	int ret = 0;
	uint32_t i;
	uint32_t suspend_record = 0;
	uint32_t resume_record = 0;

	/* time record */
	suspend_record = HAL_TS_GetUs();

#if defined(CONFIG_COMPONENTS_VIRT_LOG) && defined(CONFIG_PM_STANDBY_MEMORY) && !defined(CONFIG_ULTRA_STANDBY_VIRT_LOG)
	if (mode == PM_MODE_STANDBY && pm_get_standby_mode() == PM_STANDBY_MODE_ULTRA) {
		/* drop virtlog data */
		virt_log_deinit();
	}
#endif
	rtc_rcsrc_cal_set(1);

	switch (mode) {
	case PM_MODE_SLEEP:
	case PM_MODE_STANDBY:
	case PM_MODE_HIBERNATION:
		/* reset err info */
		dram_standby_head->err = STANDBY_ENTER_ERR_NONE;
		memset(&dram_standby_head->heap_info, 0, sizeof(dram_standby_head->heap_info));

		/* mark sram enter boot mode */
		HAL_REG_32BIT(PRCM_SYS_PRIV0) &= ~(1 << 0);
		HAL_SRAM_Init();

		/* load standby bin to sram */
		memcpy((uint8_t*)dram_standby_head->sram_code_start,
			(uint8_t*)dram_standby_head + (dram_standby_head->sram_code_start - dram_standby_head->sram_head_start),
			dram_standby_head->sram_code_end - dram_standby_head->sram_code_start);

		/* clear bss section */
		memset((uint8_t*)dram_standby_head->sram_bss_start, 0, dram_standby_head->sram_bss_end - dram_standby_head->sram_bss_start);

		/* set rtos data section */
		dram_standby_head->rtos_data_start = &__data_start__;
		dram_standby_head->rtos_data_end = &__data_end__;
		/* set rtos bss section */
		dram_standby_head->rtos_bss_start = &__bss_start__;
		dram_standby_head->rtos_bss_end = &__bss_end__;
		/* set rtos saved data section */
		dram_standby_head->rtos_data_saved_start = &__stby_saved_data_start__;
		dram_standby_head->rtos_data_saved_end = &__stby_saved_data_end__;
		/* set rtos saved bss section */
		dram_standby_head->rtos_bss_saved_start = &__stby_saved_bss_start__;
		dram_standby_head->rtos_bss_saved_end = &__stby_saved_bss_end__;
		/* set rtos heap section */
		dram_standby_head->rtos_heap_start = heap_get_start();
		dram_standby_head->rtos_heap_end = heap_get_end();
#ifdef CONFIG_PM_STANDBY_COMPRESS
		/* compress buffer at a fixed DDR address just past the RTOS region, so
		 * it is outside the RTOS image and load_rtos() cannot clobber it. The
		 * LZ4 scratch workspace is carved after the uncompressed-data area. */
		dram_standby_head->compress_buf = (void *)PM_STANDBY_COMPRESS_BUF_ADDR;
		dram_standby_head->compress_wrkmem = (void *)(PM_STANDBY_COMPRESS_BUF_ADDR + PM_STANDBY_COMPRESS_WORKMEM_OFFSET);
#endif
		/* set standby mode */
		dram_standby_head->pm_mode = mode;
		dram_standby_head->standby_mode = pm_get_standby_mode();
		/* set flash driver info */
		dram_standby_head->flash_driver_start = &__flash_driver_start__;
		dram_standby_head->flash_driver_end = &__flash_driver_end__;
		/* set boot param start sector for flash */
		dram_standby_head->boot_param_sector_start = bootpkg_get_start_sector();
		/* set wlan keep alive time */
#ifdef CONFIG_DRIVERS_XRADIO
		dram_standby_head->wlan_keepalive_time = xradio_get_keepalive_wakeup_time();
#else
		dram_standby_head->wlan_keepalive_time = 0;
#endif

		/* parse dram param from sysconfig */
		for (i = 0; i < ARRAY_SIZE(dram_param); i++) {
			hal_cfg_get_keyvalue("dram_para" , dram_param[i].string, (int32_t *)(((uint8_t *)&dram_standby_head->dram_param) + dram_param[i].offset), 1);
		}

		/* set chip type */
		if (sunxi_chip_alter_version() == SUNXI_CHIP_ALTER_VERSION_V821B) {
			dram_standby_head->chip_is_v821b = 1;
		} else {
			dram_standby_head->chip_is_v821b = 0;
		}

		/* override dram_param with cached Boot0 trained values */
		if (boot0_params_valid) {
			dram_param_from_array(&dram_standby_head->dram_param,
					      boot0_dram_cache,
					      STANDBY_DRAM_PARA_MAPPED);
		}

		/* load head to sram */
		memcpy((uint8_t *)dram_standby_head->sram_head_start, (uint8_t *)dram_standby_head, sizeof(*dram_standby_head));

		if (mode == PM_MODE_STANDBY) {
			if (pm_get_standby_mode() == PM_STANDBY_MODE_ULTRA) {
				/* break link all wakelocks */
				pm_wakelock_break_link();
#ifdef CONFIG_EXPORT_FREERTOS_TASK_WAIT_TERM_FUNC
				/* handle task waiting terminate */
				freertos_handle_task_waiting_terminate();
#endif
			}
			hal_clock_deinit();
			/* back ccu app registers */
			ccu_backup_app_registers();
		}

		/* time record */
#if defined(CONFIG_PM_TIME_RECORD_PLUS)
		suspend_record = 0;
#endif
		suspend_record = HAL_TS_GetUs() - suspend_record;
		pm_time_record_set(PM_TIME_RECORD_PLATOPS_ENTER_SUSPEND, suspend_record, 0);

#ifdef CONFIG_PM_HEAP_RETAIN
	heap_retain_inc(HEAP_RETAIN_INDEX_INT, 1);
#endif

		/* enter standby main */
		ret = pm_enter_standby_main(mode);

		/* time record */
		resume_record = HAL_TS_GetUs();

		/* resume head from sram to dram */
		memcpy((uint8_t *)dram_standby_head, (uint8_t *)dram_standby_head->sram_head_start, sizeof(*dram_standby_head));

		/* time record */
		for (i = PM_TIME_RECORD_STANDBY_START; i <= PM_TIME_RECORD_STANDBY_END; i++) {
			pm_time_record_set(i, dram_standby_head->time_record[i - PM_TIME_RECORD_STANDBY_START], 0);
		}

		/* mark sram exit boot mode */
		HAL_REG_32BIT(PRCM_SYS_PRIV0) |= (1 << 0);
		/* clear csi init flag */
		HAL_REG_32BIT(PRCM_SYS_PRIV0) &= ~(1 << 1);

		if (mode == PM_MODE_STANDBY) {
			/* restore ccu app registers */
			ccu_restore_app_registers();
			/* ccu init */
			hal_clock_init();
		}

		break;
	default:
		break;
	}
	rtc_rcsrc_cal_set(0);
#if defined(CONFIG_COMPONENTS_VIRT_LOG) && defined(CONFIG_PM_STANDBY_MEMORY) && !defined(CONFIG_ULTRA_STANDBY_VIRT_LOG)
	if (mode == PM_MODE_STANDBY && pm_get_standby_mode() == PM_STANDBY_MODE_ULTRA)
		virt_log_init();
#endif

#if defined(CONFIG_PM_TIME_RECORD_PLUS)
	resume_record = 0;
#endif
	resume_record = HAL_TS_GetUs() - resume_record;
	pm_time_record_set(PM_TIME_RECORD_PLATOPS_ENTER_RESUME, resume_record, 0);

	return ret;
}

static int pm_cpus_prepare_late(suspend_mode_t mode)
{
	return pm_common_syscore_suspend(mode);
}

static int pm_cpus_wake(suspend_mode_t mode)
{
	return pm_common_syscore_resume(mode);
}

static int pm_cpus_finish(suspend_mode_t mode)
{
#ifdef CONFIG_PM_HEAP_RETAIN
	if (heap_retain_is_trigger()) {
		heap_retain_show();
		heap_retain_deinit();
	}
#endif
#ifdef CONFIG_PM_DEBUG_POWERON_REGS_SHOW
	pm_pwron_regs_record(0);
#endif
	debug_standby_main_check(dram_standby_head->err);
	debug_memory_backup_info(mode, &dram_standby_head->heap_info);
	if (mode == PM_MODE_STANDBY) {
		pll_restore_late();
		ccu_restore_app_registers_late();
	}
	return 0;
}

static int pm_cpus_again(suspend_mode_t mode)
{
	uint32_t t_cnt = 0, t_inpr = 0, t_inpr_intr = 0;

	while (1) {
		pm_wakesrc_get_inpr_cnt(&t_cnt, &t_inpr, &t_inpr_intr);
		if (pm_wakesrc_cnt_changed(t_cnt)) {
			break;
		}
		if (!t_inpr && !t_inpr_intr) {
			return 1;
		}
		hal_msleep(2);
	}
	return 0;
}

static uint32_t pm_cpus_get_timestamp(void)
{
	return HAL_TS_GetUs();
}

hardware_wakesrc_mask_t pm_cpus_get_hardware_wakesrc_mask(void)
{
	return HAL_GET_BITS(HARDWARE_WAKESRC_REGISTER, HARDWARE_WAKESRC_MASK_ALL);
}

static const suspend_ops_t pm_cpus_ops = {
	.name = "pm_cpus_ops",
	.prepare_notify = pm_cpus_prepare_notify,
	.pre_begin = NULL,
	.begin = NULL,
	.prepare = NULL,
	.prepare_late =pm_cpus_prepare_late,
	.enter = pm_cpus_enter,
	.wake = pm_cpus_wake,
	.finish = pm_cpus_finish,
	.end = NULL,
	.post_end = NULL,
	.recover = NULL,
	.again = pm_cpus_again,
	.again_late = NULL,
	.finish_notify = pm_cpus_finish_notify,
	.get_timestamp = pm_cpus_get_timestamp,
	.get_hardware_wakesrc_mask = pm_cpus_get_hardware_wakesrc_mask,
};

static void pm_cpux_start(void)
{
	flash_init();
	/* load part of rtos fw */
	load_rtos_fw(&rtos_rproc_info);
	/* reset openamp resource table */
	memcpy((void *)(rtos_rproc_info.runmem_rtos_addr + rtos_rproc_info.runmem_rsctab_offset),
	       (void *)(rtos_rproc_info.rsvmem_rtos_addr + rtos_rproc_info.rsctab_offset),
	       rtos_rproc_info.rsctab_size);
	HAL_CACHE_CleanDcache(rtos_rproc_info.runmem_rtos_addr + rtos_rproc_info.runmem_rsctab_offset,
	                      rtos_rproc_info.rsctab_size);

	/* load pmboot */
	load_bin(&pmboot_info);
	flash_deinit();

#ifdef CONFIG_VIN_USE_PM
	/* when standby is not apply, it should load isp_param from flash */
	load_isp_param_from_flash();
#endif

	/* standby_boot0 didnt init dram, so set the dram size to standby_boot0 head */
	reload_dram_size(pmboot_info.dst_addr, dram_size);
	HAL_CACHE_CleanDcache(pmboot_info.dst_addr, pmboot_info.size);

	/* set cpux start address */
	cpux_start_address = pmboot_info.dst_addr;

	cpus_client_init();

	HAL_PWRCTRL_EnableCPUXPowerDomain(1);
	HAL_CCU_EnableCPUXMsgboxClk(1);
	HAL_CCU_ResetCPUXMsgbox(1);
	/* restore cpux clk_src, clk_div, clk_en */
	HAL_REG_32BIT(CCU_AON + CPUX_CLK_REG) = CPUX_CLK_DIV_1;
	HAL_REG_32BIT(CCU_AON + CPUX_CLK_REG) |= CPUX_CLK_SRC_CPU_PLL;
	HAL_REG_32BIT(CCU_AON + CPUX_CLK_REG) |= CPUX_CLK_ON;
	/* resotre cpux mt_clk_sel, mt_clk_en */
	HAL_REG_32BIT(CCU_APP + CPUX_MT_CLK_REG) = cpux_mt_clk_reg_backup;
	/* restore cpux bus_clk_en, cfg_clk_en*/
	HAL_REG_32BIT(CCU_APP + CCU_APP_CLK_REG) = ccu_app_clk_reg_backup;

	HAL_CCU_ResetCPUXCfg(1);
	HAL_CPUX_CFG_EnableWfiMode(0);
	HAL_CPUX_CFG_SetStartAddr(cpux_start_address);
	HAL_CCU_ResetCPUX(1);
	plat_inf("power up and release cpux 0x%08x\n", cpux_start_address);

#ifdef CONFIG_WAIT_SPIF_CONTROLLER
#define RTC_DATA_REGS(n)			(0x4a000000 + 0x200 + (n) * 4)
#define FLASH_FLAGS_INDEX			(CONFIG_SPIF_WAIT_INDEX)
#define FLASH_FLAGS_BIT				(CONFIG_SPIF_WAIT_BIT)
	HAL_REG_32BIT(RTC_DATA_REGS(FLASH_FLAGS_INDEX)) &= ~(1 << FLASH_FLAGS_BIT);
	extern void load_ramdisk_sync(void);
	load_ramdisk_sync();
#endif

#ifdef CONFIG_COMPONENTS_OPENAMP
	pm_state_set(PM_STATUS_PRERUNNING);
	init_openamp();
#endif
#ifdef CONFIG_VIN_USE_PM
	csi_rpmsg_link_init();
#endif
#if defined(CONFIG_PRELOAD_RAMDISK) || defined(CONFIG_PRELOAD_ROOTFS)
	rpmsg_notify_init();
#ifdef CONFIG_PRELOAD_RAMDISK
	rpmsg_notify("ramdisk", NULL, 0);
#endif
	rpmsg_notify("spif", NULL, 0);
#endif
}

static void pm_cpux_early_stop(void)
{
	plat_inf("cpus pre begin\n");
#ifdef CONFIG_VIN_USE_PM
	csi_rpmsg_link_deinit();
#endif
	plat_inf("csi deinit finish\n");
#ifdef CONFIG_DRIVERS_BLUETOOTH_XRADIO
	bt_xradio_link_deinit(1);
#endif
	plat_inf("bt deinit finish\n");
#ifdef CONFIG_DRIVERS_V821_USE_SIP_WIFI
	wlan_smac_rpmsg_deinit(1);
#endif
	plat_inf("wlan smac deinit finish\n");
#ifdef CONFIG_INIT_NET_STACK
	wlan_fmac_xrlink_deinit(1);
#endif
	plat_inf("wlan fmac deinit finish\n");
#ifdef CONFIG_COMPONENTS_OPENAMP
	deinit_openamp_sync();
#endif
	plat_inf("openamp deinit finish\n");
}

static void pm_cpux_stop(void)
{
	int ret = 0;

	if (!rtos_rproc_info.ehdr_size || !dram_standby_head->rtos_info.section_num || !pmboot_info.size) {
		flash_init();
		/* parse rtos fw and rtos elf */
		ret = get_rtos_info(&dram_standby_head->rtos_info, &rtos_rproc_info);
		if (ret) {
			memset(&dram_standby_head->rtos_info, 0x00, sizeof(dram_standby_head->rtos_info));
			memset(&rtos_rproc_info, 0x00, sizeof(rtos_rproc_info));
		}
		/* parse  pmboot */
		ret = get_standby_pmboot_info(&pmboot_info);
		if (ret) {
			memset(&pmboot_info, 0x00, sizeof(pmboot_info));
		}
		flash_deinit();
	}
	/* set dram size */
	dram_size = 64;
	debug_image_info();

	while (!HAL_CPUX_CFG_IsEnterWfi()) {
		hal_msleep(2);
	}
	plat_inf("cpux enter wfi success\n");

	/* backup cpux clk_src, clk_div, clk_en */
	cpux_clk_reg_backup = HAL_REG_32BIT(CCU_AON + CPUX_CLK_REG);
	/* backup cpux mt_clk_sel, mt_clk_en */
	cpux_mt_clk_reg_backup = HAL_REG_32BIT(CCU_APP + CPUX_MT_CLK_REG);
	/* backup cpux bus_clk_en, cfg_clk_en*/
	ccu_app_clk_reg_backup = HAL_REG_32BIT(CCU_APP + CCU_APP_CLK_REG);

	HAL_CCU_ResetCPUX(0);
	HAL_CCU_EnableCPUXClk(0);
	HAL_CCU_EnableCPUXMtClk(0);
	HAL_CCU_ResetCPUXMsgbox(0);
	HAL_CCU_EnableCPUXMsgboxClk(0);
	HAL_PWRCTRL_EnableCPUXPowerDomain(0);

	cpus_client_deinit();
}

static int cpux_notify_suspend(void)
{
	uint32_t head;

	head = HEAD_SET(0x00, KERNEL_TRIGGER_CPUX_SUSPEND, ARISC_MESSAGE_ATTR_HARDSYN, ARISC_MESSAGE_INITIALIZED);
	pm_client_send(kernel_chan_handle, head, NULL, 0, NULL);
	return 0;
}

static void cpux_ctrl_task(void *p)
{
	pm_cpux_event_t event;

	while (1) {
		if (hal_queue_recv(cpux_ctrl_queue, &event, HAL_WAIT_FOREVER) != HAL_OK) {
			plat_err("cpux_ctrl_queue wait fail\n");
			continue;
		}
		switch ((uint32_t)event) {
		case PM_CPUX_EVENT_TRIGGER_OPEN:
			pm_cpux_start();
			break;
		case PM_CPUX_EVENT_OPEN_FINISH:
			if (pm_cpux_status == PM_CORE_STATUS_OPENING || pm_cpux_status == PM_CORE_STATUS_STARTUP) {
				pm_cpux_status = PM_CORE_STATUS_OPENED;
				pm_platops_core_status_callback(PM_CORE_INDEX_CPUX, PM_CORE_STATUS_OPENED);
			}
			break;
		case PM_CPUX_EVENT_TRIGGER_CLOSE:
			pm_cpux_early_stop();
			cpux_notify_suspend();
			break;
		case PM_CPUX_EVENT_CLOSE_FINISH:
			pm_cpux_stop();
			if (pm_cpux_status == PM_CORE_STATUS_CLOSING) {
				pm_cpux_status = PM_CORE_STATUS_CLOSED;
				pm_platops_core_status_callback(PM_CORE_INDEX_CPUX, PM_CORE_STATUS_CLOSED);
			}
			break;
		default:
			break;
		}
	}
}

int pm_cpux_ctrl_trigger_open(void)
{
	pm_cpux_event_t event;

	if (pm_cpux_status != PM_CORE_STATUS_CLOSED) {
		plat_log("cpux is not closed\n");
		return 0;
	}
	pm_cpux_status = PM_CORE_STATUS_OPENING;
	event = PM_CPUX_EVENT_TRIGGER_OPEN;
	hal_queue_send(cpux_ctrl_queue, &event);
	plat_log("cpux trigger open\n");
	return 0;
}

int pm_cpux_ctrl_trigger_close(void)
{
	pm_cpux_event_t event;

	if (pm_cpux_status != PM_CORE_STATUS_OPENED) {
		plat_log("cpux is not opened\n");
		return 0;
	}
	pm_cpux_status = PM_CORE_STATUS_CLOSING;
	event = PM_CPUX_EVENT_TRIGGER_CLOSE;
	hal_queue_send(cpux_ctrl_queue, &event);
	plat_log("cpux trigger close\n");
	return 0;
}

pm_core_status_t pm_cpux_ctrl_get_status(void)
{
	return pm_cpux_status;
}

pm_core_ctrl_t pm_cpux_ctrl = {
	.open_core = pm_cpux_ctrl_trigger_open,
	.close_core = pm_cpux_ctrl_trigger_close,
	.get_core_status = pm_cpux_ctrl_get_status,
};

static int cpux_crtl_init(void)
{
	if (cpux_ctrl_queue == NULL) {
		cpux_ctrl_queue = hal_queue_create("cpux_ctrl_queue", sizeof(pm_cpux_event_t), 3);
		if (cpux_ctrl_queue == NULL) {
			goto queue_err;
		}
	}
	if (cpux_ctrl_thread == NULL) {
		cpux_ctrl_thread = hal_thread_create(cpux_ctrl_task, NULL, "cpux_ctrl", 1024, PM_CPUX_CTRL_PRIORITY);
		if (cpux_ctrl_thread == NULL) {
			goto thread_err;
		}
	}
	pm_platops_register_core_ctrl(PM_CORE_INDEX_CPUX, &pm_cpux_ctrl);

	return 0;

thread_err:
	hal_queue_delete(cpux_ctrl_queue);
	cpux_ctrl_queue = NULL;

queue_err:
	return -1;
}

static int cpux_crtl_deinit(void)
{
	pm_platops_register_core_ctrl(PM_CORE_INDEX_CPUX, NULL);
	if (cpux_ctrl_thread) {
		hal_thread_stop(cpux_ctrl_thread);
		cpux_ctrl_thread = NULL;
	}
	if (cpux_ctrl_queue) {
		hal_queue_delete(cpux_ctrl_queue);
		cpux_ctrl_queue = NULL;
	}

	return 0;
}

int pm_plat_platops_init(void)
{
	int ret = 0;

	/* parse debug console UART from sys_config.fex once at boot. The result
	 * stays in dram_standby_head->uart_cfg (a persistent DRAM global) and is
	 * copied to SRAM together with the head on every suspend, so there is no
	 * need to re-parse fex on each suspend/resume cycle. */
	platops_parse_uart_cfg(dram_standby_head);

	if (sunxi_chip_alter_version() == SUNXI_CHIP_ALTER_VERSION_V821B) {
		/* enable app sleep list bug fix */
		HAL_CLR_SET_BITS(PWRCTRL_AON + PWR_CFG_REG, APP_SLP_LIST_EXT_MASK, 1 << APP_SLP_LIST_EXT_SHIFT);
	} else {
		/* a hardware bug makes VDDSYS current leakage, must set VDDON_CTRL1 to 0 */
		HAL_SET_BIT_VAL(HAL_REG_32BIT(PWRCTRL_RTC + ANA_PWR_RST_REG), SYS_ANA_VDDON_CTRL1_SHIFT, SYS_ANA_VDDON_CTRL1_VMASK, 0);
	}
	/* change DCXO cap array 0*/
	HAL_SET_BIT_VAL(HAL_REG_32BIT(CCU_AON + DCXO_CFG_REG), DCXO_TRIM_V09_SHIFT, DCXO_TRIM_V09_VMASK, 0x0);
	/* decrease Ddie DCXO current */
	HAL_SET_BIT_VAL(HAL_REG_32BIT(CCU_AON + DCXO_CFG_REG), DCXO_ICTRL_V09_SHIFT, DCXO_ICTRL_V09_VMASK, 0xd);
	/* change DCXO startup time */
	HAL_SET_BIT_VAL(HAL_REG_32BIT(PRCM + DCXO_EN_DLY_CNT_REG), DCXO_EN_DLY_CNT_SHIFT, DCXO_EN_DLY_CNT_VMASK, 0x3);
	HAL_SET_BIT_VAL(HAL_REG_32BIT(CCU_AON + DCXO_CFG1_REG), DCXO_CNT_TG_SHIFT, DCXO_CNT_TG_VMASK, 0x3e8);
	/* rccal set wakeup mode */
	HAL_SET_BIT_VAL(HAL_REG_32BIT(PRCM + RCOSC_CALIB_REG1), RCO_WUP_MODE_SEL_SHIFT, RCO_WUP_MODE_SEL_VMASK, 1);

	ret = pm_platops_register((suspend_ops_t *)&pm_cpus_ops);
	if (ret) {
		ret = -1;
		goto platops_err;
	}
	cpux_crtl_init();
	cpus_client_init();

	return 0;

platops_err:
	return ret;
}

int pm_plat_platops_deinit(void)
{
	cpus_client_deinit();
	cpux_crtl_deinit();
	pm_platops_register(NULL);

	return 0;
}

