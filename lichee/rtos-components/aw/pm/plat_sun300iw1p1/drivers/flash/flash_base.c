/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#include <flash_base.h>
#include <flash_head.h>
#include <string.h>

#define L1_CACHE_BYTES   (32)
#define __ASM_STR(x)     #x
#define CSR_TIME         0xc01
#define csr_read(csr)                       \
    ({                              \
        register unsigned long __v;             \
        __asm__ __volatile__ ("csrr %0, " __ASM_STR(csr)    \
                              : "=r" (__v) :            \
                              : "memory");          \
        __v;                            \
    })


extern struct flash_head g_flash_head;
static flash_func_t g_flash_func;

int flash_base_register_function(flash_func_t *func)
{
	if (func == NULL) {
		return -1;
	}
	memcpy(&g_flash_func, func, sizeof(g_flash_func));
	return 0;
}

uint32_t flash_base_get_hosc_freq(void)
{
	if (*(volatile uint32_t *)(0x4A010404) & (1 << 31)) {
		return 24000000;
	}
	return 40000000;
}

uint32_t flash_base_get_us(void)
{
	return (csr_read(CSR_TIME) / (flash_base_get_hosc_freq() / 1000000));
}

void flash_base_udelay(uint32_t us)
{
	uint32_t mark;
	uint32_t timeout;

	if (us >= 1000 && g_flash_func.usleep) {
		g_flash_func.usleep(us);
		return;
	}
	mark = csr_read(CSR_TIME);
	timeout = us * (flash_base_get_hosc_freq() / 1000000);
	while (csr_read(CSR_TIME) - mark <= timeout);
}

void flash_base_flush_dcache(unsigned long addr, unsigned long size)
{
	register unsigned long i asm("a5");

	i = addr & ~(L1_CACHE_BYTES - 1);

	for (; i < (addr + size); i += L1_CACHE_BYTES)
	{
		/* clean && invalid */
		asm volatile(".word 0x02b7800b\n":::"memory");
	}
	asm volatile("fence w,w":::"memory");
}

void flash_base_invalid_dcache(unsigned long addr, unsigned long size)
{
	register unsigned long i asm("a5");

	i = addr & ~(L1_CACHE_BYTES - 1);

	for (; i < (addr + size); i += L1_CACHE_BYTES)
	{
		asm volatile(".word 0x02a7800b\n":::"memory");
	}
	asm volatile("fence w,w":::"memory");
}

int flash_base_ptinrf(const char *fmt, ...)
{
	va_list arg;
	int ret;

	if (g_flash_func.vprintf == NULL) {
		return -1;
	}
	va_start(arg, fmt);
	ret = g_flash_func.vprintf(fmt, arg);
	va_end(arg);
	return ret;
}

