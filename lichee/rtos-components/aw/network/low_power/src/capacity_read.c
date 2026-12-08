/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#include "capacity_read.h"

static twi_status_t twi_byte_init(void)
{
	twi_status_t ret;
	if (!(HAL_REG_32BIT(CCU_APP_BUS_CLK_REG) & 1<<TWI0_CLK_BIT))
		HAL_REG_32BIT(CCU_APP_BUS_CLK_REG) |= 1<<TWI0_CLK_BIT;
	ret = hal_twi_init(PORT_TWI);
	return ret;
}

static twi_status_t twi_byte_deinit(void)
{
	twi_status_t ret;
	ret = hal_twi_uninit(PORT_TWI);
	if (HAL_REG_32BIT(CCU_APP_BUS_CLK_REG) & 1<<TWI0_CLK_BIT)
		HAL_REG_32BIT(CCU_APP_BUS_CLK_REG) &= ~(1<<TWI0_CLK_BIT);
	return ret;
}

static twi_status_t twi_byte_read(uint8_t *reg_val)
{
	twi_status_t ret;
	ret = hal_twi_read(PORT_TWI, I2C_SLAVE, SLAVE_ADDR, SOC_REG_ADDR, reg_val, 1);
	return ret;
}

static twi_status_t sleep_bit_set(uint8_t st)
{
	twi_msg_t msg;
	twi_status_t ret;
	uint8_t buf[2];
	uint8_t reg_val;

	ret = hal_twi_read(PORT_TWI, I2C_SLAVE, SLAVE_ADDR, MODE_REG_ADDR, &reg_val, 1);
	if (ret != TWI_STATUS_OK)
		return ret;
	if (st) {
		if (reg_val & 1<<BIT_SLEEP)
			return TWI_STATUS_OK;
		else
			reg_val |= (1<<BIT_SLEEP);
	} else {
		if (!(reg_val & 1<<BIT_SLEEP))
			return TWI_STATUS_OK;
		else
			reg_val &= ~(1<<BIT_SLEEP);
	}

	buf[0] = MODE_REG_ADDR;
	buf[1] = reg_val;
	msg.flags = 0;
	msg.addr = SLAVE_ADDR;
	msg.len = 2;
	msg.buf = buf;
	ret = hal_twi_write(PORT_TWI, &msg, 1);
	return ret;
}

int capacity_read_init(void) {
	twi_status_t ret;

	ret = twi_byte_init();
	if (ret != TWI_STATUS_OK) {
		printf("[%s:%d]twi_byte_init failed, ret=%d.\n", __FILE__, __LINE__, ret);
		return TWI_STATUS_ERROR;
	}

	ret = sleep_bit_set(0);
	if (ret != TWI_STATUS_OK) {
		printf("[%s:%d]sleep_bit_set failed, ret=%d.\n", __FILE__, __LINE__, ret);
		return TWI_STATUS_ERROR;
	}

	ret = twi_byte_deinit();
	if (ret != TWI_STATUS_OK) {
		printf("[%s:%d]twi_byte_deinit failed, ret=%d.\n", __FILE__, __LINE__, ret);
		return TWI_STATUS_ERROR;
	}

	return TWI_STATUS_OK;
}

int capacity_read(uint8_t *cap) {
	twi_status_t ret;

	ret = twi_byte_init();
	if (ret != TWI_STATUS_OK) {
		printf("[%s:%d]twi_byte_init failed, ret=%d.\n", __FILE__, __LINE__, ret);
		return TWI_STATUS_ERROR;
	}

	ret = twi_byte_read(cap);
	if (ret != TWI_STATUS_OK) {
		printf("[%s:%d]twi_byte_read failed, ret=%d.\n", __FILE__, __LINE__, ret);
		return TWI_STATUS_ERROR;
	}

	ret = twi_byte_deinit();
	if (ret != TWI_STATUS_OK) {
		printf("[%s:%d]twi_byte_deinit failed, ret=%d.\n", __FILE__, __LINE__, ret);
		return TWI_STATUS_ERROR;
	}

	return TWI_STATUS_OK;
}