/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _SYS_MBUF_H_
#define _SYS_MBUF_H_

#if (CONFIG_MBUF_IMPL_MODE == 0)
#include "sys/mbuf_0.h"
#elif (CONFIG_MBUF_IMPL_MODE == 1)
#include "sys/mbuf_1.h"
#else
#error "Invalid CONFIG_MBUF_IMPL_MODE!"
#endif

#endif /* !_SYS_MBUF_H_ */
