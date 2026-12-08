/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef __AW_UNALIGNED_H__
#define __AW_UNALIGNED_H__

#include <aw_types.h>
#include <sunxi_hal_common.h>

static inline void bad_unaligned_access_length(void)
{
	backtrace(NULL, NULL, 0, 0, printf);
}

static inline void __bug_unaligned_x(void *ptr)
{
	backtrace(NULL, NULL, 0, 0, printf);
}

#undef  __force
#define __force
#undef  __typeof__
#define __typeof__  typeof

#define __get_unaligned_2_le(__p)                   \
    (__p[0] | __p[1] << 8)

#define __get_unaligned_2_be(__p)                   \
    (__p[0] << 8 | __p[1])

#define __get_unaligned_4_le(__p)                   \
    (__p[0] | __p[1] << 8 | __p[2] << 16 | __p[3] << 24)

#define __get_unaligned_4_be(__p)                   \
    (__p[0] << 24 | __p[1] << 16 | __p[2] << 8 | __p[3])

#define __get_unaligned_8_le(__p)                   \
    ((unsigned long long)__get_unaligned_4_le((__p+4)) << 32 |  \
     __get_unaligned_4_le(__p))

#define __get_unaligned_8_be(__p)                   \
    ((unsigned long long)__get_unaligned_4_be(__p) << 32 |      \
     __get_unaligned_4_be((__p+4)))

#define __get_unaligned_le16(ptr) ({              \
        const char *__p = (const char *)(ptr);      \
        __u64 __val = __get_unaligned_2_le(__p);  \
        (__force __u16)__val;        \
    })

#define __get_unaligned_le32(ptr) ({              \
        const char *__p = (const char *)(ptr);      \
        __u64 __val = __get_unaligned_4_le(__p);  \
        (__force __u32)__val;        \
    })

#define __get_unaligned_le64(ptr) ({              \
        const char *__p = (const char *)(ptr);      \
        __u64 __val = __get_unaligned_8_le(__p);  \
        (__force __u64)__val;        \
    })

#define __get_unaligned_le(ptr) ({          \
        const char *__p = (const char *)(ptr);    \
        __u64 __val;                            \
        switch (sizeof(*(ptr))) {                 \
            case 1:                                 \
                __val = *(const __u8 *)(__p);         \
                break;                              \
            case 2:                                 \
                __val = __get_unaligned_2_le(__p);  \
                break;                              \
            case 4:                                 \
                __val = __get_unaligned_4_le(__p);  \
                break;                              \
            case 8:                                 \
                __val = __get_unaligned_8_le(__p);  \
                break;                              \
            default:                                \
                bad_unaligned_access_length();      \
        };                                      \
        (__force __typeof__(*(ptr)))__val;      \
    })

#define __get_unaligned_be16(ptr) ({              \
        const char *__p = (const char *)(ptr);      \
        __u64 __val = __get_unaligned_2_be(__p);  \
        (__force __u16)__val;        \
    })

#define __get_unaligned_be32(ptr) ({              \
        const char *__p = (const char *)(ptr);      \
        __u64 __val = __get_unaligned_4_be(__p);  \
        (__force __u32)__val;        \
    })

#define __get_unaligned_be64(ptr) ({              \
        const char *__p = (const char *)(ptr);      \
        __u64 __val = __get_unaligned_8_be(__p);  \
        (__force __u64)__val;        \
    })

#define __get_unaligned_be(ptr) ({          \
        const char *__p = (const char *)(ptr);    \
        __u64 __val;                            \
        switch (sizeof(*ptr)) {                 \
            case 1:                                 \
                __val = *(const __u8 *)__p;         \
                break;                              \
            case 2:                                 \
                __val = __get_unaligned_2_be(__p);  \
                break;                              \
            case 4:                                 \
                __val = __get_unaligned_4_be(__p);  \
                break;                              \
            case 8:                                 \
                __val = __get_unaligned_8_be(__p);  \
                break;                              \
            default:                                \
                bad_unaligned_access_length();      \
        };                                      \
        (__force __typeof__(*(ptr)))__val;      \
    })

static inline void __put_unaligned_2_le(__u32 __v, register __u8 *__p)
{
    *__p++ = __v;
    *__p++ = __v >> 8;
}

