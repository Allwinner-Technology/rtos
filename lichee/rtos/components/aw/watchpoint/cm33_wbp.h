/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef CM33_WBP_H
#define CM33_WBP_H

#ifdef __cplusplus
extern "C" {
#endif

enum watchpoint_mode {
	DWT_READ,     /*trigger dwt exception when read*/
	DWT_WRITE,    /*trigger dwt exception when write*/
	DWT_ACCESS,   /*trigger dwt exception when read or write*/
	DWT_BREAKPOINT, /*trigger dwt exception when instruction match*/
};

struct watchpoint {
	unsigned int address;
	unsigned int length;
	enum watchpoint_mode rw;
    unsigned int id;
};

#ifdef __cplusplus
}
#endif

#endif
