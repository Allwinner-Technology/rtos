/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

/**
  * @file  hal_clock.h
  * @author  ALLWINNERTECH IOT WLAN Team
  */

#ifndef _DRIVER_CHIP_HAL_CLOCK_H_
#define _DRIVER_CHIP_HAL_CLOCK_H_

//#include "hal_prcm.h"
#include "hal_ccm.h"
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Get HF clock, which is the value of external high frequency oscillator
 * @return HF clock in Hz
 */
static __always_inline uint32_t HAL_GetHFClock(void)
{
//	return HAL_PRCM_GetHFClock();
	printf("%s,%d Warning Use fix value 24000000\n", __FUNCTION__,__LINE__);
	return 40*1000*1000;
}

/**
 * @brief Get LF clock, which is the value of low frequence oscillator
 * @return LF clock in Hz
 */
static __always_inline uint32_t HAL_GetLFClock(void)
{
	//return HAL_PRCM_GetLFClock();
	printf("********%s, %d Error:Empty implementation*******\n", __FUNCTION__,__LINE__);
	return 24*1000*1000;
}

/**
 * @brief Get CPU clock
 * @return CPU clock in Hz
 */
static __always_inline uint32_t HAL_GetCPUClock(void)
{
	//return HAL_PRCM_GetCPUAClk();
	printf("********%s, %d Error:Empty implementation*******\n", __FUNCTION__,__LINE__);
	return 24*1000*1000;
}

/**
 * @brief Get Device clock
 * @return Device clock in Hz
 */
static __always_inline uint32_t HAL_GetDevClock(void)
{
//	return HAL_PRCM_GetDevClock();
#ifndef SDC_PLL_CLK  
    printf("%s,%d Warning Use fix value 1200000000\n", __FUNCTION__,__LINE__);
	return 1200*1000*1000;
#else
 printf("%s,%d Warning Use fix value %d\n", __FUNCTION__,__LINE__, SDC_PLL_CLK);
	return SDC_PLL_CLK;
#endif
}

/**
 * @brief Get AHB1 clock
 * @return AHB1 clock in Hz
 */
static __always_inline uint32_t HAL_GetAHB1Clock(void)
{
	//return HAL_CCM_BusGetAHB1Clock();
	printf("********%s, %d Error:Empty implementation*******\n", __FUNCTION__,__LINE__);
	return 24*1000*1000;
}

/**
 * @brief Get AHB2 clock
 * @return AHB2 clock in Hz
 */
static __always_inline uint32_t HAL_GetAHB2Clock(void)
{
	//return HAL_CCM_BusGetAHB2Clock();
	printf("********%s, %d Error:Empty implementation*******\n", __FUNCTION__,__LINE__);
	return 24*1000*1000;
}

/**
 * @brief Get APB clock
 * @return APB clock in Hz
 */
static __always_inline uint32_t HAL_GetAPBClock(void)
{
	//return HAL_CCM_BusGetAPBClock();
	printf("********%s, %d Error:Empty implementation*******\n", __FUNCTION__,__LINE__);
	return 24*1000*1000;
}

#ifdef __cplusplus
}
#endif

#endif /* _DRIVER_CHIP_HAL_CLOCK_H_ */
