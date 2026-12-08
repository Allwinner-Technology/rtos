/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */

#ifndef _CMD_TLS_TLS_H
#define _CMD_TLS_TLS_H

#define MBEDTLS_CLIENT_SERVER

#if defined (MBEDTLS_CLIENT)
#include "mbedtls/configs/config-xr-mini-cli.h"
#endif
#if defined (MBEDTLS_CLIENT_SERVER)
#include "mbedtls/configs/config-xr-mini-cliserv.h"
#endif
#if defined (MBEDTLS_SERVER)
#include "mbedtls/configs/config-xr-mini-serv.h"
#endif

#if defined(MBEDTLS_PLATFORM_C)
#include "mbedtls/platform.h"
#else
#include <stdio.h>
#include <stdlib.h>
#define mbedtls_fprintf         fprintf
#define mbedtls_printf          printf
#define mbedtls_calloc          calloc
#define mbedtls_free            free
#define mbedtls_strlen          strlen
#define mbedtls_strncmp         strncmp
#endif

#include "kernel/os/os_time.h"
#include "kernel/os/os_thread.h"

#ifndef DEBUG_LEVEL
#define DEBUG_LEVEL                      0
#endif

#ifndef DEFALT_TEST_TIME
#define DEFALT_TEST_TIME                 0 //ms
#endif

#ifndef TLS_TEST_BUF_SIZE
#define TLS_TEST_BUF_SIZE                4096
#endif

#ifndef TLS_GET_TIME
#define TLS_GET_TIME                     XR_OS_GetTicks
#endif

#ifndef TLS_THREAD_STACK_SIZE
#define TLS_THREAD_STACK_SIZE            (6 * 1024)
#endif

#define SERVER_PORT          "10000"
#define CLINET_PORT          "10001"
#define CLIENT_DATA          "1234567890QWERTYUIOPASDFGHJKLZXCVBNMfjafjakfjlak"\
                             "jlakfjlakjflkajflkajflkjflkajflakfjlak"
typedef struct {
	char          server_port[10];
	char          server_name[30];
	unsigned int  continue_ms;
	unsigned int  flags;
} mbedtls_test_param;

typedef enum {
	MBEDTLS_SSL_FLAG_SERVER_PORT = 0x00000001,
	MBEDTLS_SSL_FLAG_SERVER_NAME = 0x00000002,
	MBEDTLS_SSL_FLAG_CONTINUE    = 0x00000004,
	MBEDTLS_SSL_FLAG_CLINET      = 0x00000008,
	MBEDTLS_SSL_FLAG_SERVER      = 0x00000010,
	MBEDTLS_SSL_FLAG_WEBSERVER   = 0x00000020,
	MBEDTLS_SSL_FLAG_WEBCLIENT   = 0x00000040,
} mbedtls_test_flags;

extern const char mbedtls_custom_cas_pem[];
extern const size_t mbedtls_custom_cas_pem_len;
int tls_start(mbedtls_test_param *param);
int tls_thread_stop(void);

#endif /* _CMD_TLS_TLS_H */
