/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#include "lp_rpmsg.h"
#include "lp_ctrl_msg.h"
#include "lp_rtc_watchdog.h"
#include "public.h"
#include <hal_wakeup.h>
#include "lwip/arch.h"
#include "lwip/api.h"
#include "lwip/netdb.h"
#include <sunxi_hal_rtc.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <getopt.h>

#define WAKEUP_INTERVAL_MS		(1000 * 30)
#define THREAD_STACK_SIZE		(2048)
#define THREAD_PRIORITY			(17)
#define RECV_BUF_SIZE			(128)
#define AUTH_BUF_SIZE			(64)
#define CLIENT_ID_SIZE			(32)
#define TCP_CONNECT_MAX_RETRY		(10)

#define CPUS_WUPTIMER_IRQ		(MAKE_IRQn(181U, 0))
#define MS_TO_32K_TICKS(ms)		((ms) * 32)

static struct wakelock g_tcp_wuptimer_wakelock = {
	.name = "tcp_wuptimer_wl",
	.ref = 0,
};

static hal_thread_t g_wuptimer_thread = NULL;
static char g_tcp_server_ip[MAX_SERVER_INFO_LEN] = "rtpeer.allwinnertech.com";
static int g_tcp_server_port = 3001;
static char g_client_id[CLIENT_ID_SIZE];
static int g_tcp_sockfd = -1;
static volatile bool g_wuptimer_irq_pending = false;
static uint32_t g_wakeup_interval_ms = WAKEUP_INTERVAL_MS;
static uint32_t g_wakeup_count_limit = 0;
static uint32_t g_wakeup_count = 0;

static void wuptimer_wakelock_acquire(void)
{
	LP_LOG_INFO("pm_wakelocks_acquire\n");
	if (pm_wakelocks_acquire(&g_tcp_wuptimer_wakelock, PM_WL_TYPE_WAIT_ONCE, OS_WAIT_FOREVER)) {
		LP_LOG_ERR("pm_wakelocks_acquire error\n");
	}
}

static void wuptimer_wakelock_release(void)
{
	if (g_tcp_wuptimer_wakelock.ref) {
		pm_wakelocks_release(&g_tcp_wuptimer_wakelock);
		LP_LOG_INFO("pm_wakelocks_release\n");
	}
}

static int resolve_domain_to_ip(const char *domain, char *ip_buf, size_t buf_len)
{
	struct hostent *hptr = gethostbyname(domain);
	if (hptr == NULL) {
		LP_LOG_INFO("gethostbyname error for host: %s: %d\n", domain, h_errno);
		return -1;
	}

	LP_LOG_INFO("hostname: %s\n", hptr->h_name);
	if (hptr->h_addrtype != AF_INET || hptr->h_addr_list[0] == NULL) {
		LP_LOG_INFO("invalid address type or no address\n");
		return -1;
	}

	const char *ip_str = inet_ntop(hptr->h_addrtype,
		hptr->h_addr_list[0],
		ip_buf,
		buf_len);
	if (ip_str == NULL) {
		LP_LOG_INFO("inet_ntop error\n");
		return -1;
	}

	LP_LOG_INFO("ipaddress: %s\n", ip_str);
	return 0;
}

