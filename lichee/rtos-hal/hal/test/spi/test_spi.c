/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>

#include <hal_log.h>
#include <hal_cmd.h>
#include <hal_mem.h>
#include <sunxi_hal_spi.h>

#define KB (1024)
#define MB (1024 * KB)
#define US (1)
#define MS (1000 * US)
#define S  (1000 * MS)

/* number of data bytes printed per verbose-dump line */
#define DUMP_BYTES_PER_LINE   32

/* flash identification probe frame layout */
#define PROBE_PREAMBLE_LEN    6
#define PROBE_CMD_LEN         6
#define PROBE_PADDING_LEN    18
#define PROBE_TRAILER_LEN     2

typedef struct {
	uint8_t preamble[PROBE_PREAMBLE_LEN];	/* bus warm-up, all idle bits */
	uint8_t command[PROBE_CMD_LEN];		/* flash read-id opcode field  */
	uint8_t padding[PROBE_PADDING_LEN];	/* trailing idle bits          */
	uint8_t trailer[PROBE_TRAILER_LEN];	/* frame terminator            */
} flash_probe_frame_t;

/*
 * Default frame used when no explicit input is given: it probes the SPI
 * flash on the bus by clocking out a read-identification command while the
 * device returns its identification bytes on the MISO line.
 */
static const flash_probe_frame_t g_probe_frame = {
	.preamble = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
	.command  = { 0x40, 0x00, 0x00, 0x00, 0x00, 0x95 },
	.padding  = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
		      0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
		      0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
	.trailer  = { 0xF0, 0x0D },
};

typedef struct {
	int         bus_port;	/* SPI controller port number          */
	uint32_t    spi_mode;	/* accumulated SPI mode flags          */
	uint8_t     word_bits;	/* bits per transfer word              */
	uint32_t    clock_hz;	/* bus clock frequency                 */
	int         be_verbose;	/* print raw data frames when nonzero  */
	int         block_len;	/* bytes per bulk round, 0 = unused    */
	int         round_count;	/* number of bulk rounds               */
	const char *inline_data;	/* one-shot frame supplied with -p     */
} spi_test_plan_t;

static spi_test_plan_t g_test;

typedef struct {
	char  letter;		/* short option character */
	int   with_value;	/* nonzero: option consumes an argument */
} option_spec_t;

static const option_spec_t g_option_table[] = {
	{ 'D', 1 }, { 's', 1 }, { 'b', 1 },
	{ 'l', 0 }, { 'H', 0 }, { 'O', 0 }, { 'L', 0 }, { 'C', 0 },
	{ '3', 0 }, { 'N', 0 }, { 'R', 0 },
	{ '2', 0 }, { '4', 0 },
	{ 'v', 0 },
	{ 'p', 1 },
	{ 'S', 1 }, { 'I', 1 },
	{ 0, 0 },
};

static void apply_option(const option_spec_t *spec, const char *value)
{
	switch (spec->letter) {
	case 'D':
		g_test.bus_port = atoi(value);
		break;
	case 's':
		g_test.clock_hz = (uint32_t)atoi(value);
		break;
	case 'b':
		g_test.word_bits = (uint8_t)atoi(value);
		break;
	case 'l':
		g_test.spi_mode |= SPI_LOOP;
		break;
	case 'H':
		g_test.spi_mode |= SPI_CPHA;
		break;
	case 'O':
		g_test.spi_mode |= SPI_CPOL;
		break;
	case 'L':
		g_test.spi_mode |= SPI_LSB_FIRST;
		break;
	case 'C':
		g_test.spi_mode |= SPI_CS_HIGH;
		break;
	case '3':
		g_test.spi_mode |= SPI_3WIRE;
		break;
	case 'N':
		g_test.spi_mode |= SPI_NO_CS;
		break;
	case 'R':
		g_test.spi_mode |= SPI_READY;
		break;
	case '2':
		g_test.spi_mode |= SPI_TX_DUAL;
		break;
	case '4':
		g_test.spi_mode |= SPI_TX_QUAD;
		break;
	case 'v':
		g_test.be_verbose = 1;
		break;
	case 'p':
		g_test.inline_data = value;
		break;
	case 'S':
		g_test.block_len = atoi(value);
		break;
	case 'I':
		g_test.round_count = atoi(value);
		break;
	default:
		break;
	}
}

