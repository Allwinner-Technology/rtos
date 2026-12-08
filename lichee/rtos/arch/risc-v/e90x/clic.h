/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef __RV_CLIC_H__
#define __RV_CLIC_H__

/*
 * RISC-V Core Local Interrupt Controller register layout.
 *
 * The CLIC is memory mapped from the CLIC base with two banks of interest:
 * a set of global configuration words at the start of the block, and one
 * per-interrupt register group indexed by the interrupt number.  Each
 * interrupt group occupies four bytes and packs four control bytes, see
 * CLIC_INT_X_*_REG_OFF below.
 */

/* Global CLIC configuration registers (relative to the CLIC base). */
#define CLIC_CFG_REG_OFF        0x00    /*  global config                 */
#define CLIC_INFO_REG_OFF       0x04    /*  feature / capability info     */
#define CLIC_MINTTHRESH_REG_OFF 0x08    /*  machine interrupt threshold   */

/* Per-interrupt registers: base offset of the first interrupt group. */
#define CLIC_INT_IP_REG_OFF     0x1000  /*  pending            byte       */
#define CLIC_INT_IE_REG_OFF     0x1001  /*  enable             byte       */
#define CLIC_INT_ATTR_REG_OFF   0x1002  /*  vector/trigger     byte       */
#define CLIC_INT_CTRL_REG_OFF   0x1003  /*  priority           byte       */

/* Every interrupt group occupies this many bytes in the register block. */
#define CLIC_INT_REG_ADDR_INTERVAL 0x4

/* Byte offset of a register within the group of interrupt "id". */
#define CLIC_INT_X_IP_REG_OFF(id)     (CLIC_INT_IP_REG_OFF   + (id) * CLIC_INT_REG_ADDR_INTERVAL)
#define CLIC_INT_X_IE_REG_OFF(id)     (CLIC_INT_IE_REG_OFF   + (id) * CLIC_INT_REG_ADDR_INTERVAL)
#define CLIC_INT_X_ATTR_REG_OFF(id)   (CLIC_INT_ATTR_REG_OFF + (id) * CLIC_INT_REG_ADDR_INTERVAL)
#define CLIC_INT_X_CTRL_REG_OFF(id)   (CLIC_INT_CTRL_REG_OFF + (id) * CLIC_INT_REG_ADDR_INTERVAL)

/* Word-aligned view of the pending register, used for bulk save/restore. */
#define CLIC_INX_X_32BIT_REG_OFF(id)  (CLIC_INT_IP_REG_OFF   + (id) * CLIC_INT_REG_ADDR_INTERVAL)

/* CLIC_CFG_REG bit fields */
#define PREEMPTION_PRIORITY_BITS_SHIFT 1
#define PREEMPTION_PRIORITY_BITS_MASK  (0xF << PREEMPTION_PRIORITY_BITS_SHIFT)

/* CLIC_INFO_REG bit fields */
#define IRQ_CNT_SHIFT           0
#define IRQ_CNT_MASK            (0x1FFF << IRQ_CNT_SHIFT)

#define HW_VERSION_SHIFT        13
#define HW_VERSION_MASK         (0xF << HW_VERSION_SHIFT)

#define HW_IMPL_VERSION_SHIFT   17
#define HW_IMPL_VERSION_MASK    (0xF << HW_IMPL_VERSION_SHIFT)

#define CTRL_REG_BITS_SHIFT     21
#define CTRL_REG_BITS_MASK      (0xF << CTRL_REG_BITS_SHIFT)

/* CLIC_INT_IP_REG bit fields */
#define IP_SHIFT                0
#define IP_BIT_MASK             (0x1 << IP_SHIFT)

/* CLIC_INT_IE_REG bit fields */
#define IE_SHIFT                0
#define IE_BIT_MASK             (0x1 << IE_SHIFT)

/* CLIC_INT_ATTR_REG bit fields */
#define HW_VECTOR_IRQ_SHIFT     0
#define HW_VECTOR_IRQ_BIT_MASK  (0x1 << HW_VECTOR_IRQ_SHIFT)

#define TRIGGER_TYPE_SHIFT      1
#define TRIGGER_TYPE_BIT_MASK   (0x3 << TRIGGER_TYPE_SHIFT)

extern irq_controller_ops_t g_rv_clic_ops;

#if defined(CONFIG_COMPONENTS_PM)
int clic_pm_init(void *obj);
#endif
#endif /* __RV_CLIC_H__ */
