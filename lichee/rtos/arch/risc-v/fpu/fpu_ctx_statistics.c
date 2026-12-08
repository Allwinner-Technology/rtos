/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#include <stdio.h>
#include <hal_cmd.h>
#include <fpu.h>

#if CPU_WORD_LEN == 8
#define FPU_CNT_FMT "%llu"
#elif CPU_WORD_LEN == 4
#define FPU_CNT_FMT "%u"
#else
#error unsupported CPU word length!
#endif

__attribute__((aligned (CPU_WORD_LEN))) fpu_cnt_t g_skip_fpu_ctx_save_cnt;
__attribute__((aligned (CPU_WORD_LEN))) fpu_cnt_t g_skip_fpu_off_ctx_restore_cnt;
__attribute__((aligned (CPU_WORD_LEN))) fpu_cnt_t g_skip_fpu_init_ctx_restore_cnt;
__attribute__((aligned (CPU_WORD_LEN))) fpu_cnt_t g_skip_fpu_clean_ctx_restore_cnt;

int cmd_show_fpu_statistics(int argc, char **argv)
{
	printf("RISC-V FPU context save/restore operation statistics info:\n");
	printf("skip save operation count(FPU is not dirty): "FPU_CNT_FMT"\n", g_skip_fpu_ctx_save_cnt);
	printf("skip restore operation count(FS field in thread stack is off): "FPU_CNT_FMT"\n", g_skip_fpu_off_ctx_restore_cnt);
	printf("skip restore operation count(FS field in thread stack is init): "FPU_CNT_FMT"\n", g_skip_fpu_init_ctx_restore_cnt);
	printf("skip restore operation count(FPU is clean and no thread switch): "FPU_CNT_FMT"\n", g_skip_fpu_clean_ctx_restore_cnt);
    return 0;
}
FINSH_FUNCTION_EXPORT_CMD(cmd_show_fpu_statistics, show_fpu_stat, Show RISC-V FPU context save/restore operation statistics info);