static int parse_options(int argc, char *argv[])
{
	int idx = 1;

	while (idx < argc) {
		const char *arg = argv[idx];
		const char *p;

		if (arg[0] != '-' || arg[1] == '\0') {
			printf("unexpected argument: %s\n", arg);
			return -1;
		}

		p = arg + 1;
		while (*p) {
			const option_spec_t *spec = NULL;
			const option_spec_t *it;

			for (it = g_option_table; it->letter; it++) {
				if (it->letter == *p) {
					spec = it;
					break;
				}
			}
			if (!spec) {
				printf("unknown option: -%c\n", *p);
				return -1;
			}

			if (spec->with_value) {
				const char *value;

				if (*(p + 1))
					value = p + 1;		/* attached: -s1000 */
				else if (idx + 1 < argc)
					value = argv[++idx];	/* separate: -s 1000 */
				else {
					printf("option '-%c' needs a value\n", *p);
					return -1;
				}
				apply_option(spec, value);
				break;
			}

			apply_option(spec, NULL);
			p++;				/* grouped flag: -vl */
		}

		idx++;
	}

	if (g_test.spi_mode & SPI_LOOP) {
		if (g_test.spi_mode & SPI_TX_DUAL)
			g_test.spi_mode |= SPI_RX_DUAL;
		if (g_test.spi_mode & SPI_TX_QUAD)
			g_test.spi_mode |= SPI_RX_QUAD;
	}

	return 0;
}

static void dump_data_lines(const uint8_t *data, size_t length, const char *tag)
{
	char   row[256];
	size_t offset = 0;

	while (offset < length) {
		size_t col, count;
		char  *cursor = row;

		count = length - offset;
		if (count > DUMP_BYTES_PER_LINE)
			count = DUMP_BYTES_PER_LINE;

		cursor += sprintf(cursor, "%s | ", tag);
		for (col = 0; col < DUMP_BYTES_PER_LINE; col++) {
			if (col < count)
				cursor += sprintf(cursor, "%02X ", data[offset + col]);
			else
				cursor += sprintf(cursor, "__ ");
		}
		cursor += sprintf(cursor, "|");
		for (col = 0; col < count; col++) {
			uint8_t byte = data[offset + col];
			cursor += sprintf(cursor, "%c",
					(byte >= 0x20 && byte <= 0x7E) ? (char)byte : '.');
		}
		cursor += sprintf(cursor, "|");
		printf("%s\n", row);

		offset += count;
	}
}

static int hex_value(char c)
{
	if (c >= '0' && c <= '9')
		return c - '0';
	if (c >= 'a' && c <= 'f')
		return c - 'a' + 10;
	if (c >= 'A' && c <= 'F')
		return c - 'A' + 10;
	return -1;
}

/*
 * Expand "\xNN" escape sequences inside a command line string into raw
 * bytes; plain characters are copied as-is.  Returns the number of bytes
 * written, or a negative value when an escape sequence is malformed.
 */
static int expand_escaped_bytes(char *dst, const char *src)
{
	int written = 0;

	while (*src) {
		if (src[0] == '\\' && src[1] == 'x') {
			int hi = hex_value(src[2]);
			int lo = (hi < 0) ? -1 : hex_value(src[3]);

			if (hi < 0 || lo < 0) {
				printf("bad escape sequence in data string\n");
				return -1;
			}
			*dst++ = (char)((hi << 4) | lo);
			src += 4;
		} else {
			*dst++ = *src++;
		}
		written++;
	}

	return written;
}

