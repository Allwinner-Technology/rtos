/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifndef __DEBUG_SPI_H__
#define __DEBUG_SPI_H__

#include <hal_log.h>
#include "spi-sunxi.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SPI_INFO(sspi, fmt, arg...)	hal_log_info("hal-sspi %08lx.sspi%d: " fmt, sspi->base_addr, sspi->bus_num, ##arg)
#define SPI_WARN(sspi, fmt, arg...)	hal_log_warn("hal-sspi %08lx.sspi%d: " fmt, sspi->base_addr, sspi->bus_num, ##arg)
#define SPI_ERR(sspi, fmt, arg...)	hal_log_err("hal-sspi %08lx.sspi%d: " fmt, sspi->base_addr, sspi->bus_num, ##arg)
#define SPI_DBG(sspi, fmt, arg...)	hal_log_debug("hal-sspi %08lx.sspi%d: " fmt, sspi->base_addr, sspi->bus_num, ##arg)

__attribute__((__unused__)) static void sunxi_spi_dump_reg(struct sunxi_spi *sspi, uint32_t offset, uint32_t len)
{
	int i, cnt;
	char buf[64];

	for (i = 0; i < len; i += 0x10) {
		cnt = 0;
		cnt += sprintf(buf + cnt, "0x%08lx: ", sspi->base_addr + offset + i);
		cnt += sprintf(buf + cnt, "%08x ", hal_readl(sspi->base_addr + offset + i + 0x0));
		cnt += sprintf(buf + cnt, "%08x ", hal_readl(sspi->base_addr + offset + i + 0x4));
		cnt += sprintf(buf + cnt, "%08x ", hal_readl(sspi->base_addr + offset + i + 0x8));
		cnt += sprintf(buf + cnt, "%08x ", hal_readl(sspi->base_addr + offset + i + 0xc));
		printf("%s\n", buf);
	}
}

__attribute__((__unused__)) static void sunxi_spi_dump_data(struct sunxi_spi *sspi, const uint8_t *buf, uint32_t len)
{
	int i, cnt = 0;
	char tmp[64];

	if (len > 256)
		len = 256;

	for (i = 0; i < len; i++) {
		if (i % 0x10 == 0) {
			cnt = 0;
			cnt += sprintf(tmp + cnt, "0x%08x: ", i);
		}
		cnt += sprintf(tmp + cnt, "%02x ", buf[i]);
		if ((i % 0x10 == 0xf) || (i == (len - 1)))
			printf("%s\n", tmp);
	}
}

#ifdef __cplusplus
}
#endif

#endif /* __DEBUG_SPI_H__ */
