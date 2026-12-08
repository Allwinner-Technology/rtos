/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


/*
 * TCP stress test under weak signal.
 *
 * Reproduce customer issue: open a TCP connection, one recv thread + one
 * frequent send thread (~200KB/s), under poor WiFi signal conditions.
 * No low-power / suspend involved.
 */

#include "public.h"
#include "lp_ctrl_msg.h"
#include "lp_rpmsg.h"
#include "lwip/arch.h"
#include "lwip/api.h"
#include "lwip/netdb.h"
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <getopt.h>

#define SEND_THREAD_STACK_SIZE	2048
#define RECV_THREAD_STACK_SIZE	2048
#define THREAD_PRIORITY		17

#define SEND_BUF_SIZE		1024
#define SEND_RATE_BYTES_PER_SEC	(200 * 1024)
#define SEND_INTERVAL_US	(SEND_BUF_SIZE * 1000000 / SEND_RATE_BYTES_PER_SEC)

#define RECV_BUF_SIZE		512
#define AUTH_BUF_SIZE		64
#define CLIENT_ID_SIZE		32
#define CONNECT_MAX_RETRY	10
#define RECONNECT_DELAY_MS	2000
#define RECV_TIMEOUT_MS		3000

#define DEFAULT_SERVER_IP	"rtpeer.allwinnertech.com"
#define DEFAULT_SERVER_PORT	3002
#define DEFAULT_SEND_RATE_KBPS	200

static char g_server_ip[MAX_SERVER_INFO_LEN] = DEFAULT_SERVER_IP;
static int g_server_port = DEFAULT_SERVER_PORT;
static int g_send_rate_kbps = DEFAULT_SEND_RATE_KBPS;

static char g_client_id[CLIENT_ID_SIZE];
static int g_sockfd = -1;
static volatile bool g_running = false;

static hal_thread_t g_send_thread = NULL;
static hal_thread_t g_recv_thread = NULL;

static volatile long long g_send_total = 0;
static volatile long long g_recv_total = 0;
static volatile int g_send_err_count = 0;
static volatile int g_recv_err_count = 0;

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

static int tcp_stress_connect(void)
{
	struct sockaddr_in server;
	char server_ip[INET_ADDRSTRLEN] = { 0 };
	int sockfd = -1;
	int flags = 1;
	struct timeval tv;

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

	tv.tv_sec = RECV_TIMEOUT_MS / 1000;
	tv.tv_usec = (RECV_TIMEOUT_MS % 1000) * 1000;
	if (setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)) < 0) {
		LP_LOG_INFO("Error set recv timeout: %s\n", strerror(errno));
	}

	if (resolve_domain_to_ip(g_server_ip, server_ip, sizeof(server_ip)) < 0) {
		LP_LOG_INFO("resolve_domain_to_ip error\n");
		close(sockfd);
		return -1;
	}
	LP_LOG_INFO("resolve_domain_to_ip success\n");

	memset(&server, 0, sizeof(server));
	server.sin_family = AF_INET;
	server.sin_port = htons(g_server_port);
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
	LP_LOG_INFO("client_id = %s\n", g_client_id);

	return sockfd;
}

static int tcp_stress_reconnect(void)
{
	if (g_sockfd >= 0) {
		close(g_sockfd);
		g_sockfd = -1;
	}

	LP_LOG_INFO("reconnecting in %d ms...\n", RECONNECT_DELAY_MS);
	usleep(RECONNECT_DELAY_MS * 1000);

	for (int i = 0; i < CONNECT_MAX_RETRY && g_running; i++) {
		g_sockfd = tcp_stress_connect();
		if (g_sockfd >= 0) {
			LP_LOG_INFO("reconnect success on attempt %d\n", i + 1);
			return 0;
		}
		LP_LOG_INFO("reconnect retry %d/%d\n", i + 1, CONNECT_MAX_RETRY);
		sleep(1);
	}

	LP_LOG_ERR("reconnect failed after %d retries\n", CONNECT_MAX_RETRY);
	return -1;
}

