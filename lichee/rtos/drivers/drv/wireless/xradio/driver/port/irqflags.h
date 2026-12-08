/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _XRADIO_IRQFLAGS_H
#define _XRADIO_IRQFLAGS_H

#ifdef __cplusplus
extern "C" {
#endif

#include "sys/interrupt.h"

#define raw_local_irq_save(flags)	\
	do {				\
		flags = xr_irq_save();	\
	} while (0)

#define raw_local_irq_restore(flags)	\
	do {				\
		xr_irq_restore(flags);	\
	} while (0)

#define local_irq_save(flags)		raw_local_irq_save(flags)
#define local_irq_restore(flags)	raw_local_irq_restore(flags)

#ifdef __cplusplus
}
#endif

#endif
