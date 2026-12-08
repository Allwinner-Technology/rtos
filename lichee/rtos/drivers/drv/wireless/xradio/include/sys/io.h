/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _SYS_IO_H_
#define _SYS_IO_H_

#include "compiler.h"

#define BIT(nr)                 (1UL << (nr))

#define get_bvalue(addr)    (*((volatile unsigned char  *)(addr)))
#define put_bvalue(addr, v) (*((volatile unsigned char  *)(addr)) = (unsigned char)(v))
#define get_hvalue(addr)    (*((volatile unsigned short *)(addr)))
#define put_hvalue(addr, v) (*((volatile unsigned short *)(addr)) = (unsigned short)(v))
#define get_wvalue(addr)    (*((volatile unsigned int  *)(addr)))
#define put_wvalue(addr, v) (*((volatile unsigned int  *)(addr)) = (unsigned int)(v))

#define set_bit(addr, v)    (*((volatile unsigned char  *)(addr)) |=  (unsigned char)(v))
#define clr_bit(addr, v)    (*((volatile unsigned char  *)(addr)) &= ~(unsigned char)(v))
#define set_bbit(addr, v)   (*((volatile unsigned char  *)(addr)) |=  (unsigned char)(v))
#define clr_bbit(addr, v)   (*((volatile unsigned char  *)(addr)) &= ~(unsigned char)(v))
#define set_hbit(addr, v)   (*((volatile unsigned short *)(addr)) |=  (unsigned short)(v))
#define clr_hbit(addr, v)   (*((volatile unsigned short *)(addr)) &= ~(unsigned short)(v))
#define set_wbit(addr, v)   (*((volatile unsigned int  *)(addr)) |=  (unsigned int)(v))
#define clr_wbit(addr, v)   (*((volatile unsigned int  *)(addr)) &= ~(unsigned int)(v))

#define readb(addr)         (*((volatile unsigned char  *)(addr)))
#define readw(addr)         (*((volatile unsigned short *)(addr)))
#define readl(addr)         (*((volatile unsigned int  *)(addr)))
#define writeb(v, addr)     (*((volatile unsigned char  *)(addr)) = (unsigned char)(v))
#define writew(v, addr)     (*((volatile unsigned short *)(addr)) = (unsigned short)(v))
#define writel(v, addr)     (*((volatile unsigned int  *)(addr)) = (unsigned int)(v))

#ifdef ARRAY_SIZE
#undef ARRAY_SIZE
#endif
#define ARRAY_SIZE(n) (sizeof(n)/sizeof(n[0]))

/**
 * sr32 - clear & set a value in a bit range for a 32 bit address
 */
static __inline void sr32(unsigned int addr, unsigned int start_bit, unsigned int num_bits, unsigned int value)
{
    unsigned int tmp, msk = (1 << num_bits) - 1;
    tmp = readl((uintptr_t)addr) & ~(msk << start_bit);
    tmp |= value << start_bit;
    writel(tmp, (uintptr_t)addr);
}

#endif /* _SYS_IO_H_ */
