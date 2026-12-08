/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */

#include "ble/bluetooth/bluetooth.h"
#include "ble/bluetooth/mesh.h"
#include "ble/bluetooth/mesh/mesh_common.h"
#include "zephyr.h"
#include "bluetooth/mesh/access.h"
#include "common/log.h"

void model_cli_internal_get_msg_ctx(struct model_cli_internal *cli,
                struct bt_mesh_msg_ctx *ctx)
{
	ctx->net_idx = cli->net_idx;
	ctx->app_idx = cli->app_idx;
	ctx->send_rel = cli->send_rel;
	ctx->send_ttl = cli->send_ttl;
}

void model_cli_internal_release(struct model_cli_internal *cli)
{
	k_sem_give(&cli->op_sync);
}

int model_cli_internal_param_get(struct model_cli_internal *cli,
	            void **param, uint32_t op)
{
	if (cli->op_pending != op) {
		return -EINVAL;
	}

	*param = cli->op_param;

	return 0;
}

int model_cli_internal_prepare(struct model_cli_internal *cli,
	            void *param, uint32_t op)
{
	if (!cli) {
		BT_ERR("No available Configuration Client context!");
		return -EINVAL;
	}

	if (cli->op_pending) {
		BT_WARN("Another synchronous operation pending");
		return -EBUSY;
	}

	cli->op_param = param;
	cli->op_pending = op;

	return 0;
}

void model_cli_internal_reset(struct model_cli_internal *cli)
{
	cli->op_pending = 0U;
	cli->op_param = NULL;
}

int model_cli_internal_wait(struct model_cli_internal *cli)
{
	int err;

	/* TODO: it might be better to use event observer */
	err = k_sem_take(&cli->op_sync, cli->msg_timeout);

	model_cli_internal_reset(cli);

	return err;
}

int model_cli_internal_init(struct model_cli_internal *cli)
{
	if (k_sem_init(&cli->op_sync, 0, 1) != 0) {
		return -ENOMEM;
	}

	cli->app_idx = 0U;
	cli->net_idx = 0U;
	cli->send_rel = 0U;
	cli->send_ttl = BT_MESH_TTL_DEFAULT;
	cli->op_pending = 0U;
	cli->op_param = NULL;
	cli->msg_timeout = K_SECONDS(2);

	return 0;
}


