/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */

#include <hal_ts.h>
#include <hal_ccu.h>

#define __ASM_STR(x)   #x
#define CSR_TIME        0xc01
#define csr_read(csr)                       \
    ({                              \
        register unsigned long __v;             \
        __asm__ __volatile__ ("csrr %0, " __ASM_STR(csr)    \
                              : "=r" (__v) :            \
                              : "memory");          \
        __v;                            \
    })

static inline uint32_t get_cycles(void)
{
    return csr_read(CSR_TIME);
}

void HAL_TS_Enable(uint32_t en)
{
	en = en ? 1 : 0;
	HAL_SET_BIT_VAL(HAL_REG_32BIT(CCU_APP + CPUS_TS_CLOCK_REG), CPUS_TS_CLK_EN_SHIFT, CPUS_TS_CLK_EN_VMASK, en);
}

uint32_t HAL_TS_Gettick(void)
{
	return get_cycles();
}

uint32_t HAL_TS_GetUs(void)
{
	return HAL_TS_TickToUs(HAL_TS_Gettick());
}

void HAL_TS_Udelay(uint32_t us)
{
	uint32_t mark = HAL_TS_Gettick();
	uint32_t timeout = HAL_TS_UsToTick(us);

	while (HAL_TS_Gettick() - mark <= timeout);
}

void HAL_TS_Mdelay(uint32_t ms)
{
	uint32_t mark = HAL_TS_Gettick();
	uint32_t timeout = HAL_TS_UsToTick(ms * 1000);

	while (HAL_TS_Gettick() - mark <= timeout);
}

void HAL_TS_Tdelay(uint32_t tick)
{
	uint32_t mark = HAL_TS_Gettick();

	while (HAL_TS_Gettick() - mark < tick);
}

uint32_t HAL_TS_UsToTick(uint32_t us)
{
	return (us * (HAL_CCU_GetHoscFreq() / 1000000));
}

uint32_t HAL_TS_TickToUs(uint32_t tick)
{
	return (tick / (HAL_CCU_GetHoscFreq() / 1000000));
}

