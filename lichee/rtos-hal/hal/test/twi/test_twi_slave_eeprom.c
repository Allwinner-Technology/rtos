/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>

#include <hal_log.h>
#include <hal_cmd.h>
#include <sunxi_hal_twi.h>

/* Payload size of the emulated EEPROM, and how many offset bytes select it. */
#define TWI_EEPROM_SIZE          256
#define TWI_EEPROM_OFFSET_BYTES  1

struct twi_slave_eeprom {
	uint16_t pos;		/* current byte offset inside the payload */
	uint8_t offset_pending;	/* offset bytes still expected this transaction */
	uint8_t wrap_mask;	/* keeps pos inside the payload */
	uint8_t payload[TWI_EEPROM_SIZE];
	hal_spinlock_t lock;
};

static struct twi_slave_eeprom twi_slave_eeprom[TWI_MASTER_MAX];

/* Store one data byte at the current location and move past it. */
static void twi_eeprom_store(struct twi_slave_eeprom *eeprom, uint8_t byte)
{
	hal_spin_lock(&eeprom->lock);
	eeprom->payload[eeprom->pos & eeprom->wrap_mask] = byte;
	eeprom->pos++;
	hal_spin_unlock(&eeprom->lock);
}

/* Return the byte at the current location without advancing the offset. */
static uint8_t twi_eeprom_fetch(struct twi_slave_eeprom *eeprom)
{
	uint8_t byte;

	hal_spin_lock(&eeprom->lock);
	byte = eeprom->payload[eeprom->pos & eeprom->wrap_mask];
	hal_spin_unlock(&eeprom->lock);

	return byte;
}

/* Fold the next offset byte into the location, most-significant byte first. */
static void twi_eeprom_accept_offset(struct twi_slave_eeprom *eeprom, uint8_t byte)
{
	if (eeprom->offset_pending == TWI_EEPROM_OFFSET_BYTES)
		eeprom->pos = 0;	/* first offset byte starts a fresh location */
	eeprom->pos = (eeprom->pos << 8) | byte;
	eeprom->offset_pending--;
}

static int twi_slave_eeprom_cb(uint8_t port, enum i2c_slave_event event, uint8_t *val)
{
	struct twi_slave_eeprom *eeprom = &twi_slave_eeprom[port];

	switch (event) {
	case I2C_SLAVE_WRITE_REQUESTED:
		/* A write transaction is starting: the master will first send the
		 * offset byte(s) that select the storage location. */
		eeprom->offset_pending = TWI_EEPROM_OFFSET_BYTES;
		break;

	case I2C_SLAVE_WRITE_RECEIVED:
		if (eeprom->offset_pending)
			twi_eeprom_accept_offset(eeprom, *val);
		else
			twi_eeprom_store(eeprom, *val);
		break;

	case I2C_SLAVE_READ_REQUESTED:
		/* Hand out the byte at the current location without advancing: the
		 * master may NACK it (aborting the read), and only a byte that is
		 * actually consumed should move the read pointer. */
		*val = twi_eeprom_fetch(eeprom);
		break;

	case I2C_SLAVE_READ_PROCESSED:
		/* The previous byte was ACKed, so the next read serves the next
		 * location; its value must be provided here because the HAL puts
		 * *val on the bus immediately after this callback returns. */
		eeprom->pos++;
		*val = twi_eeprom_fetch(eeprom);
		break;

	case I2C_SLAVE_STOP:
		eeprom->offset_pending = 0;
		break;

	default:
		break;
	}

	return 0;
}

static void twi_slave_dump_data(uint8_t *buf, uint32_t offset, uint32_t len)
{
	int col = 16;
	int line = len / col;
	int last = len % col;
	int i, j;
	uint8_t *buffer = buf + offset;

	for (i = 0; i < line; i++) {
		printf("%08X: ", i + offset);
		for (j = 0; j < col; j++) {
			printf("%02x ", buffer[col * i + j]);
		}
		printf("\n");
	}

	printf("%08X: ", col * line + offset);
	for (j = 0; j < last; j++) {
		printf("%02x ", buffer[col * line + j]);
	}
	printf("\n");
}

static int twi_slave_driver_probe(int port, uint32_t freq, uint16_t addr, uint8_t ten_bit_en)
{
	struct twi_slave_eeprom *eeprom = &twi_slave_eeprom[port];

	hal_twi_init(port);
	hal_twi_reg_slave(port, addr, ten_bit_en, freq, twi_slave_eeprom_cb);

	eeprom->pos = 0;
	eeprom->offset_pending = 0;
	eeprom->wrap_mask = sizeof(eeprom->payload) - 1;
	memset(eeprom->payload, 0, sizeof(eeprom->payload));
	hal_spin_lock_init(&eeprom->lock);

	return 0;
}

static int twi_slave_driver_remove(int port)
{
	struct twi_slave_eeprom *eeprom = &twi_slave_eeprom[port];

	hal_spin_lock_deinit(&eeprom->lock);
	hal_twi_unreg_slave(port);
	hal_twi_uninit(port);

	return 0;
}

static int twi_slave_driver_dump(int port, int addr, int size)
{
	struct twi_slave_eeprom *eeprom = &twi_slave_eeprom[port];

	if (addr < 0 || size < 0 ||
	    (uint32_t)addr > sizeof(eeprom->payload) ||
	    (uint32_t)addr + (uint32_t)size > sizeof(eeprom->payload)) {
		hal_log_err("dump addr/size out of bounds");
		return -1;
	}

	twi_slave_dump_data(eeprom->payload, addr, size);

	return 0;
}

static void print_usage(const char *name)
{
	hal_log_info("Usage:");
	hal_log_info("\t%s probe <port> <freq> <addr> <ten_bit_en>", name);
	hal_log_info("\t%s remove <port>", name);
	hal_log_info("\t%s reset <port>", name);
	hal_log_info("\t%s dump <port> <reg> <size>", name);
}

static int cmd_twi_slave_driver(int argc, const char **argv)
{
	int port;
	uint8_t ten_bit_en;
	uint16_t addr;
	uint32_t freq;
	int reg, size;

	if (argc < 3) {
		print_usage(argv[0]);
		return -1;
	}

	port = strtol(argv[2], NULL, 0);
	if (port >= TWI_MASTER_MAX) {
		hal_log_err("twi port %d not exist", port);
		return -1;
	}

	if (!strcmp(argv[1], "probe")) {
		freq = strtoul(argv[3], NULL, 0);
		addr = strtoul(argv[4], NULL, 16);
		ten_bit_en = strtoul(argv[5], NULL, 0);
		twi_slave_driver_probe(port, freq, addr, ten_bit_en);
	}
	else if (!strcmp(argv[1], "remove")) {
		twi_slave_driver_remove(port);
	}
	else if (!strcmp(argv[1], "reset")) {
		hal_twi_slave_reset(port);
	}
	else if (!strcmp(argv[1], "dump")) {
		reg = strtol(argv[3], NULL, 16);
		size = strtol(argv[4], NULL, 0);
		twi_slave_driver_dump(port, reg, size);
	}
	else
		print_usage(argv[0]);

	return 0;
}

FINSH_FUNCTION_EXPORT_CMD(cmd_twi_slave_driver, hal_twi_slave_driver, twi hal slave driver test)
