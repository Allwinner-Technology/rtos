/*
 * Copyright (c) 2019-2025 Allwinner Technology Co., Ltd. ALL rights reserved.
 *
 * Allwinner is a trademark of Allwinner Technology Co.,Ltd., registered in
 * the the People's Republic of China and other countries.
 * All Allwinner Technology Co.,Ltd. trademarks are used with permission.
 *
 * DISCLAIMER
 * THIRD PARTY LICENCES MAY BE REQUIRED TO IMPLEMENT THE SOLUTION/PRODUCT.
 * IF YOU NEED TO INTEGRATE THIRD PARTY'S TECHNOLOGY (SONY, DTS, DOLBY, AVS OR MPEGLA, ETC.)
 * IN ALLWINNERS'SDK OR PRODUCTS, YOU SHALL BE SOLELY RESPONSIBLE TO OBTAIN
 * ALL APPROPRIATELY REQUIRED THIRD PARTY LICENCES.
 * ALLWINNER SHALL HAVE NO WARRANTY, INDEMNITY OR OTHER OBLIGATIONS WITH RESPECT TO MATTERS
 * COVERED UNDER ANY REQUIRED THIRD PARTY LICENSE.
 * YOU ARE SOLELY RESPONSIBLE FOR YOUR USAGE OF THIRD PARTY'S TECHNOLOGY.
 *
 * THIS SOFTWARE IS PROVIDED BY ALLWINNER "AS IS" AND TO THE MAXIMUM EXTENT
 * PERMITTED BY LAW, ALLWINNER EXPRESSLY DISCLAIMS ALL WARRANTIES OF ANY KIND,
 * WHETHER EXPRESS, IMPLIED OR STATUTORY, INCLUDING WITHOUT LIMITATION REGARDING
 * THE TITLE, NON-INFRINGEMENT, ACCURACY, CONDITION, COMPLETENESS, PERFORMANCE
 * OR MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
 * IN NO EVENT SHALL ALLWINNER BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT
 * NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS, OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT,
 * STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED
 * OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/*
 * standby_uart.c
 *
 * Minimal UART TX driver for the V821 standby firmware (standby.bin).
 *
 * Design notes (important for the standby context):
 *
 * 1. Never block forever.
 *    standby_main.c is the last C code before the CPU sleeps and the first
 *    C code after it wakes up. If the UART clock is off / not yet restored,
 *    an endless `while (!(LSR & THRE))` loop would hang the suspend/resume
 *    forever. Every wait in this driver is bounded by STANDBY_UART_RETRY_CNT
 *    and simply gives up if the FIFO never drains. A lost debug line is much
 *    better than a bricked power cycle.
 *
 * 2. The UART clock is APB_SPC (UART_SCLK == CLK_APB_SPC).
 *    During standby the platform switches APB_SPC:
 *       - normal run / after resume_clock() : PERI_PLL 192MHz
 *       - after suspend_clock(), until resume_clock() : HOSC 24/40MHz
 *    Because the baud divisor depends on this clock, standby_uart_reconfig()
 *    re-derives the actual APB_SPC frequency from the CCU register and
 *    re-programs DLL/DLH. It is invoked at every clock boundary.
 *
 * 3. Power domain.
 *    The console UART block (e.g. UART2 @ 0x42500800; base follows
 *    standby_head_t->uart_cfg) lives in the APP power domain, which is
 *    requested off by suspend_power() (HAL_PWRCTRL_StopAppPwrReq). Debug
 *    prints are therefore placed only where the APP domain is known to be
 *    powered: at standby_main() entry, after suspend_clock() (last stage
 *    before power-off), right after cpu_suspend() returns (the hardware
 *    wakeup sequence has already restored power), after resume_power() and
 *    after resume_clock(). standby_uart_reconfig() also re-asserts the bus
 *    gate/reset bits (idempotent) so the UART works even if the domain
 *    dropped its state during sleep.
 *
 * 4. No libc / printf.
 *    The standby firmware is built bare-metal (nano.specs) and defines
 *    printf() away, so this driver carries its own tiny printf.
 *
 * Reference: V861 baremetal standby UART
 * (rtos/lichee/baremetal/drivers/standby/src/uart/standby_uart/standby_uart_v2.c)
 * adapted to the V821 (sun300iw1p1) register map.
 */

#include <stdarg.h>

#include <hal_ccu.h>
#include "standby_uart.h"

/* ---------------------------------------------------------------------- */
/* GPIO (PC04/PC05, mux 4, pull up) - self contained, no gpio.h dependency */
/* ---------------------------------------------------------------------- */

