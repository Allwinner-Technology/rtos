/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#include <stdio.h>
#include <console.h>
#include <sunxi_hal_twi.h>
#include <hal_def.h>
#include <pm_task.h>

#define PORT_TWI		0
#define SLAVE_ADDR		0x62
#define SOC_REG_ADDR	0x08
#define MODE_REG_ADDR	0x02
#define BIT_SLEEP		0
#define TWI0_CLK_BIT	14
#define CCU_APP_BUS_CLK_REG	0x42001080

int capacity_read_init(void);
int capacity_read(uint8_t *);
