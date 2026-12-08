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
 * standby_uart.h
 *
 * Minimal UART TX driver for the V821 standby firmware (standby.bin).
 *
 * It is used to dump debug strings from standby_main.c, which is the very
 * last stage before entering sleep and the very first stage after wakeup.
 * For this reason the driver MUST never block forever (all TX waits are
 * bounded) and it MUST be able to follow the APB_SPC clock as it is switched
 * between the PERI_PLL (192MHz, normal) and HOSC (24/40MHz, standby) during
 * the suspend/resume sequence. See standby_uart.c for details.
 *
 * The UART selection is normally taken at runtime from the board's
 * sys_config.fex: the main image (platops.c / platops_ctrl.c) parses the
 * [uart%d] section of CONFIG_CLI_UART_PORT through hal_cfg_get_gpiosec_*,
 * stores it in standby_head_t->uart_cfg, and standby_uart_init() applies it
 * via standby_uart_set_cfg(). The debug print therefore follows the board's
 * RTOS console automatically (e.g. perf2b -> UART2 PC04/PC05, bga_ipc ->
 * UART3, mvipc -> UART1), with no per-board code change.
 *
 * The macros below are only the compile-time FALLBACK used when fex parsing
 * failed or the console port is disabled (CONFIG_CLI_UART_PORT < 0). They
 * default to the v821_e907_perf2b console:
 *   [uart2] uart_tx = port:PC04<4><1><default><default>
 *           uart_rx = port:PC05<4><1><default><default>
 * (i.e. SUNXI_UART2_BASE = 0x42500800, mux = 4) and 115200 baud.
 */

#ifndef _STANDBY_UART_H_
#define _STANDBY_UART_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <hal_def.h>
#include <hal_ccu.h>   /* CCU_APP / CCU_AON / APB_SPC_CLK_REG */
#include <head.h>      /* standby_uart_cfg_t (in standby_head_t) */

/*
 * Standby UART debug print master switch, controlled solely by the Kconfig
 * symbol CONFIG_STANDBY_UART_DEBUG (RTOS menuconfig -> System components ->
 * PowerManager Support). Enable it to log standby firmware debug strings.
 */

/* ---------------------------------------------------------------------- */
/* UART hardware config (from sys_config.fex [uart2] of v821_e907_perf2b) */
/* ---------------------------------------------------------------------- */

#define STANDBY_UART_PORT           (2)
#define STANDBY_UART_BASE           (0x42500800U)   /* SUNXI_UART2_BASE */

/* uart_tx = port:PC04<4>, uart_rx = port:PC05<4> */
#define STANDBY_UART_TX_GPIO_BANK   (2)             /* GPIO bank C = PC */
#define STANDBY_UART_TX_GPIO_NUM    (4)             /* PC04 */
#define STANDBY_UART_RX_GPIO_BANK   (2)
#define STANDBY_UART_RX_GPIO_NUM    (5)             /* PC05 */
#define STANDBY_UART_GPIO_MUX       (4)             /* UART2_GPIO_FUNCTION */

/* bus clock gate & reset of UART2, located in CCU_APP (fallback defaults) */
#define STANDBY_UART_GATE_REG       (STANDBY_UART_CCU_APP_GATE0)
#define STANDBY_UART_GATE_BIT       (STANDBY_UART_CCU_GATE_BASE + STANDBY_UART_PORT)
#define STANDBY_UART_RST_REG        (STANDBY_UART_CCU_APP_RST0)
#define STANDBY_UART_RST_BIT        (STANDBY_UART_CCU_GATE_BASE + STANDBY_UART_PORT)

/* ---------------------------------------------------------------------- */
/* UART (16550 compatible) register offsets                               */
/* ---------------------------------------------------------------------- */
#define STANDBY_UART_RBR            (0x00)
#define STANDBY_UART_THR            (0x00)
#define STANDBY_UART_DLL            (0x00)
#define STANDBY_UART_DLH            (0x04)
#define STANDBY_UART_FCR            (0x08)
#define STANDBY_UART_LCR            (0x0c)
#define STANDBY_UART_LSR            (0x14)
#define STANDBY_UART_HALT           (0xa4)

#define STANDBY_UART_LSR_THRE       (1U << 5)   /* transmit holding register empty */
#define STANDBY_UART_LSR_TEMT       (1U << 6)   /* transmitter empty */
#define STANDBY_UART_LCR_DLAB       (1U << 7)   /* divisor latch access bit */
#define STANDBY_UART_HALT_LCRUP     (1U << 2)   /* LCR update pending */
#define STANDBY_UART_HALT_FORCECFG  (1U << 1)   /* force config / halt tx */

