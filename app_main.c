#include "nvs_flash.h"
#include "wifi_manager.h"
#include "mqtt_client.h"
#include "driver/gpio.h"
#include "gpio_driver.h"

void app_main(void)
{
    nvs_flash_init();

    gpio_reset_pin(LED1_PIN);
    gpio_set_direction(LED1_PIN, GPIO_MODE_OUTPUT);

    wifi_manager_init();
}


/*#include "wifi_manager.h"

void app_main(void)
{
    wifi_manager_init();
}


#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "rtos_task.h"

void app_main(void)
{
    rtos_tasks_init();

    xTaskCreate(SenderTask, "SenderTask", 2048, NULL, 5, NULL);      // Create SenderTask
    xTaskCreate(ReceiverTask, "ReceiverTask", 2048, NULL, 5, NULL);  // Create ReceiverTask

    xTaskCreate(Task_Wait, "Task_Wait", 2048, NULL, 5, NULL);       // Create Task_Wait
    xTaskCreate(Task_Give, "Task_Give", 2048, NULL, 5, NULL);       // Create Task_Give

    xTaskCreate(ButtonTask, "ButtonTask", 2048, NULL, 5, NULL);     // Create ButtonTask

    xTaskCreate(task1, "task1", 2048, NULL, 5, NULL);               // Create task1
    xTaskCreate(task2, "task2", 2048, NULL, 5, NULL);               // Create task2 

    xTaskCreate(LedTask1, "LedTask1", 2048, NULL, 5, NULL);         // Create LedTask1
    xTaskCreate(LedTask2, "LedTask2", 2048, NULL, 5, NULL);         // Create LedTask2

     while(1) {
        vTaskDelay(pdMS_TO_TICKS(1000));  // Delay for 1 second
    }
}*/