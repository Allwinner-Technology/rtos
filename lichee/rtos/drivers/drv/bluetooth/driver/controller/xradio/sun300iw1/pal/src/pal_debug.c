/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#include <stdio.h>
#include <backtrace.h>

int backtrace(char *taskname, void *output[], int size, int offset, print_function print_func);

int PalBacktraceGet(void *output[], int len)
{
	return backtrace(NULL, output, len, 0, NULL);
}

void PalBacktraceShow(void)
{
	backtrace(NULL, NULL, 0, 0, printf);
}

