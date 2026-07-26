#include <assert.h>
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "freertos/event_groups.h"
// #include <pthread.h>

volatile int x, y, tmp1, tmp2;

TaskHandle_t parent;

EventGroupHandle_t eg;
#define CORE0_BIT BIT0
#define CORE1_BIT BIT1

static void t0(void *arg)
{
	(void)arg;

	// __sync_synchronize();
	xEventGroupSync(
        eg,
        CORE0_BIT,
        CORE0_BIT | CORE1_BIT,
        portMAX_DELAY);

    tmp1 = y;
    x = 1;

	xTaskNotifyGive(parent);
	vTaskDelete(NULL);

	// return NULL;
}

static void t1(void *arg)
{
	(void)arg;

	// __sync_synchronize();

	xEventGroupSync(
        eg,
        CORE1_BIT,
        CORE0_BIT | CORE1_BIT,
        portMAX_DELAY);

    tmp2 = x;
	y = 1;
	
	xTaskNotifyGive(parent);
	vTaskDelete(NULL);

	// return NULL;
}

void app_main(void)
{
	eg = xEventGroupCreate();

	while (1) {
		parent = xTaskGetCurrentTaskHandle();

		x = y = tmp1 = tmp2 = 0;

		xTaskCreatePinnedToCore(t0, "c0", 4096, NULL, 0, NULL, 0);
		xTaskCreatePinnedToCore(t1, "c1", 4096, NULL, 0, NULL, 1);

		ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
		ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

		printf("%d %d\n", tmp1, tmp2);
		if (tmp1 == 1 && tmp2 == 1) {
			break;
		}
	}

	// while (1) {
	// 	int res;
	// 	pthread_t thread0, thread1;
	// 	x = y = tmp1 = tmp2 = 0;

	// 	res = pthread_create (&thread0, NULL, t0, NULL);
	// 	assert (res==0);

	// 	res = pthread_create (&thread1, NULL, t1, NULL);
	// 	assert (res==0);

	// 	res = pthread_join (thread1, NULL);
	// 	assert (res==0);

	// 	res = pthread_join (thread0, NULL);
	// 	assert (res==0);

	// 	printf ("%d %d\n", tmp1, tmp2);
	// 	if (tmp1==0 && tmp2==0) break;
	// }
}
