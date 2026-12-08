/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __BT_CTRL_H_
#define __BT_CTRL_H_

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
	BT_EVENT_ID_C2H = 0,
	BT_EVENT_ID_C2H_CB,
	BT_EVENT_ID_MAX,
} bt_event_id_t;

typedef void (*bt_event_cb_func)(uint8_t type, const uint8_t *pBuffStart, uint32_t buffOffset, uint32_t buffLen);

#ifdef __cplusplus
}
#endif

#endif /* __BT_CTRL_H_ */

