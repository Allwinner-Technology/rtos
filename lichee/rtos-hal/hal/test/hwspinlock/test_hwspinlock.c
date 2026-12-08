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
#include <hal_hwspinlock.h>


static int cmd_test_hwspinlock_get(int argc, char **argv)
{
	int ret;

	if (argc != 2) {
		printf ("Useage:\r\n");
		printf ("\t: hal_hwspinlock_get spinlock num\r\n");
		printf ("e.g.\r\n");
		printf ("\t: hal_hwspinlock_get 0\r\n");
		return 0;
	}

	ret = hal_hwspinlock_get(atoi(argv[1]));
	if (ret) {
		printf("hwspinlock get err\n");
		return -1;
	}

	printf("hwspinlock get success\n");
	return 0;
}

static int cmd_test_hwspinlock_put(int argc, char **argv)
{
	int ret;

	if (argc != 2) {
		printf ("Useage:\r\n");
		printf ("\t: hal_hwspinlock_put spinlock num\r\n");
		printf ("e.g.\r\n");
		printf ("\t: hal_hwspinlock_put 0\r\n");
		return 0;
	}

	ret = hal_hwspinlock_put(atoi(argv[1]));
	if (ret) {
		printf("hwspinlock put err\n");
		return -1;
	}

	printf("hwspinlock put success\n");
	return 0;
}

FINSH_FUNCTION_EXPORT_CMD(cmd_test_hwspinlock_get, hal_hwspinlock_get,
			  test_hwspinlock)
FINSH_FUNCTION_EXPORT_CMD(cmd_test_hwspinlock_put, hal_hwspinlock_put,
			  test_hwspinlock)
