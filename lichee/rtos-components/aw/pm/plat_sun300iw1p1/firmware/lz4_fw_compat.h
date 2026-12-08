#ifndef __LZ4_FW_COMPAT_H__
#define __LZ4_FW_COMPAT_H__

#include <stdint.h>
#include <string.h>

#define PREBOOT

#ifndef CONFIG_BITS_PER_LONG
#define CONFIG_BITS_PER_LONG 32
#endif

#ifndef CONFIG_LITTLE_ENDIAN
#define CONFIG_LITTLE_ENDIAN 1
#endif

#ifndef __always_inline
#define __always_inline __attribute__((always_inline)) inline
#endif

#ifndef likely
#define likely(x)	__builtin_expect(!!(x), 1)
#endif

#ifndef unlikely
#define unlikely(x)	__builtin_expect(!!(x), 0)
#endif

#endif