static unsigned long send_frame(int port, const uint8_t *tx, uint8_t *rx, size_t length)
{
	hal_spi_master_status_t   rc;
	hal_spi_master_transfer_t xfer;
	struct timeval            start, stop;
	unsigned long             elapsed;

	memset(&xfer, 0, sizeof(xfer));
	xfer.tx_buf        = tx;
	xfer.tx_len        = length;
	xfer.rx_buf        = rx;
	xfer.rx_len        = length;
	xfer.tx_single_len = length;
	xfer.bits_per_word = g_test.word_bits;
	xfer.tx_nbits      = 1;
	xfer.rx_nbits      = 1;

	if (g_test.spi_mode & SPI_TX_QUAD)
		xfer.tx_nbits = 4;
	else if (g_test.spi_mode & SPI_TX_DUAL)
		xfer.tx_nbits = 2;
	else if (g_test.spi_mode & SPI_RX_QUAD)
		xfer.rx_nbits = 4;
	else if (g_test.spi_mode & SPI_RX_DUAL)
		xfer.rx_nbits = 2;

	if (!(g_test.spi_mode & SPI_LOOP)) {
		if (g_test.spi_mode & (SPI_TX_QUAD | SPI_TX_DUAL))
			xfer.rx_buf = 0;
		else if (g_test.spi_mode & (SPI_RX_QUAD | SPI_RX_DUAL))
			xfer.tx_buf = 0;
		else if (g_test.spi_mode & SPI_3WIRE)
			xfer.rx_buf = 0;
	}

	if (xfer.tx_nbits > 1 || xfer.rx_nbits > 1)
		xfer.tx_single_len = 0;

	gettimeofday(&start, NULL);
	rc = hal_spi_xfer(port, &xfer, 1);
	gettimeofday(&stop, NULL);

	if (rc < 0) {
		printf("spi transfer failed (rc=%d)\n", (int)rc);
		return 0;
	}

	elapsed = (unsigned long)((stop.tv_sec - start.tv_sec) * 1000000L +
				  (stop.tv_usec - start.tv_usec));

	if (g_test.be_verbose) {
		dump_data_lines(tx, length, "TX");
		dump_data_lines(rx, length, "RX");
	}

	if (memcmp(tx, rx, length))
		hal_log_info("rx frame differs from tx frame");

	return elapsed;
}

static void send_inline_data(int port, const char *text)
{
	size_t   capacity = strlen(text);
	uint8_t *tx;
	uint8_t *rx;
	int      count;

	tx = hal_malloc(capacity);
	if (!tx) {
		printf("cannot allocate send buffer\n");
		return;
	}

	rx = hal_malloc(capacity);
	if (!rx) {
		printf("cannot allocate receive buffer\n");
		hal_free(tx);
		return;
	}

	count = expand_escaped_bytes((char *)tx, text);
	if (count < 0) {
		hal_free(rx);
		hal_free(tx);
		return;
	}

	send_frame(port, tx, rx, (size_t)count);

	hal_free(rx);
	hal_free(tx);
}

static unsigned long run_bulk_round(int port, int block_len)
{
	uint8_t *tx;
	uint8_t *rx;
	int      idx;
	unsigned long elapsed;

	tx = hal_malloc(block_len);
	if (!tx) {
		printf("cannot allocate send buffer\n");
		return 0;
	}

	rx = hal_malloc(block_len);
	if (!rx) {
		printf("cannot allocate receive buffer\n");
		hal_free(tx);
		return 0;
	}

	srand(time(NULL));
	for (idx = 0; idx < block_len; idx++) {
#ifdef CONFIG_ARCH_DSP
		tx[idx] = (uint8_t)rand();
#else
		tx[idx] = (uint8_t)random();
#endif
	}

	elapsed = send_frame(port, tx, rx, block_len);

	if ((g_test.spi_mode & SPI_LOOP) && memcmp(tx, rx, block_len)) {
		printf("loopback data mismatch\n");
		dump_data_lines(tx, block_len, "TX");
		dump_data_lines(rx, block_len, "RX");
		exit(1);
	}

	hal_free(rx);
	hal_free(tx);

	return elapsed;
}

static void report_performance(unsigned long total_bytes, unsigned long total_usec,
			       int rounds)
{
	double seconds = total_usec / 1000000.0;
	double megs    = total_bytes / 1048576.0;

	printf("total size   : ");
	if (total_bytes >= MB)
		printf("%.2lf MB\n", megs);
	else if (total_bytes >= KB)
		printf("%.2lf KB\n", total_bytes / 1024.0);
	else
		printf("%lu B\n", total_bytes);

	printf("total time   : ");
	if (total_usec >= S)
		printf("%.2lf s\n", seconds);
	else if (total_usec >= MS)
		printf("%.2lf ms\n", total_usec / 1000.0);
	else
		printf("%.2lf us\n", (double)total_usec);

	printf("average rate : %.2lf MB/s\n",
	       (seconds > 0.0) ? (megs / seconds) : 0.0);
	printf("average time : %.2lf us\n",
	       (rounds > 0) ? ((double)total_usec / rounds) : 0.0);
}

