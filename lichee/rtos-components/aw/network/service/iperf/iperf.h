/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


#ifndef _IPERF_H_
#define _IPERF_H_

#include "lwip/netif.h"
#include "lwip/inet.h"
#include "FreeRTOS.h"
#include <task.h>

typedef struct OS_Thread {
    TaskHandle_t   handle;
} OS_Thread_t;

/**
 * @brief Thread priority definition
 */
typedef enum  {
    OS_PRIORITY_IDLE            = 0,
    OS_PRIORITY_LOW             = 1,
    OS_PRIORITY_BELOW_NORMAL    = 2,
    OS_PRIORITY_NORMAL          = 3,
    OS_PRIORITY_ABOVE_NORMAL    = 4,
    OS_PRIORITY_HIGH            = 5,
    OS_PRIORITY_REAL_TIME       = 6
} OS_Priority;

/**
 * @brief OS status definition
 */
typedef enum {
    OS_OK           = 0,    /* success */
    OS_FAIL         = -1,   /* general failure */
    OS_E_NOMEM      = -2,   /* out of memory */
    OS_E_PARAM      = -3,   /* invalid parameter */
    OS_E_TIMEOUT    = -4,   /* operation timeout */
    OS_E_ISR        = -5,   /* not allowed in ISR context */
} OS_Status;

/** @brief Type definition of OS time */
typedef uint32_t OS_Time_t;

#ifdef __cplusplus
extern "C" {
#endif

#define IPERF_OPT_BANDWIDTH		1	/* -b, bandwidth to send at in bits/sec */
#define IPERF_OPT_NUM			1	/* -n, number of bytes to transmit (instead of -t) */
#define IPERF_OPT_TOS			1	/* -S, the type-of-service for outgoing packets */

#define MAX_INTERVAL 60
#define IPERF_ARG_HANDLE_MAX    4

#ifndef INET_ADDRSTRLEN
#define INET_ADDRSTRLEN         16
#endif

#if (!defined(CONFIG_LWIP_V1) && LWIP_IPV6)
#define IPERF_ADDR_STRLEN_MAX   INET6_ADDRSTRLEN
#else
#define IPERF_ADDR_STRLEN_MAX   INET_ADDRSTRLEN
#endif

enum IPERF_MODE {
	IPERF_MODE_UDP_SEND = 0,
	IPERF_MODE_UDP_RECV,
	IPERF_MODE_TCP_SEND,
	IPERF_MODE_TCP_RECV,
	IPERF_MODE_NUM,
};

enum IPERF_FLAGS {
	IPERF_FLAG_PORT    = 0x00000001,
	IPERF_FLAG_IP      = 0x00000002,
	IPERF_FLAG_CLINET  = 0x00000004,
	IPERF_FLAG_SERVER  = 0x00000008,
	IPERF_FLAG_UDP     = 0x00000010,
	IPERF_FLAG_FORMAT  = 0x00000020,
	IPERF_FLAG_STOP    = 0x00000040,
};

typedef struct {
	enum IPERF_MODE	mode;
	char		remote_ip[IPERF_ADDR_STRLEN_MAX];
	uint32_t	port;
	uint32_t	run_time; // in seconds, 0 means forever
	uint32_t	interval; // in seconds, 0 means 1 second(default)
#if IPERF_OPT_TOS
	uint8_t		tos; // type-of-service
#endif
#if IPERF_OPT_NUM
	uint8_t		mode_time; // 1: time limited, 0: byte limited
	uint64_t	amount; // in bytes (K == 1024, M == 1024 * 1024)
#endif
#if IPERF_OPT_BANDWIDTH
	uint32_t	bandwidth; // in bits/sec (k == 1000, m == 1000 * 1000)
#endif
	uint32_t	flags;
	OS_Thread_t iperf_thread;
	int 		handle;
}iperf_arg;

typedef struct UDP_datagram {
    signed int id ;
} UDP_datagram;


int iperf_start(struct netif *nif, int handle);
int iperf_stop(char* arg);
int iperf_parse_argv(int argc, char *argv[]);
int iperf_handle_free(int handle);
int iperf_handle_start(struct netif * nif, int handle);

#ifdef __cplusplus
}
#endif

#endif /* _IPERF_H_ */