static void tcp_stress_send_thread(void *arg)
{
	char send_buf[SEND_BUF_SIZE];
	int send_len;
	int send_interval_us = SEND_BUF_SIZE * 1000000 / (g_send_rate_kbps * 1024);

	memset(send_buf, 'A', SEND_BUF_SIZE - 1);
	send_buf[SEND_BUF_SIZE - 1] = '\0';

	LP_LOG_INFO("send thread started, target rate: %d KB/s\n", g_send_rate_kbps);

	while (g_running) {
		send_len = send(g_sockfd, send_buf, SEND_BUF_SIZE, 0);
		if (send_len < 0) {
			if (!g_running) {
				break;
			}
			g_send_err_count++;
			LP_LOG_ERR("send error:%d,%s (err_count=%d), try reconnect\n",
				errno, strerror(errno), g_send_err_count);

			if (tcp_stress_reconnect() < 0 || !g_running) {
				break;
			}
			continue;
		}
		g_send_total += (long long)send_len;
		usleep(send_interval_us);
	}

	LP_LOG_INFO("send thread exit, total sent: %lld bytes, err_count: %d\n",
		g_send_total, g_send_err_count);
	hal_thread_stop(NULL);
}

static void tcp_stress_recv_thread(void *arg)
{
	char recv_buf[RECV_BUF_SIZE];
	int recv_len;
	int recv_report_interval = 0;

	LP_LOG_INFO("recv thread started\n");

	while (g_running) {
		recv_len = recv(g_sockfd, recv_buf, sizeof(recv_buf), 0);
		if (recv_len < 0) {
			if (!g_running) {
				break;
			}
			if (errno == EAGAIN || errno == EWOULDBLOCK) {
				continue;
			}
			g_recv_err_count++;
			LP_LOG_ERR("recv error:%d,%s (err_count=%d), try reconnect\n",
				errno, strerror(errno), g_recv_err_count);

			if (tcp_stress_reconnect() < 0 || !g_running) {
				break;
			}
			continue;
		} else if (recv_len == 0) {
			if (!g_running) {
				break;
			}
			LP_LOG_ERR("connection closed by server, try reconnect\n");
			if (tcp_stress_reconnect() < 0 || !g_running) {
				break;
			}
			continue;
		}

		g_recv_total += (long long)recv_len;
		if (++recv_report_interval >= 100) {
			LP_LOG_INFO("recv total: %lld bytes\n", g_recv_total);
			recv_report_interval = 0;
		}
	}

	LP_LOG_INFO("recv thread exit, total recv: %lld bytes, err_count: %d\n",
		g_recv_total, g_recv_err_count);
	hal_thread_stop(NULL);
}

