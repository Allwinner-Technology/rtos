/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _PAL_EFPG_H
#define _PAL_EFPG_H

#ifdef __cplusplus
extern "C" {
#endif

int PalEfpgReadAll(uint32_t start, uint32_t num, uint8_t *data);

#ifdef __cplusplus
};
#endif

#endif

