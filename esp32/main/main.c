#include "ota_system.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include <stdio.h>

void ota_task(void *arg)
{
    printf("OTA TASK START\r\n");

    while (1)
    {
        ota_system_run();
        vTaskDelay(pdMS_TO_TICKS(1));
    }
}

void app_main(void)
{
    printf("APP MAIN START\r\n");

    ota_system_init();

    printf("OTA INIT OK, CREATE TASK\r\n");

    xTaskCreate(
        ota_task,
        "ota_task",
        8192,
        NULL,
        5,
        NULL
    );
}