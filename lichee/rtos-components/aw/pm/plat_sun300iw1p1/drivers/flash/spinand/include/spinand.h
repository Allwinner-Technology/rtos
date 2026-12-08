/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef  __SPINAND_H
#define  __SPINAND_H

#include "spinand_common.h"

s32 spinand_init(void);
s32 spinand_deinit(void);
s32 spinand_read(u32 sector_num, void *buffer, u32 N);
s32 spinand_check_badblock(u32 block_num);

#endif  /*__SPINAND_H*/