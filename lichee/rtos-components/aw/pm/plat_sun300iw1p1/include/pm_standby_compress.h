/*
 * Copyright (c) 2019-2025 Allwinner Technology Co., Ltd. ALL rights reserved.
 *
 * Shared constants for the standby LZ4-compressed backup feature.
 * Include path is visible to both the RTOS image and the standby firmware.
 */
#ifndef __PM_STANDBY_COMPRESS_H__
#define __PM_STANDBY_COMPRESS_H__

#ifdef CONFIG_PM_STANDBY_COMPRESS
/* Fixed DDR buffer for the uncompressed standby backup, placed just past the
 * RTOS DDR region (ARCH_START + ARCH_MEM_LENGTH). Being outside the RTOS image,
 * load_rtos() clearing .bss_unsaved cannot clobber the decompressed data, so a
 * single-phase resume is enough. */
#define PM_STANDBY_COMPRESS_BUF_ADDR       (CONFIG_ARCH_START_ADDRESS + CONFIG_ARCH_MEM_LENGTH)
/* The uncompressed data area starting at BUF_ADDR has no capacity limit: during
 * suspend/resume the DDR beyond the RTOS image is otherwise unused, so the
 * backup may grow freely. The real bound is whether the LZ4 output fits in SRAM
 * (LZ4_compress_fast returns 0 on overflow). WORKMEM_OFFSET is only the physical
 * write-protect bound for heap_backup() and the location of the LZ4 scratch
 * workspace (>= LZ4_STREAMSIZE 0x4020), chosen far beyond any realistic backup
 * size so it never constrains the data area. */
#define PM_STANDBY_COMPRESS_WORKMEM_OFFSET (0x100000)
#endif

#endif
