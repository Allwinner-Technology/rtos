/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _PAL_DEBUG_H
#define _PAL_DEBUG_H

#ifdef __cplusplus
extern "C" {
#endif

int PalBacktraceGet(void *output[], int len);

int PalBacktraceShow(void);

#ifdef __cplusplus
};
#endif

#endif
