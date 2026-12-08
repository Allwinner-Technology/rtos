/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */



#ifndef __PLATFORM_CCU_H__
#define __PLATFORM_CCU_H__

#if defined(CONFIG_ARCH_SUN55IW6)
#include "sun55iw6/sun55iw6_ccu_id.h"

#include "sun55iw6/sun55iw6_src_ccu.h"
#include "sun55iw6/sun55iw6_app_ccu.h"
#include "sun55iw6/sun55iw6_prcm_ccu.h"
#include "sun55iw6/sun55iw6_rtc_ccu.h"
#endif

#if defined(CONFIG_ARCH_SUN300IW1)
#include "sun300iw1/sun300iw1_ccu_id.h"

#include "sun300iw1/sun300iw1_src_ccu.h"
#include "sun300iw1/sun300iw1_aon_ccu.h"
#include "sun300iw1/sun300iw1_app_ccu.h"
#include "sun300iw1/sun300iw1_rtc_ccu.h"

#define PLAT_HIGH_FREQ_CRYSTAL_CC_ID AW_AON_CCU
#define PLAT_HIGH_FREQ_CRYSTAL_CLK_ID CLK_AON_HOSC_FAKE_MUX
#endif

#endif /* __PLATFORM_CCU_H__ */