static int tcp_stress_start(int argc, char **argv)
{
	int retry_count = 0;
	int ret;
	wlan_sta_states_t state;
	int opt;

	strncpy(g_server_ip, DEFAULT_SERVER_IP, sizeof(g_server_ip) - 1);
	g_server_ip[sizeof(g_server_ip) - 1] = '\0';
	g_server_port = DEFAULT_SERVER_PORT;
	g_send_rate_kbps = DEFAULT_SEND_RATE_KBPS;

	while ((opt = getopt(argc, argv, "hs:p:r:")) != -1) {
		switch (opt) {
		case 's':
			strncpy(g_server_ip, optarg, sizeof(g_server_ip) - 1);
			g_server_ip[sizeof(g_server_ip) - 1] = '\0';
			LP_LOG_INFO("set server IP to %s\n", g_server_ip);
			break;
		case 'p':
			g_server_port = atoi(optarg);
			LP_LOG_INFO("set server port to %d\n", g_server_port);
			break;
		case 'r':
			g_send_rate_kbps = atoi(optarg);
			LP_LOG_INFO("set send rate to %d KB/s\n", g_send_rate_kbps);
			break;
		case 'h':
			LP_LOG_INFO("Usage: tcp_stress start [-s <server_ip>] [-p <port>] [-r <rate_kbps>]\n");
			LP_LOG_INFO("  -s <server_ip>: server IP or domain (default: %s)\n", DEFAULT_SERVER_IP);
			LP_LOG_INFO("  -p <port>: server port (default: %d)\n", DEFAULT_SERVER_PORT);
			LP_LOG_INFO("  -r <rate_kbps>: send rate in KB/s (default: %d)\n", DEFAULT_SEND_RATE_KBPS);
			return 0;
		default:
			LP_LOG_INFO("Usage: tcp_stress start [-s <server_ip>] [-p <port>] [-r <rate_kbps>]\n");
			return -1;
		}
	}

	if (g_running) {
		LP_LOG_ERR("test already running\n");
		return -1;
	}

	ret = wlan_sta_state(&state);
	LP_LOG_INFO("wlan sta ret = %d, state = %d\n", ret, state);
	if (ret != 0 || state != WLAN_STA_STATE_CONNECTED) {
		LP_LOG_ERR("wlan not connected\n");
		return -1;
	}

	while (g_sockfd < 0 && retry_count < CONNECT_MAX_RETRY) {
		g_sockfd = tcp_stress_connect();
		if (g_sockfd < 0) {
			retry_count++;
			LP_LOG_INFO("connect retry %d/%d\n", retry_count, CONNECT_MAX_RETRY);
			sleep(1);
		}
	}

	if (g_sockfd < 0) {
		LP_LOG_ERR("failed to connect after %d retries\n", CONNECT_MAX_RETRY);
		return -1;
	}

	g_send_total = 0;
	g_recv_total = 0;
	g_send_err_count = 0;
	g_recv_err_count = 0;
	g_running = true;

	g_send_thread = hal_thread_create(tcp_stress_send_thread,
		NULL,
		"tcp_stress_send",
		SEND_THREAD_STACK_SIZE,
		THREAD_PRIORITY);
	if (!g_send_thread) {
		LP_LOG_ERR("send thread create error\n");
		goto err_close;
	}

	g_recv_thread = hal_thread_create(tcp_stress_recv_thread,
		NULL,
		"tcp_stress_recv",
		RECV_THREAD_STACK_SIZE,
		THREAD_PRIORITY);
	if (!g_recv_thread) {
		LP_LOG_ERR("recv thread create error\n");
		goto err_stop_send;
	}

	hal_thread_start(g_send_thread);
	hal_thread_start(g_recv_thread);

	LP_LOG_INFO("tcp stress test started (send ~%d KB/s)\n", g_send_rate_kbps);
	return 0;

err_stop_send:
	hal_thread_stop(g_send_thread);
	g_send_thread = NULL;
err_close:
	g_running = false;
	close(g_sockfd);
	g_sockfd = -1;
	return -1;
}

static int tcp_stress_stop(void)
{
	if (!g_running) {
		LP_LOG_INFO("test not running\n");
		return 0;
	}

	g_running = false;

	if (g_sockfd >= 0) {
		close(g_sockfd);
		g_sockfd = -1;
	}

	LP_LOG_INFO("tcp stress test stopped, send_total: %lld, recv_total: %lld, "
		"send_err: %d, recv_err: %d\n",
		g_send_total, g_recv_total, g_send_err_count, g_recv_err_count);

	return 0;
}

static int cmd_tcp_stress(int argc, char **argv)
{
	if (argc < 2) {
		LP_LOG_INFO("Usage: tcp_stress <start|stop> [options]\n");
		LP_LOG_INFO("  tcp_stress start [-s <server_ip>] [-p <port>] [-r <rate_kbps>]\n");
		LP_LOG_INFO("  tcp_stress stop\n");
		return -1;
	}

	if (strcmp(argv[1], "start") == 0) {
		return tcp_stress_start(argc - 1, argv + 1);
	} else if (strcmp(argv[1], "stop") == 0) {
		return tcp_stress_stop();
	} else {
		LP_LOG_INFO("Unknown command: %s\n", argv[1]);
		LP_LOG_INFO("Usage: tcp_stress <start|stop>\n");
		return -1;
	}
}

FINSH_FUNCTION_EXPORT_CMD(cmd_tcp_stress, tcp_stress, tcp stress test: tcp_stress start/stop)