/* ---------------------------------------------------------------------- */
/* Clock / baud config                                                    */
/* ---------------------------------------------------------------------- */
/* Fallback console baud; matches hal_uart.c's CONFIG_CLI_UART_BAUD_1500000
 * so the standby debug print agrees with the RTOS console. */
#ifdef CONFIG_CLI_UART_BAUD_1500000
#define STANDBY_UART_BAUD           (1500000U)
#else
#define STANDBY_UART_BAUD           (115200U)
#endif
#define STANDBY_UART_APB_SPC_192M   (192U * 1000U * 1000U)

/* UART index -> register / CCU mapping (sun300iw1p1), used by
 * standby_uart_set_cfg() to derive runtime values from head->uart_cfg. */
#define STANDBY_UART_BASE_ADDR      (0x42500000U)   /* SUNXI_UART0_BASE */
#define STANDBY_UART_BASE_STEP      (0x400U)
#define STANDBY_UART_CCU_APP_GATE0  (CCU_APP + 0x0080)  /* BUS_CLK_GATING0 */
#define STANDBY_UART_CCU_APP_RST0   (CCU_APP + 0x0090)  /* BUS_RESET0 */
#define STANDBY_UART_CCU_GATE_BASE  (15)            /* gate bit = 15 + port */

/* Bounded wait budget for TX drain / LCR update (never spin forever) */
#define STANDBY_UART_RETRY_CNT      (100000U)

/* ---------------------------------------------------------------------- */
/* API                                                                    */
/* ---------------------------------------------------------------------- */

/*
 * Override the UART config from standby_head_t->uart_cfg (parsed from the
 * board's sys_config.fex by the main image). Derives the 16550 base address,
 * the CCU_APP gate/reset bits (15 + port) and the GPIO pins/mux/pull/baud.
 * A NULL cfg, or cfg->valid == 0, keeps the compile-time defaults above.
 * standby_uart_init() calls this automatically with get_standby_head()->
 * uart_cfg; call it directly only to test alternative settings.
 */
void standby_uart_set_cfg(const standby_uart_cfg_t *cfg);

/*
 * One-shot full init: GPIO mux, bus gate/reset and baud for the current
 * APB_SPC clock. Safe to call at standby_main() entry.
 */
void standby_uart_init(void);

/*
 * Re-sync the baud divisor for the current APB_SPC clock source.
 * Must be called after the clock is switched:
 *   - after suspend_clock()  -> APB_SPC is on HOSC (24/40MHz)
 *   - after resume_power()   -> still HOSC
 *   - after resume_clock()   -> back to PERI_PLL 192MHz
 * Also re-enables the bus gate/reset (idempotent) in case the APP power
 * domain lost state during sleep.
 */
void standby_uart_reconfig(void);

/* Send one character ('\n' is expanded to "\r\n"). Bounded wait, no hang. */
int  standby_uart_putc(char c);

/* Send a NUL-terminated string. Bounded wait, no hang. */
int  standby_uart_puts(const char *s);

/* Minimal printf: supports %c %s %d %u %x %X %p %%. Bounded wait. */
int  standby_uart_printf(const char *fmt, ...);

/* Wait (bounded) until the last character has been shifted out. */
void standby_uart_flush(void);

/* ---------------------------------------------------------------------- */
/* Standby debug print helpers                                            */
/* ---------------------------------------------------------------------- */
/*
 * Convenience macros for standby_main.c so call sites do not need their own
 * #ifdef CONFIG_STANDBY_UART_DEBUG. When the feature is disabled they expand to
 * nothing (arguments are NOT evaluated), keeping the suspend/resume path
 * zero-overhead and free of unused-variable warnings.
 *
 *   standby_debug_init(fmt, ...)  one-shot init (applies the fex console cfg)
 *                                 + print - use ONCE at standby_main() entry
 *   standby_debug(fmt, ...)       re-sync baud for the current APB_SPC clock
 *                                 + print - use after any clock switch
 *   standby_debug_flush()         drain the TX FIFO - use right before WFI
 */
#ifdef CONFIG_STANDBY_UART_DEBUG
#define standby_debug_init(fmt, ...) do { \
	standby_uart_init(); \
	standby_uart_printf(fmt, ##__VA_ARGS__); \
} while (0)
#define standby_debug(fmt, ...) do { \
	standby_uart_reconfig(); \
	standby_uart_printf(fmt, ##__VA_ARGS__); \
} while (0)
#define standby_debug_flush() standby_uart_flush()
#else
#define standby_debug_init(fmt, ...) ((void)0)
#define standby_debug(fmt, ...)      ((void)0)
#define standby_debug_flush()        ((void)0)
#endif

#ifdef __cplusplus
}
#endif

#endif /* _STANDBY_UART_H_ */
