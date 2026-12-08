/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _RTOS_CONST_H
#define _RTOS_CONST_H

#ifdef __ASSEMBLY__
#define __ASM_STR(x)    x
#define _AC(X,Y)    X
#define _AT(T,X)    X

#else

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#define __ASM_STR(x)    #x
#define __AC(X,Y)   (X##Y)
#define _AC(X,Y)    __AC(X,Y)
#define _AT(T,X)    ((T)(X))

#endif

#endif  //_RTOS_CONST_H