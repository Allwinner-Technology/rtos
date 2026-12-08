/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _FLASH_BASE_H_
#define _FLASH_BASE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <stdarg.h>

typedef struct {
	void(*usleep)(uint32_t us);
	int(*vprintf)(const char *fmt, void *);
} flash_func_t;

int flash_base_register_function(flash_func_t *func);
uint32_t flash_base_get_hosc_freq(void);
uint32_t flash_base_get_us(void);
void flash_base_udelay(uint32_t us);
void flash_base_flush_dcache(unsigned long addr, unsigned long size);
void flash_base_invalid_dcache(unsigned long addr, unsigned long size);
int flash_base_register_vprintf(int(*vprintf)(const char *fmt, void *));
int flash_base_ptinrf(const char *fmt, ...);

#ifdef __cplusplus
}
#endif
#endif /* _STANDBY_HAL_PWRCTRL_H_ */

