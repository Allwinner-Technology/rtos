/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#include <fpu.h>
#ifdef CONFIG_SAVE_RISCV_FPU_CONTEXT_IN_TCB
#include <portmacro.h>
#endif

/* This global variable is used by assembly macro in file fpu.S */
__attribute__((aligned (CPU_WORD_LEN))) void *g_rtos_tcb_when_save_fpu_ctx;

#ifdef CONFIG_SAVE_RISCV_FPU_CONTEXT_IN_TCB
void InitializeTcbFpuContextHook(arch_fpu_context_t *fpu_ctx)
{
	/* Aovid EXC_INST_ILLEGAL crash when using FPU due to the invalid value of FCSR.RM */
	fpu_ctx->state.fcsr = 0;
}
#endif
