/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#include <hal_osal.h>

void *hal_thread_create(void (*threadfn)(void *data), void *data, const char *namefmt, int stacksize, int priority)
{
    TaskHandle_t pxCreatedTask = NULL;
    BaseType_t ret = 0;;
    ret = xTaskCreate(threadfn, namefmt, stacksize, data, priority, &pxCreatedTask);
    if (ret != pdPASS)
    {
        hal_log_err("create task failed!\n");
    }
    return pxCreatedTask;
}

void *hal_thread_self(void)
{
    return (void *)xTaskGetCurrentTaskHandle();
}

int hal_thread_start(void *thread)
{
    return HAL_OK;
}

int hal_thread_stop(void *thread)
{
    vTaskDelete(thread);
    return HAL_OK;
}

int hal_thread_resume(void *task)
{
    vTaskResume(task);
    return HAL_OK;
}

int hal_thread_suspend(void *task)
{
    vTaskSuspend(task);
    return HAL_OK;
}

int hal_thread_scheduler_is_running(void)
{
	return (xTaskGetSchedulerState() == taskSCHEDULER_RUNNING);
}

int hal_thread_is_in_critical_context(void)
{
    if (hal_interrupt_get_nest() == 0
			&& hal_thread_scheduler_is_running()
			&& !hal_interrupt_is_disable())
    {
        return 0;
    }
    return 1;
}

char *hal_thread_get_name(void *thread)
{
    return pcTaskGetName(thread);
}

int hal_thread_scheduler_suspend(void)
{
    vTaskSuspendAll();
    return HAL_OK;
}

int hal_thread_scheduler_resume(void)
{
    return xTaskResumeAll();
}

uint32_t hal_thread_get_task_num(void)
{
	return (uint32_t)uxTaskGetNumberOfTasks();
}

uint32_t hal_thread_get_suspend_status(hal_thread_suspend_t *status, uint32_t num)
{
	uint32_t i;
	TaskStatus_t *task_status;
	uint32_t rtask_num;

	if (status == NULL || num == 0) {
		hal_log_err("hal thread suspend status param err\n");
		return 0;
	}

	task_status = (TaskStatus_t *)hal_malloc(sizeof(*task_status) * num);
	if (task_status == NULL) {
		hal_log_err("hal thread suspend status malloc fail\n");
		return 0;
	}
	rtask_num = uxTaskGetSystemState(task_status, num, NULL);
	for (i = 0; i < rtask_num; i++) {
		status[i].thread = task_status[i].xHandle;
		if (task_status[i].eCurrentState == eRunning ||
			task_status[i].eCurrentState == eReady ||
			task_status[i].eCurrentState == eBlocked) {
			status[i].allow_suspend = 1;
		} else {
			status[i].allow_suspend = 0;
		}
	}
	hal_free(task_status);
	return rtask_num;
}

