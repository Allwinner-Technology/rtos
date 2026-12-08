/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include <console.h>

#include "trigger_module.h"

static void show_help(void)
{
//    debug_dump_all_breaks_info();
    printf("Usage: \n"
	"List hardware supportted triggers - watchpoint trigger \n"
	"List valid watchpoints - watchpoint list \n"
	"Set write watchpoints - watchpoint write addr \n"
	"Set read watchpoints - watchpoint read addr \n"
	"Set access watchpoints - watchpoint access addr \n"
	"Remove watchpoints - watchpoint remove addr \n");
}

int cmd_watchpoint(int argc, char *argv[])
{
	unsigned long addr = 0;
	//unsigned long length = 4;
	char *err = NULL;
	//int core_mask;

	if (argc == 2 && !strcmp(argv[1], "trigger")){
		printf("List support triggers.\n");
		return gdb_list_triggers();

	} else if (argc == 2 && !strcmp(argv[1], "list")) {
		dump_all_watchpoint_info();
		return 0;
	}

	if (argc < 3)
	{
		show_help();
		return -1;
	}

	addr = strtoul(argv[2], &err, 0);
	if (*err != 0)
	{
		printf("addr error\n");
		return -1;
	}

	if (!strcmp(argv[1], "write"))
	{
		printf("Set write watchpoint.\n");
		return gdb_set_hw_watch(addr, WRITE_WATCHPOINT);
	}
	else if (!strcmp(argv[1], "read"))
	{
		printf("Set read watchpoint.\n");
		 return gdb_set_hw_watch(addr, READ_WATCHPOINT);
	}
	else if (!strcmp(argv[1], "access"))
	{
		printf("Set access watchpoint.\n");
		return gdb_set_hw_watch(addr, ACCESS_WATCHPOINT);
	}
	else if (!strcmp(argv[1], "remove"))
	{
		printf("remove watchpoint.\n");
		return gdb_remove_hw_watch(addr);
	}
	else
	{
		show_help();
	}
	return -1;

}
FINSH_FUNCTION_EXPORT_CMD(cmd_watchpoint, watchpoint, Watchpoint Command);