static void show_usage(void)
{
	printf("usage: hal_spidev_test [options]\n\n");
	puts("options:");
	puts("  -D <port>   SPI controller port number (default 1)");
	puts("  -s <hz>     bus clock frequency in Hz (default 5000000)");
	puts("  -b <bits>   bits per transfer word (default 8)");
	puts("  -l          loopback test");
	puts("  -H          clock phase = 1 (mode CPHA)");
	puts("  -O          clock polarity = 1 (mode CPOL)");
	puts("  -L          transfer least significant bit first");
	puts("  -C          chip-select active high");
	puts("  -3          share the SI/SO lines");
	puts("  -N          operate without a chip-select line");
	puts("  -R          rely on the slave ready/pause signal");
	puts("  -2          run the bus in 2-line (dual) mode");
	puts("  -4          run the bus in 4-line (quad) mode");
	puts("  -v          print the raw data frames");
	puts("  -p <str>    send one frame; '\\xNN' escapes a byte");
	puts("  -S <bytes>  bytes per bulk-transfer round");
	puts("  -I <count>  number of bulk-transfer rounds");
}

static int cmd_spidev_test(int argc, char **argv)
{
	hal_spi_master_config_t cfg;
	unsigned long total_bytes = 0;
	unsigned long total_usec  = 0;
	int rounds;
	int i;

	g_test.bus_port    = 1;
	g_test.spi_mode    = 0;
	g_test.word_bits   = 8;
	g_test.clock_hz    = 5000000;
	g_test.be_verbose  = 0;
	g_test.block_len   = 0;
	g_test.round_count = 0;
	g_test.inline_data = NULL;

	if (parse_options(argc, argv) < 0) {
		show_usage();
		return -1;
	}

	memset(&cfg, 0, sizeof(cfg));
	cfg.bus_mode        = (g_test.spi_mode & SPI_3WIRE) ?
			      HAL_SPI_BUS_BIT : HAL_SPI_BUS_MASTER;
	cfg.cs_mode         = HAL_SPI_CS_AUTO;
	cfg.bus_sample_mode = HAL_SPI_SAMP_MODE_AUTO;
	cfg.clock_frequency = g_test.clock_hz;
	cfg.chipselect      = 0;
	cfg.mode            = g_test.spi_mode;
	cfg.sip             = 0;

	if (hal_spi_init(g_test.bus_port, &cfg) < 0) {
		hal_log_err("spi port %d init failed", g_test.bus_port);
		return -1;
	}

	hal_log_info("spi mode: 0x%x", g_test.spi_mode);
	hal_log_info("bits per word: %u", (unsigned)g_test.word_bits);
	hal_log_info("max speed: %u Hz (%u kHz)",
		     g_test.clock_hz, g_test.clock_hz / 1000);

	if (g_test.inline_data) {
		send_inline_data(g_test.bus_port, g_test.inline_data);
	} else if (g_test.block_len) {
		rounds = g_test.round_count;
		if (rounds < 1)
			rounds = 1;

		for (i = 0; i < rounds; i++) {
			total_usec += run_bulk_round(g_test.bus_port, g_test.block_len);
			total_bytes += (unsigned long)g_test.block_len;
		}

		report_performance(total_bytes, total_usec, rounds);
	} else {
		uint8_t rx[sizeof(g_probe_frame)];

		memset(rx, 0, sizeof(rx));
		send_frame(g_test.bus_port, (const uint8_t *)&g_probe_frame,
			   rx, sizeof(g_probe_frame));
	}

	hal_spi_deinit(g_test.bus_port);

	return 0;
}

FINSH_FUNCTION_EXPORT_CMD(cmd_spidev_test, hal_spidev_test, spidev hal APIs tests)
