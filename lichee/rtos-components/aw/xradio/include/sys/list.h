/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef _SYS_LIST_H
#define _SYS_LIST_H

#ifdef __cplusplus
extern "C" {
#endif

#include "compiler.h"

/*
 * Extension doubly linked list implementation based on aw_list.h
 */

/* use aw_list.h implementation to replace xradio's list implementation */
#define XR_USE_AW_LIST   1

#if XR_USE_AW_LIST
#include "hal/aw_list.h"
#endif

#endif /* _SYS_LIST_H */
