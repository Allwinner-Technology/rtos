/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _FLASH_HEAD_H_
#define _FLASH_HEAD_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <flash_base.h>

struct flash_head {
	uint32_t magic;
	int(*flash_config)(void *priv);
	int(*flash_init)(void);
	int(*flash_deinit)(void);
	int(*flash_read)(uint32_t sector, uint32_t sector_num, void *buff);
	int(*flash_register_function)(flash_func_t *func);
};

#ifdef __cplusplus
}
#endif
#endif /* _LOAD_IMAGE_H_ */


