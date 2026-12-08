/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _AW_COMMON_H
#define _AW_COMMON_H

#include <sunxi_hal_common.h>

#ifndef GET_OFFSET
#define GET_OFFSET(TYPE, MEMBER) ((size_t) &((TYPE *)0)->MEMBER)
#endif

#ifndef GET_CONTAINER
#define GET_CONTAINER(ptr, container_type, member_name) ({ \
	const typeof(((container_type *)0)->member_name) * _member_ptr = (ptr); \
	(container_type *)((char *)_member_ptr - GET_OFFSET(container_type, member_name)); })
#endif

#ifndef container_of
#define container_of GET_CONTAINER
#endif

#define UNUSED(x) (void)x

#ifdef CONFIG_KERNEL_FREERTOS
/*
 * Kernel pointers have redundant information, so we can use a
 * scheme where we can return either an error code or a dentry
 * pointer with the same return value.
 *
 * This should be a per-architecture thing, to allow different
 * error and pointer decisions.
 */
#define MAX_ERRNO   4095

#define IS_ERR_VALUE(x) ((x) >= (unsigned long)-MAX_ERRNO)

static inline void *ERR_PTR(long error)
{
    return (void *) error;
}

static inline long PTR_ERR(const void *ptr)
{
    return (long) ptr;
}

static inline long IS_ERR(const void *ptr)
{
    return IS_ERR_VALUE((unsigned long)ptr);
}

static inline bool IS_ERR_OR_NULL(const void *ptr)
{
	return (!ptr) || IS_ERR_VALUE((unsigned long)ptr);
}
#endif
#endif  /*_AW_COMMON_H*/