static inline void __put_unaligned_2_be(__u32 __v, register __u8 *__p)
{
    *__p++ = __v >> 8;
    *__p++ = __v;
}

static inline void __put_unaligned_4_le(__u32 __v, register __u8 *__p)
{
    __put_unaligned_2_le(__v >> 16, __p + 2);
    __put_unaligned_2_le(__v, __p);
}

static inline void __put_unaligned_4_be(__u32 __v, register __u8 *__p)
{
    __put_unaligned_2_be(__v >> 16, __p);
    __put_unaligned_2_be(__v, __p + 2);
}

static inline void __put_unaligned_8_le(const unsigned long long __v, register __u8 *__p)
{
    /*
     * tradeoff: 8 bytes of stack for all unaligned puts (2
     * instructions), or an extra register in the long long
     * case - go for the extra register.
     */
    __put_unaligned_4_le(__v >> 32, __p + 4);
    __put_unaligned_4_le(__v, __p);
}

static inline void __put_unaligned_8_be(const unsigned long long __v, register __u8 *__p)
{
    /*
     * tradeoff: 8 bytes of stack for all unaligned puts (2
     * instructions), or an extra register in the long long
     * case - go for the extra register.
     */
    __put_unaligned_4_be(__v >> 32, __p);
    __put_unaligned_4_be(__v, __p + 4);
}

/*
 * Try to store an unaligned value as efficiently as possible.
 */
#define __put_unaligned_le(val,ptr)                 \
    ({                          \
        (void)sizeof(*(ptr) = (val));           \
        switch (sizeof(*(ptr))) {           \
            case 1:                     \
                *(ptr) = (val);             \
                break;                  \
            case 2: __put_unaligned_2_le((__force u16)(val),(__u8 *)(ptr)); \
                break;                  \
            case 4: __put_unaligned_4_le((__force u32)(val),(__u8 *)(ptr)); \
                break;                  \
            case 8: __put_unaligned_8_le((__force u64)(val),(__u8 *)(ptr)); \
                break;                  \
            default: __bug_unaligned_x(ptr);        \
                break;                  \
        }                       \
        (void) 0;                   \
    })

#define __put_unaligned_be(val,ptr)                 \
    ({                          \
        (void)sizeof(*(ptr) = (val));           \
        switch (sizeof(*(ptr))) {           \
            case 1:                     \
                *(ptr) = (val);             \
                break;                  \
            case 2: __put_unaligned_2_be((__force u16)(val),(__u8 *)(ptr)); \
                break;                  \
            case 4: __put_unaligned_4_be((__force u32)(val),(__u8 *)(ptr)); \
                break;                  \
            case 8: __put_unaligned_8_be((__force u64)(val),(__u8 *)(ptr)); \
                break;                  \
            default: __bug_unaligned_x(ptr);        \
                break;                  \
        }                       \
        (void) 0;                   \
    })

/* Allwinner All Platform is littledian */
#define get_unaligned   __get_unaligned_le
#define put_unaligned   __put_unaligned_le
// #define get_unaligned   __get_unaligned_be
// #define put_unaligned   __put_unaligned_be

#define get_unaligned_le16(ptr) (__get_unaligned_le16((ptr)))
#define get_unaligned_le32(ptr) (__get_unaligned_le32((ptr)))
#define get_unaligned_le64(ptr) (__get_unaligned_le64((ptr)))

#define put_unaligned_le16(val, ptr) (__put_unaligned_2_le((__force u16)(val), (__force __u8 *)(ptr)))
#define put_unaligned_le32(val, ptr) (__put_unaligned_4_le((__force u32)(val), (__force __u8 *)(ptr)))
#define put_unaligned_le64(val, ptr) (__put_unaligned_8_le((__force u64)(val), (__force __u8 *)(ptr)))

#define get_unaligned_be16(ptr) (__get_unaligned_be16((ptr)))
#define get_unaligned_be32(ptr) (__get_unaligned_be32((ptr)))
#define get_unaligned_be64(ptr) (__get_unaligned_be64((ptr)))

#endif /* __AW_UNALIGNED_H__ */
