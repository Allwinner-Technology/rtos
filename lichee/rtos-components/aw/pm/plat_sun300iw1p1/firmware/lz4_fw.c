#include "lz4_fw_compat.h"

int backtrace(void) { return 0; }

#include "lz4_compress.c"
#include "lz4_decompress.c"
