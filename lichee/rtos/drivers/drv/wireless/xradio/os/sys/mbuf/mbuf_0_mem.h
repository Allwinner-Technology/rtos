/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _MBUF_0_MEM_H_
#define _MBUF_0_MEM_H_

#if (CONFIG_MBUF_IMPL_MODE == 0)

#include <stdlib.h>

#define MB0_MEM_TRACE_SUM       0 /* trace memory usage sum */
#define MB0_MEM_TRACE_DETAIL    0 /* trace memory usage detail */

#if (MB0_MEM_TRACE_SUM || MB0_MEM_TRACE_DETAIL)

void *mbuf_malloc(size_t size);
void mbuf_free(void *ptr);

#define MB_MALLOC(l)    mbuf_malloc(l)
#define MB_FREE(p)      mbuf_free(p)

#else /* (MB0_MEM_TRACE_SUM || MB0_MEM_TRACE_DETAIL) */

#ifdef CONFIG_COMPONENTS_AMP
extern void *amp_align_malloc(int size);
extern void amp_align_free(void *ptr);
#define MB_MALLOC(l)    amp_align_malloc(l)
#define MB_FREE(p)      amp_align_free(p)
#else
#define MB_MALLOC(l)    malloc(l)
#define MB_FREE(p)      free(p)
#endif
#endif /* (MB0_MEM_TRACE_SUM || MB0_MEM_TRACE_DETAIL) */

#endif /* (CONFIG_MBUF_IMPL_MODE == 0) */
#endif /* _MBUF_0_MEM_H_ */
