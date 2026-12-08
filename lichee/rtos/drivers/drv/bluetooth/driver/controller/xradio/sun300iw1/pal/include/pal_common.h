/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */
 
#ifndef __PAL_COMMON_H_
#define __PAL_COMMON_H_

/** Includes --------------------------------------------------------------- */
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

/** Types ------------------------------------------------------------------ */
/** Constants -------------------------------------------------------------- */
/** Macro ------------------------------------------------------------------ */
#ifndef ARRAY_SIZE
#define ARRAY_SIZE(x)       (sizeof(x) / sizeof((x)[0]))
#endif

#ifndef RANGEOF
#define RANGEOF(num, start, end) (((num) <= (end)) && ((num) >= (start)))
#endif

/** Functions -------------------------------------------------------------- */

#endif /* __PAL_COMMON_H_ */

/************** (C) COPYRIGHT 2019-2020 XRADIO, INC. ******* END OF FILE *****/

