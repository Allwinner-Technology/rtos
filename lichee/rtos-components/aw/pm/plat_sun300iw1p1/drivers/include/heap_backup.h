/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _HEAP_BACKUP_H_
#define _HEAP_BACKUP_H_

#ifdef __cplusplus
extern "C" {
#endif

struct heap_backup_info {
	uint32_t header_num;
	uint32_t payload_num;
	uint32_t backup_size;
};

void *heap_get_start(void);
void *heap_get_end(void);
int heap_backup(struct heap_backup_info *info, uint32_t heap_start, uint32_t heap_end, uint32_t backup_start, uint32_t backup_end);
void heap_restore(uint32_t heap_start, uint32_t heap_end, uint32_t backup_start, uint32_t backup_end);

#ifdef __cplusplus
}
#endif
#endif /* _HEAP_BACKUP_H_ */

