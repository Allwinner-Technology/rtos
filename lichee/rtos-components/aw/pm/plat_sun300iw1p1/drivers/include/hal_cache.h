/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _STANDBY_HAL_CACHE_H_
#define _STANDBY_HAL_CACHE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <hal_def.h>

typedef struct sysmap_backup {
    uint32_t addr0;
    uint32_t addr1;
    uint32_t addr2;
    uint32_t addr3;
    uint32_t addr4;
    uint32_t addr5;
    uint32_t addr6;
    uint32_t addr7;
    uint32_t attr_set;
} sysmap_backup_t;

void HAL_CACHE_CleanInvalidAllDcache(void);
void HAL_CACHE_CleanAllDcache(void);
void HAL_CACHE_IvalidAllDcache(void);
void HAL_CACHE_CleanDcache(unsigned long addr, unsigned long size);
void HAL_CACHE_InvalidDcache(unsigned long addr, unsigned long size);
void HAL_CACHE_EnableDcache(void);
void HAL_CACHE_DisableDcache(void);
void HAL_CACHE_EnableIcache(void);
void HAL_SYSMAP_Backup(sysmap_backup_t *cfg);
void HAL_SYSMAP_Restore(sysmap_backup_t *cfg);

#ifdef __cplusplus
}
#endif
#endif /* _STANDBY_HAL_CCU_H_ */