static int wuptimer_tcp_connect(void)
{
	struct sockaddr_in server;
	char server_ip[INET_ADDRSTRLEN] = { 0 };
	int sockfd = -1;
	int flags = 1;
	char auth_msg[AUTH_BUF_SIZE] = { 0 };

	sockfd = socket(AF_INET, SOCK_STREAM, 0);
	if (sockfd < 0) {
		LP_LOG_INFO("socket failure\n");
		return -1;
	}

	if (setsockopt(sockfd, IPPROTO_TCP, TCP_NODELAY, &flags, sizeof(flags)) < 0) {
		LP_LOG_INFO("Error close Nagle: %s\n", strerror(errno));
	}

	if (setsockopt(sockfd, IPPROTO_TCP, TCP_QUICKACK, &flags, sizeof(flags)) < 0) {
		LP_LOG_INFO("Error enable Quickack: %s\n", strerror(errno));
	}

	if (resolve_domain_to_ip(g_tcp_server_ip, server_ip, sizeof(server_ip)) < 0) {
		LP_LOG_INFO("resolve_domain_to_ip error\n");
		close(sockfd);
		return -1;
	}
	LP_LOG_INFO("resolve_domain_to_ip success\n");

	memset(&server, 0, sizeof(server));
	server.sin_family = AF_INET;
	server.sin_port = htons(g_tcp_server_port);
	server.sin_addr.s_addr = inet_addr(server_ip);

	if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
		LP_LOG_ERR("connect error\n");
		close(sockfd);
		return -1;
	}

	LP_LOG_INFO("tcp connect success\n");

	memset(g_client_id, 0, sizeof(g_client_id));
	snprintf(g_client_id, sizeof(g_client_id), "%02X:%02X:%02X:%02X:%02X:%02X",
		g_wlan_netif->hwaddr[0],
		g_wlan_netif->hwaddr[1],
		g_wlan_netif->hwaddr[2],
		g_wlan_netif->hwaddr[3],
		g_wlan_netif->hwaddr[4],
		g_wlan_netif->hwaddr[5]);
	LP_LOG_DBG("client_id = %s\n", g_client_id);

	snprintf(auth_msg, sizeof(auth_msg), "REGISTER:%s", g_client_id);
	if (send(sockfd, auth_msg, strlen(auth_msg), 0) < 0) {
		LP_LOG_ERR("send auth_msg = %s, failed!\n", auth_msg);
		close(sockfd);
		return -1;
	}
	LP_LOG_INFO("send auth_msg = %s, success!\n", auth_msg);

	memset(auth_msg, 0, sizeof(auth_msg));
	int ret = recv(sockfd, auth_msg, sizeof(auth_msg) - 1, 0);
	if (ret <= 0) {
		LP_LOG_INFO("recv auth_msg failed %d\n", ret);
		close(sockfd);
		return -1;
	}
	auth_msg[ret] = '\0';
	LP_LOG_INFO("recv auth_msg [%s][len:%d] success\n", auth_msg, ret);

	return sockfd;
}

static hal_irqreturn_t wuptimer_irq_handler(void *arg)
{
	if (HAL_WUPTIMER_IsIrqPending()) {
		HAL_WUPTIMER_ClrIrqPending();
		hal_disable_irq(CPUS_WUPTIMER_IRQ);
		HAL_WUPTIMER_Enable(0);
		g_wuptimer_irq_pending = true;
	}

	wuptimer_wakelock_acquire();
	if(g_wuptimer_thread)
		xTaskNotifyGive(g_wuptimer_thread);
	return HAL_IRQ_OK;
}

static void wuptimer_hw_init(void)
{
	HAL_WUPTIMER_Release();
	HAL_WUPTIMER_ClrIrqPending();
	HAL_WUPTIMER_Enable(0);
	HAL_WUPTIMER_SetInterval(MS_TO_32K_TICKS(g_wakeup_interval_ms));
	HAL_WUPTIMER_Enable(1);

	hal_request_irq(CPUS_WUPTIMER_IRQ, wuptimer_irq_handler, "", NULL);
	hal_enable_irq(CPUS_WUPTIMER_IRQ);
}

static void tcp_wuptimer_thread(void *arg)
{
	char recv_buf[RECV_BUF_SIZE];
	int send_len, recv_len;

	LP_LOG_INFO("Run %s\n", __func__);
	LP_LOG_INFO("Please input 'echo mem > /sys/power/state' on Linux to enter sleep test\n");

	while (1) {
		ulTaskNotifyTake(pdTRUE, HAL_WAIT_FOREVER);
		if (g_wuptimer_irq_pending) {
			g_wuptimer_irq_pending = false;
			g_wakeup_count++;
			LP_LOG_INFO("wuptimer irq triggered at %lld ms, count=%u\n", hal_rtc_get_frun_cnt_ms(), g_wakeup_count);
		}
		if (g_wakeup_count_limit > 0 && g_wakeup_count >= g_wakeup_count_limit) {
			LP_LOG_INFO("wakeup count %u >= limit %u, wakeup system now\n", g_wakeup_count, g_wakeup_count_limit);
			pm_wakesrc_relax(g_tcp_wuptimer_wakelock.ws, PM_RELAX_WAKEUP);
			goto stop;
		}
		if (g_tcp_sockfd < 0) {
			LP_LOG_INFO("socket invalid, skip send\n");
			goto reinit_timer;
		}
		send_len = send(g_tcp_sockfd, g_client_id, strlen(g_client_id), 0);
		if (send_len < 0) {
			LP_LOG_ERR("send %s error:%d,%s\n", g_client_id, errno, strerror(errno));
		} else {
			LP_LOG_INFO("send success %s\n", g_client_id);
		}
		memset(recv_buf, 0, sizeof(recv_buf));
		recv_len = recv(g_tcp_sockfd, recv_buf, sizeof(recv_buf) - 1, 0);
		if (recv_len <= 0) {
			if (recv_len == 0) {
				LP_LOG_INFO("Connection closed by server\n");
			} else {
				LP_LOG_ERR("recv error\n");
			}
		} else {
			recv_buf[recv_len] = '\0';
			LP_LOG_INFO("recv :%s\n", recv_buf);
		}
reinit_timer:
		wuptimer_hw_init();
		wuptimer_wakelock_release();
	}
stop:
	wuptimer_wakelock_release();
	LP_LOG_INFO("tcp_wuptimer_thread stop\n");
	close(g_tcp_sockfd);
	g_tcp_sockfd = -1;
	g_wuptimer_thread = NULL;
	hal_thread_stop(NULL);
}