#define STANDBY_UART_GPIO_BASE      (0x42000000U)
#define STANDBY_UART_R_PIO_BASE     (0x42000540U)

#define STANDBY_UART_TX_PIN   (STANDBY_UART_TX_GPIO_BANK * 32 + STANDBY_UART_TX_GPIO_NUM)
#define STANDBY_UART_RX_PIN   (STANDBY_UART_RX_GPIO_BANK * 32 + STANDBY_UART_RX_GPIO_NUM)

/* ---------------------------------------------------------------------- */
/* Runtime config                                                         */
/* ---------------------------------------------------------------------- */
/*
 * Derived from standby_head_t->uart_cfg (parsed from sys_config.fex by the
 * main image) through standby_uart_set_cfg(). Initialized to the compile-time
 * fallback macros above so a missing/failed fex parse keeps old behavior.
 * Lives in the standby firmware's own data, which survives across standby.
 */
static uint32_t s_uart_base      = STANDBY_UART_BASE;
static uint32_t s_uart_tx_pin    = STANDBY_UART_TX_PIN;
static uint32_t s_uart_rx_pin    = STANDBY_UART_RX_PIN;
static uint32_t s_uart_gpio_mux  = STANDBY_UART_GPIO_MUX;
static uint32_t s_uart_gpio_pull = 1;               /* fex <4><1> pull-up */
static uint32_t s_uart_gate_reg  = STANDBY_UART_GATE_REG;
static uint32_t s_uart_gate_bit  = STANDBY_UART_GATE_BIT;
static uint32_t s_uart_rst_reg   = STANDBY_UART_RST_REG;
static uint32_t s_uart_rst_bit   = STANDBY_UART_RST_BIT;
static uint32_t s_uart_baud      = STANDBY_UART_BAUD;

/*
 * struct sunxi_gpio layout used to locate the pull registers:
 *   cfg[4] @ 0x00 (16B), dat @ 0x10 (4B), drv[4] @ 0x14 (16B), pull[3] @ 0x24
 *   one bank = 0x30 bytes
 */
#define STANDBY_UART_GPIO_PULL_OFF  (0x24U)

static void standby_uart_gpio_base(uint32_t pin, uint32_t *base, uint32_t *bank)
{
	uint32_t b = pin >> 5;

	if (b >= 11) {
		*base = STANDBY_UART_R_PIO_BASE;
		*bank = b - 11;
	} else {
		*base = STANDBY_UART_GPIO_BASE;
		*bank = b;
	}
}

static void standby_uart_gpio_set_cfgpin(uint32_t pin, uint32_t mux)
{
	uint32_t base, bank;
	uint32_t index = (pin & 0x1f) >> 3;
	uint32_t offset = ((pin & 0x1f) & 0x7) << 2;
	uint32_t addr;

	standby_uart_gpio_base(pin, &base, &bank);
	addr = base + bank * 0x30 + index * 4;
	HAL_CLR_SET_BITS(addr, 0xf << offset, (mux & 0xf) << offset);
}

static void standby_uart_gpio_set_pull(uint32_t pin, uint32_t pull)
{
	uint32_t base, bank;
	uint32_t index = (pin & 0x1f) >> 4;
	uint32_t offset = ((pin & 0x1f) & 0xf) << 1;
	uint32_t addr;

	standby_uart_gpio_base(pin, &base, &bank);
	addr = base + bank * 0x30 + STANDBY_UART_GPIO_PULL_OFF + index * 4;
	HAL_CLR_SET_BITS(addr, 0x3 << offset, (pull & 0x3) << offset);
}

static void standby_uart_gpio_init(void)
{
	standby_uart_gpio_set_cfgpin(s_uart_tx_pin, s_uart_gpio_mux);
	standby_uart_gpio_set_cfgpin(s_uart_rx_pin, s_uart_gpio_mux);
	/* match sys_config.fex <4><1>: pull-up on both pins */
	standby_uart_gpio_set_pull(s_uart_tx_pin, s_uart_gpio_pull);
	standby_uart_gpio_set_pull(s_uart_rx_pin, s_uart_gpio_pull);
}

/* ---------------------------------------------------------------------- */
/* APB_SPC clock detection                                                */
/* ---------------------------------------------------------------------- */

/*
 * APB_SPC mux (APB_SPC_CLK_REG bits[25:24]):
 *   0 = HOSC (24/40MHz), 1 = reserved, 2 = RC_LF (~32kHz), 3 = PERI_PLL 192MHz
 * divider bits[4:0] (stored value = div - 1)
 */
