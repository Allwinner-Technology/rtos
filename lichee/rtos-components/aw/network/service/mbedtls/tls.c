/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#include <stdio.h>
#include <string.h>
#include "tls.h"

extern void mbedtls_client(void *arg);
extern void mbedtls_server(void *arg);

static const XR_OS_ThreadEntry_t tls_thread_entry[2] = {
	mbedtls_server,
	mbedtls_client,
};

XR_OS_Thread_t g_tls_thread;
volatile int mbedtls_string_mismatch;

void tls_thread_start(void *param)
{
	printf("<net> <tls> <test>\n");
	int client = (((mbedtls_test_param *)param)->flags & (MBEDTLS_SSL_FLAG_CLINET
	              | MBEDTLS_SSL_FLAG_WEBCLIENT)) == 0 ? 0 : 1;
	mbedtls_string_mismatch = -1;
	tls_thread_entry[client](param);

	char *str = mbedtls_string_mismatch == 0 ? "success" : "fail";
	printf("<net> <tls> <response : %s>\n", str);
	if (param)
		free(param);
	tls_thread_stop();
}

int tls_thread_stop(void)
{
	if (XR_OS_ThreadIsValid(&g_tls_thread)) {
		XR_OS_ThreadDelete(&g_tls_thread);
		return 0;
	} else
		return -1;
}

int tls_start(mbedtls_test_param *param)
{
	mbedtls_test_param *tls_arg = NULL;

	if (XR_OS_ThreadIsValid(&g_tls_thread)) {
		mbedtls_printf("tls task is running\n");
		return -1;
	}

	if (param) {
		tls_arg = malloc(sizeof(mbedtls_test_param));
		if (!tls_arg) {
			mbedtls_printf("tls arg malloc err\n");
			return -1;
		}
		memcpy(tls_arg, param, sizeof(mbedtls_test_param));
	}

	if (XR_OS_ThreadCreate(&g_tls_thread,
	                    "tls",
	                    tls_thread_start,
	                    (void *)tls_arg,
	                    XR_OS_THREAD_PRIO_APP,
	                    TLS_THREAD_STACK_SIZE) != XR_OS_OK) {
		mbedtls_printf("tls task create failed\n");
		if (tls_arg)
			free(tls_arg);
		return -1;
	}
	return 0;
}