static int cmd_tcp_wuptimer_demo(int argc, char **argv)
{
	int retry_count = 0;
	int ret;
	wlan_sta_states_t state;
	int opt;
	LP_LOG_INFO("Build time: %s %s\n", __DATE__, __TIME__);
	g_wakeup_count = 0;
	g_wakeup_interval_ms = WAKEUP_INTERVAL_MS;
	g_wakeup_count_limit = 0;

	while ((opt = getopt(argc, argv, "ht:c:")) != -1) {
		switch (opt) {
		case 't':
			g_wakeup_interval_ms = atoi(optarg);
			LP_LOG_INFO("set wakeup interval to %u ms\n", g_wakeup_interval_ms);
			break;
		case 'c':
			g_wakeup_count_limit = atoi(optarg);
			LP_LOG_INFO("set wakeup count limit to %u\n", g_wakeup_count_limit);
			break;
		case 'h':
			LP_LOG_INFO("Usage: %s [-t <interval_ms>] [-c <count>]\n", argv[0]);
			LP_LOG_INFO("  -t <interval_ms>: wakeup interval in ms (default: %d)\n", WAKEUP_INTERVAL_MS);
			LP_LOG_INFO("  -c <count>: wakeup count limit before reporting (default: 0, report every time)\n");
			return 0;
		default:
			LP_LOG_INFO("Usage: %s [-t <interval_ms>] [-c <count>]\n", argv[0]);
			return -1;
		}
	}

	LP_LOG_INFO("interval = %d ms, limit count = %d\n", g_wakeup_interval_ms, g_wakeup_count_limit);

	if (g_wuptimer_thread) {
		LP_LOG_ERR("tcp_wuptimer_thread is running!\r");
		return -1;
	}

	ret = wlan_sta_state(&state);
	LP_LOG_INFO("wlan sta ret = %d, state = %d\n", ret, state);
	if (ret != 0 || state != WLAN_STA_STATE_CONNECTED) {
		LP_LOG_ERR("wlan sta state error, state = %s\n", state ? "connected" : "disconnected");
		return -1;
	}

	hal_rtc_init();
	wuptimer_hw_init();

	while (g_tcp_sockfd < 0 && retry_count < TCP_CONNECT_MAX_RETRY) {
		g_tcp_sockfd = wuptimer_tcp_connect();
		if (g_tcp_sockfd < 0) {
			retry_count++;
			LP_LOG_INFO("connect retry %d/%d\n", retry_count, TCP_CONNECT_MAX_RETRY);
			sleep(1);
		}
	}

	if (g_tcp_sockfd < 0) {
		LP_LOG_ERR("failed to connect after %d retries\n", TCP_CONNECT_MAX_RETRY);
		return -1;
	}

	g_wuptimer_thread = hal_thread_create(tcp_wuptimer_thread,
		NULL,
		"tcp_wuptimer_thread",
		THREAD_STACK_SIZE,
		THREAD_PRIORITY);

	if (!g_wuptimer_thread) {
		LP_LOG_ERR("tcp_wuptimer_thread create error\n");
		close(g_tcp_sockfd);
		g_tcp_sockfd = -1;
		return -1;
	}

	if (pm_task_register(g_wuptimer_thread, PM_TASK_TYPE_WLAN)) {
		LP_LOG_ERR("tcp_wuptimer_thread pm_task_register error\n");
		hal_thread_stop(g_wuptimer_thread);
		g_wuptimer_thread = NULL;
		close(g_tcp_sockfd);
		g_tcp_sockfd = -1;
		return -1;
	}
	hal_thread_start(g_wuptimer_thread);
	return 0;
}

FINSH_FUNCTION_EXPORT_CMD(cmd_tcp_wuptimer_demo, tcp_wuptimer_demo, wakeup timer tcp demo)
