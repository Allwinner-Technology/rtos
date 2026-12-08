/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#include <console.h>

#include "cmd_util.h"
#include "cmd_gatt.h"
#include "cmd_ble.h"
#include "cmd_mesh.h"
#include "cmd_adv.h"

#if 0
static const struct cmd_data g_ble_cmds[] = {
	{ "ble",       cmd_ble_exec },
	{ "gatt",       cmd_gatt_exec },
	{ "mesh",       cmd_mesh_exec },
};
#endif

static void msh_ble_exec(int argc, char *argv[])
{
	cmd2_main_exec(argc, argv, cmd_ble_exec);
}

static void msh_gatt_exec(int argc, char *argv[])
{
	cmd2_main_exec(argc, argv, cmd_gatt_exec);
}

#ifdef CONFIG_BT_MESH
static void msh_mesh_exec(int argc, char *argv[])
{
	cmd2_main_exec(argc, argv, cmd_mesh_exec);
}
#endif

static void msh_adv_exec(int argc, char *argv[])
{
	cmd2_main_exec(argc, argv, cmd_adv_exec);
}

FINSH_FUNCTION_EXPORT_CMD(msh_ble_exec, ble, ble testcmd);
FINSH_FUNCTION_EXPORT_CMD(msh_gatt_exec, gatt, ble testcmd);

#ifdef CONFIG_BT_MESH
FINSH_FUNCTION_EXPORT_CMD(msh_mesh_exec, mesh, ble testcmd);
#endif

FINSH_FUNCTION_EXPORT_CMD(msh_adv_exec, adv, adv testcmd);