static uint32_t standby_uart_get_apb_spc_freq(void)
{
	uint32_t reg = HAL_REG_32BIT(CCU_AON + APB_SPC_CLK_REG);
	uint32_t sel = (reg >> 24) & 0x3;
	uint32_t div = (reg & 0x1f) + 1;

	if (sel == 3) {
		return STANDBY_UART_APB_SPC_192M / div;
	} else if (sel == 0) {
		return HAL_CCU_GetHoscFreq() / div;
	} else if (sel == 2) {
		return 32000 / div; /* rc lf ~32kHz, not really usable for uart */
	}
	return 0;
}

/* ---------------------------------------------------------------------- */
/* UART low level                                                         */
/* ---------------------------------------------------------------------- */

static void standby_uart_putc_raw(char c)
{
	uint32_t i;

	for (i = 0; i < STANDBY_UART_RETRY_CNT; i++) {
		if (HAL_REG_32BIT(s_uart_base + STANDBY_UART_LSR) & STANDBY_UART_LSR_THRE) {
			HAL_REG_32BIT(s_uart_base + STANDBY_UART_THR) = c;
			return;
		}
	}
	/* FIFO never drained (clock off / domain off / bad config): give up. */
}

int standby_uart_putc(char c)
{
	if (c == '\n') {
		standby_uart_putc_raw('\r');
	}
	standby_uart_putc_raw(c);
	return 0;
}

int standby_uart_puts(const char *s)
{
	if (s == NULL) {
		return -1;
	}
	while (*s) {
		standby_uart_putc(*s++);
	}
	return 0;
}

void standby_uart_flush(void)
{
	uint32_t i;

	for (i = 0; i < STANDBY_UART_RETRY_CNT; i++) {
		if (HAL_REG_32BIT(s_uart_base + STANDBY_UART_LSR) & STANDBY_UART_LSR_TEMT) {
			break;
		}
	}
}

/* ---------------------------------------------------------------------- */
/* Init / reconfig                                                        */
/* ---------------------------------------------------------------------- */

void standby_uart_reconfig(void)
{
	uint32_t freq;
	uint32_t div;
	uint32_t lcr;
	uint32_t halt;
	uint32_t i;

	/* bus clock gate on + reset de-asserted (idempotent) */
	HAL_SET_BITS(s_uart_rst_reg, 1 << s_uart_rst_bit);
	HAL_SET_BITS(s_uart_gate_reg, 1 << s_uart_gate_bit);

	/* re-program GPIO mux/pull (needed if the domain lost state) */
	standby_uart_gpio_init();

	/* derive current APB_SPC frequency and re-compute the divisor */
	freq = standby_uart_get_apb_spc_freq();
	if (freq == 0) {
		freq = STANDBY_UART_APB_SPC_192M; /* fallback */
	}
	div = (freq + 8 * s_uart_baud) / (16 * s_uart_baud);
	if (div == 0) {
		div = 1;
	}

	/* halt TX and enter "force config" mode */
	halt = HAL_REG_32BIT(s_uart_base + STANDBY_UART_HALT) | STANDBY_UART_HALT_FORCECFG;
	HAL_REG_32BIT(s_uart_base + STANDBY_UART_HALT) = halt;

	/* program the divisor (DLAB on / off) */
	lcr = HAL_REG_32BIT(s_uart_base + STANDBY_UART_LCR);
	HAL_REG_32BIT(s_uart_base + STANDBY_UART_LCR) = lcr | STANDBY_UART_LCR_DLAB;
	HAL_REG_32BIT(s_uart_base + STANDBY_UART_DLL) = div & 0xff;
	HAL_REG_32BIT(s_uart_base + STANDBY_UART_DLH) = (div >> 8) & 0xff;
	HAL_REG_32BIT(s_uart_base + STANDBY_UART_LCR) = lcr & ~STANDBY_UART_LCR_DLAB;

	/* 8 data bits, no parity, 1 stop bit (8N1) */
	HAL_REG_32BIT(s_uart_base + STANDBY_UART_LCR) = 0x03;

	/* latch the new LCR/DLL/DLH values and wait (bounded) for the update */
	halt = HAL_REG_32BIT(s_uart_base + STANDBY_UART_HALT) | STANDBY_UART_HALT_LCRUP;
	HAL_REG_32BIT(s_uart_base + STANDBY_UART_HALT) = halt;
	for (i = 0; i < STANDBY_UART_RETRY_CNT; i++) {
		if (!(HAL_REG_32BIT(s_uart_base + STANDBY_UART_HALT) & STANDBY_UART_HALT_LCRUP)) {
			break;
		}
	}

	/* enable FIFO and clear TX/RX FIFO */
	HAL_REG_32BIT(s_uart_base + STANDBY_UART_FCR) = 0x07;
}

