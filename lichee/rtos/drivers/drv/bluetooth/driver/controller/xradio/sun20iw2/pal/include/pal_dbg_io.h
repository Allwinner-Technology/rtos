/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */
 
#ifndef PAL_DBG_IO_H
#define PAL_DBG_IO_H

#include "pal_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*! \addtogroup PAL_DBG_IO
 *  \{ */
/**************************************************************************************************
  Data Types
**************************************************************************************************/
/*! \brief      Reserved DBG IO IDs. */
enum {
	/* System signals. */
	PAL_DBG_IO_ID_H_TASK        = 0x00,  /*!< High priority Task Debug. */
	PAL_DBG_IO_ID_L_TASK        = 0x01,  /*!< Low priority Task Debug. */
	PAL_DBG_IO_ID_BLE_INTRP     = 0x02,  /*!< BLE Interrupt Debug. */
	PAL_DBG_IO_ID_ERROR         = 0x03,  /*!< Error Debug. */
	PAL_DBG_IO_ID_LTASK_BB      = 0x04,
	PAL_DBG_IO_ID_LTASK_LL      = 0x05,
};

#define palBtPmSleepHandler_dbgio               (7)//up and down
#define ld_clock_isr_wl_dbgio                   (7)//up and down

#define btc_suspend_noirq_dbgio                 (10)//up
#define btc_resume_noirq_dbgio                  (10)//down

#define btc_bb_sleep_check_dbgio                (11)
#define btc_bb_sleep_check_out1_dbgio           (29)
#define btc_bb_sleep_check_out2_dbgio           (18)
#define btc_bb_sleep_check_out3_dbgio           (19)
#define palBtPmSleepTimerISR_dbgio              (24)

#define ld_clock_isr_dbgio                      (99)
#define ld_clock_isr_sniff_dbgio1               (25)
#define ld_clock_isr_sniff_dbgio2               (26)
#define ld_clock_isr_sniff_dbgio3               (27)
#define ld_clock_isr_sniff_dbgio4               (28)
#define ld_rx_clock_sniff1_dbgio                (99)
#define ld_rx_clock_sniff2_dbgio                (99)

#define ld_sleep_enter_dbgio                    (99)


/**************************************************************************************************
  Macros
**************************************************************************************************/

/**************************************************************************************************
  Function Declarations
**************************************************************************************************/

/* Initialization */
void PalIoInit(void);
void PalIoDeInit(void);

/* Control and Status */
void PalIoCtl(uint8_t io_num, uint8_t io_state);
void PalIoOn(uint8_t id);
void PalIoOff(uint8_t id);
void PalIoOnAndOff(uint8_t id, uint8_t delay);

/*! \} */    /* PAL_DBG_IO */

#ifdef __cplusplus
};
#endif

#endif /* PAL_DBG_IO_H */
