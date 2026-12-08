/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


/* porting defination */
#define printf(fmt,...)

#include <flash_base.h>
unsigned int timer_get_us(void)
{
	return flash_base_get_us();
}