void standby_uart_set_cfg(const standby_uart_cfg_t *cfg)
{
	/* NULL or invalid cfg (fex parse failed / console UART disabled):
	 * keep the compile-time fallback defaults. */
	if (cfg == NULL || !cfg->valid)
		return;

	/* 16550 base: SUNXI_UART0_BASE + port * 0x400 */
	s_uart_base = STANDBY_UART_BASE_ADDR + cfg->port * STANDBY_UART_BASE_STEP;

	/* GPIO pin index = bank * 32 + num (bank already 0-based) */
	s_uart_tx_pin = cfg->tx_bank * 32 + cfg->tx_num;
	s_uart_rx_pin = cfg->rx_bank * 32 + cfg->rx_num;

	s_uart_gpio_mux  = cfg->mux;
	s_uart_gpio_pull = cfg->pull;

	/* CCU_APP bus gate/reset bit for this UART: 15 + port */
	s_uart_gate_reg  = STANDBY_UART_CCU_APP_GATE0;
	s_uart_gate_bit  = STANDBY_UART_CCU_GATE_BASE + cfg->port;
	s_uart_rst_reg   = STANDBY_UART_CCU_APP_RST0;
	s_uart_rst_bit   = STANDBY_UART_CCU_GATE_BASE + cfg->port;

	s_uart_baud = cfg->baud;
}

void standby_uart_init(void)
{
	/*
	 * Apply the console UART parsed from sys_config.fex by the main image
	 * (standby_head_t->uart_cfg). Falls back to compile-time defaults when
	 * the parse failed or the console UART is disabled.
	 * get_standby_head() is only defined inside the standby firmware
	 * (firmware/head.c); the main image compiles this file too but never
	 * runs it, so the call is compiled out there via STANDBY_FIRMWARE.
	 */
#ifdef STANDBY_FIRMWARE
	standby_uart_set_cfg(&get_standby_head()->uart_cfg);
#endif
	standby_uart_reconfig();
}

/* ---------------------------------------------------------------------- */
/* Minimal printf                                                         */
/* ---------------------------------------------------------------------- */

static void standby_uart_put_uint(uint32_t val, uint32_t base, int width, char pad, int upper)
{
	char buf[16];
	int i = 0;
	int w;

	do {
		uint32_t d = val % base;
		buf[i++] = (d < 10) ? (char)('0' + d) :
		                   (char)((upper ? 'A' : 'a') + (d - 10));
		val /= base;
	} while (val);

	w = (i < width) ? (width - i) : 0;
	while (w--) {
		standby_uart_putc(pad);
	}
	while (i--) {
		standby_uart_putc(buf[i]);
	}
}

static void standby_uart_put_int(int32_t val)
{
	if (val < 0) {
		standby_uart_putc('-');
		val = -val;
	}
	standby_uart_put_uint((uint32_t)val, 10, 0, ' ', 0);
}

static void standby_uart_vprintf(const char *fmt, va_list ap)
{
	while (*fmt) {
		int width = 0;
		char pad = ' ';

		if (*fmt != '%') {
			standby_uart_putc(*fmt++);
			continue;
		}
		fmt++;

		if (*fmt == '0') {
			pad = '0';
			fmt++;
		}
		while (*fmt >= '0' && *fmt <= '9') {
			width = width * 10 + (*fmt - '0');
			fmt++;
		}

		switch (*fmt) {
		case 'c':
			standby_uart_putc((char)va_arg(ap, int));
			break;
		case 's':
		{
			const char *s = va_arg(ap, const char *);
			if (s == NULL) {
				s = "(null)";
			}
			while (*s) {
				standby_uart_putc(*s++);
			}
			break;
		}
		case 'd':
		case 'i':
			standby_uart_put_int(va_arg(ap, int));
			break;
		case 'u':
			standby_uart_put_uint(va_arg(ap, unsigned int), 10, width, pad, 0);
			break;
		case 'x':
			standby_uart_put_uint(va_arg(ap, unsigned int), 16, width, pad, 0);
			break;
		case 'X':
			standby_uart_put_uint(va_arg(ap, unsigned int), 16, width, pad, 1);
			break;
		case 'p':
			standby_uart_put_uint((uint32_t)va_arg(ap, void *), 16, 8, '0', 0);
			break;
		case '%':
			standby_uart_putc('%');
			break;
		default:
			standby_uart_putc('%');
			if (*fmt) {
				standby_uart_putc(*fmt);
			}
			break;
		}
		if (*fmt) {
			fmt++;
		}
	}
}

int standby_uart_printf(const char *fmt, ...)
{
	va_list ap;

	va_start(ap, fmt);
	standby_uart_vprintf(fmt, ap);
	va_end(ap);
	return 0;
}
