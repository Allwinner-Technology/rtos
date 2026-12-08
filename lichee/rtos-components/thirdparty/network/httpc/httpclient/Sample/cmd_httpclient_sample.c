/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#include <stdlib.h>
#include <console.h>

int httpclient_sample_main(int argc, char *argv[]);

int cmd_sample_httpclient(int argc, char ** argv)
{
    httpclient_sample_main(argc, argv);
    return 0;
}
FINSH_FUNCTION_EXPORT_CMD(cmd_sample_httpclient, hp_test, httpclient test)
