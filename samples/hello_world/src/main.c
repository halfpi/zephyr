/*
 * Copyright (c) 2012-2014 Wind River Systems, Inc.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdio.h>
#include <zephyr/kernel.h>

/* 创建一个信号量用于产生可见的跟踪事件 */
K_SEM_DEFINE(my_sem, 0, 1);

/* 工作线程函数 */
void worker_thread(void *arg1, void *arg2, void *arg3)
{
	ARG_UNUSED(arg1);
	ARG_UNUSED(arg2);
	ARG_UNUSED(arg3);

	while (1) {
		/* 等待信号量 */
		k_sem_take(&my_sem, K_FOREVER);
		printf("Worker thread received signal!\n");
	}
}

/* 定义工作线程 */
K_THREAD_DEFINE(worker_tid, 1024,
		worker_thread, NULL, NULL, NULL,
		5, 0, 0);

int main(void)
{
	int counter = 0;

	printf("Tracealyzer Test Started! Board: %s\n", CONFIG_BOARD_TARGET);
	printf("RTT is enabled, waiting for Tracealyzer...\n");
	
	/* 等待 1 秒让 Tracealyzer 连接 */
	k_sleep(K_SECONDS(1));
	printf("Starting main loop...\n");

	while (1) {
		/* 打印消息 */
		printf("Main loop iteration %d\n", counter++);
		
		/* 触发信号量（产生线程切换事件）*/
		k_sem_give(&my_sem);
		
		/* 短暂休眠让工作线程运行 */
		k_msleep(10);
		
		/* 主线程休眠 - 缩短到 100ms，增加活动频率 */
		k_sleep(K_MSEC(100));
	}

	return 0;
}
