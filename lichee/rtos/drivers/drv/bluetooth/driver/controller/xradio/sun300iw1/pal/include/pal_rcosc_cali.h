/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef _PAL_RCOSC_CALI_H_
#define _PAL_RCOSC_CALI_H_

/** Constants -------------------------------------------------------------- */

/** Function Declarations -------------------------------------------------- */
#if 0
void rcosc_cali_init(void); //
void rcosc_cali_deinit(void);//

void rcosc_cali_restart(void);
void rcosc_cali_hosc_set(uint32_t hosc_clk);

void rcosc_cali_wup_set(uint16_t phase_1_wup_time,
                        uint8_t phase_1_wup_cnt,
                        uint8_t phase_2_wup_time,
                        uint8_t phase_2_wup_cnt,
                        uint8_t phase_3_wup_time);

void ble_clk32k_switch(uint8_t switch_to_rcosc);

uint32_t ble_clk32k_switch_loss_get(void);
#endif

/** Constants -------------------------------------------------------------- */
#define RCOCAL_DFT_WUP_TIME                   640
#define RCOCAL_DFT_PHASE_1_CNT                5
#define RCOCAL_DFT_PHASE_2_CNT                3

#define RCOCAL_OUT_CLK                        32000
#define RCOCAL_CNT_TAGT                       8192

typedef enum {
	BLE_32K_CLOCK_LFCLKORRCOSC   = 0,
	BLE_32K_CLOCK_RCCAL          = 1,
	BLE_32K_CLOCK_HOSC32K        = 2,
} BLE_32KClockType;

/** Function Declarations -------------------------------------------------- */
void rcosc_cali_init(void);
void rcosc_cali_deinit(void);

uint32_t ble_clk32k_switch_loss_get(void);
void ble_hosc_32k_start();
void ble_hosc_32k_stop();
void ble_rcosc_cal_32k_start();
void ble_rcosc_cal_32k_stop();
void ble_lfclkOrRcosc_32k_start();

void ble_32k_init(BLE_32KClockType type);
void ble_32k_deinit();

/* reset some rccal param for ble */
#define BLE_RCCAL_INACCURATE_WALKAROUND         1

#if BLE_RCCAL_INACCURATE_WALKAROUND
void ble_rccal_set(uint8_t phase1_num, uint8_t phase2_num, uint16_t wup_time, uint32_t phase2_time);
#endif

#endif /* _PAL_RCOSC_CALI_H_ */

/******************* (C) COPYRIGHT 2019 XRADIO, INC. ******* END OF FILE *****/
