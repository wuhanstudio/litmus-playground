#include <assert.h>
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "freertos/event_groups.h"
// #include <pthread.h>

volatile int A, B, flag;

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

	A = 1;
	B = 1;
	flag = 1;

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

	while (flag==0) { }
		printf ("%d %d\n", A, B);

	xTaskNotifyGive(parent);
	vTaskDelete(NULL);

	// return NULL;
}

void app_main(void)
{
	eg = xEventGroupCreate();

	while (1) {
		parent = xTaskGetCurrentTaskHandle();

		A = B = flag = 0;

		xTaskCreatePinnedToCore(t0, "c0", 4096, NULL, 0, NULL, 0);
		xTaskCreatePinnedToCore(t1, "c1", 4096, NULL, 0, NULL, 0);

		ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
		ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

		if (A == 0 || B == 0) {
			break;
		}
	}
}
