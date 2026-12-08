/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _HEAP_LEAK_H_
#define _HEAP_LEAK_H_

#ifdef __cplusplus
extern "C" {
#endif

void heap_leak_init(void);
void heap_leak_deinit(void);
void heap_leak_start(void);
void heap_leak_stop(void);
void heap_leak_show(void);
void heap_leak_show_tag(const char *tag);
void heap_leak_reset(void);

#ifdef __cplusplus
}
#endif
#endif /* _HEAP_LEAK_H_ */
