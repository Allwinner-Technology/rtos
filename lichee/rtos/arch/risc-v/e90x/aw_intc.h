/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef __AW_INTC_H__
#define __AW_INTC_H__

#define AW_INTC_IRQ_CNT 8

extern irq_controller_ops_t g_aw_intc_ops;

#if defined(CONFIG_COMPONENTS_PM)
int aw_intc_pm_init(void *obj);
#endif
#endif /* __AW_INTC_H__ */