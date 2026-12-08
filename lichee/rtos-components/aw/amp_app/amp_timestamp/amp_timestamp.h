/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __AMP_TIMESTAMP_H__
#define __AMP_TIMESTAMP_H__

#include <stdint.h>

typedef void *amp_ts_dev_t;

int amp_timestamp_init(void);

int amp_ts_get_dev(uint32_t id, amp_ts_dev_t *dev);

int amp_ts_get_timestamp(amp_ts_dev_t dev, uint64_t *timestamp);
int amp_ts_get_count_value(amp_ts_dev_t dev, uint64_t *count_value);
int amp_ts_get_count_freq(amp_ts_dev_t dev, uint32_t *freq);

#endif /* __AMP_TIMESTAMP_H__ */
