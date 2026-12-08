/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */


#ifdef CONFIG_COMPONENTS_BT_PM
#include "bt_pm.h"
#include "pm_suspend.h"
#include "pm_wakelock.h"
#include "pm_devops.h"
#include "stdio.h"

#define BT_PM_ERROR_LEVEL   0
#define BT_PM_WARNING_LEVEL 1
#define BT_PM_DEBUG_LEVEL 2
#define BT_PM_INFO_LEVEL 3

#define BT_PM_ERROR(format, ...) do { \
        if (CONFIG_BT_PM_LOG_LEVEL >= BT_PM_ERROR_LEVEL) { \
            printf("[bt_pm_err]" format, ##__VA_ARGS__); \
        }\
    } while(0);

#define BT_PM_WARNING(format, ...) do { \
            if (CONFIG_BT_PM_LOG_LEVEL >= BT_PM_WARNING_LEVEL) { \
                printf("[bt_pm_warn]" format, ##__VA_ARGS__); \
            } \
        } while(0);

#define BT_PM_DEBUG(format, ...) do { \
            if (CONFIG_BT_PM_LOG_LEVEL >= BT_PM_DEBUG_LEVEL) { \
                printf("[bt_pm_debug]" format, ##__VA_ARGS__); \
            }\
        } while(0);

#define BT_PM_INFO(format, ...) do { \
            if (CONFIG_BT_PM_LOG_LEVEL >= BT_PM_INFO_LEVEL) { \
                printf("[bt_pm_info]" format, ##__VA_ARGS__); \
            } \
        } while(0);\

static int bt_pm_suspend(struct pm_device *dev, suspend_mode_t mode)
{
    switch (mode) {
    case PM_MODE_SLEEP:
    case PM_MODE_STANDBY:
    case PM_MODE_HIBERNATION:
        BT_PM_INFO("bt host suspend\n");
        break;
    default:
        break;
    }
    return 0;
}

static int bt_pm_resume(struct pm_device *dev, suspend_mode_t mode)
{
    (void)mode;
     BT_PM_INFO("bt host resume\n");
    return 0;
}

static struct pm_devops bt_host_devops = {
    .suspend = bt_pm_suspend,
    .resume = bt_pm_resume,
};

static struct pm_device bt_host_dev = {
    .name = "bt",
    .ops = &bt_host_devops,
};

static struct wakelock bt_pm_wakelock = {
    .name = "bt_host_wakelock",
    .ref = 0,
};

void bt_pm_lock(void)
{
    pm_wakelocks_acquire(&bt_pm_wakelock, PM_WL_TYPE_WAIT_INC, OS_WAIT_FOREVER);
}

void bt_pm_unlock(void)
{
    pm_wakelocks_release(&bt_pm_wakelock);
}

void bt_pm_init(void)
{
    pm_devops_register(&bt_host_dev);
}

void bt_pm_deinit(void)
{
    pm_devops_unregister(&bt_host_dev);
}

#endif
