#include <stdio.h>
#include "rtos_task.h"
#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOSConfig.h"

/* ---------------- RTOS Handles ---------------- */
QueueHandle_t myQueue;             // Queue for inter-task communication
SemaphoreHandle_t binarySem;       // Binary semaphore (signal between tasks)
SemaphoreHandle_t buttonSem;       // Semaphore for button interrupt
SemaphoreHandle_t mutex;           // Mutex for protecting shared resources

/* -------------------QUEUE DEMO----------------- */
void SenderTask(void *pvParameters)
{
    int value = 10;  // Initial value to send to queue

    while (1)
    {
        xQueueSend(myQueue, &value, portMAX_DELAY); // Send data to queue
        value++;
        vTaskDelay(pdMS_TO_TICKS(1000));            // 1 second delay
    }
}

/* Receives data from queue and prints it safely using mutex*/
void ReceiverTask(void *pvParameters)
{
    int receivedValue;  // Variable to hold received value from queue

    while (1)
    {
        if (xQueueReceive(myQueue, &receivedValue, portMAX_DELAY))  // Wait for data from queue
        {
            xSemaphoreTake(mutex, portMAX_DELAY);                   // Protect shared resource (printf)
            printf("Queue Received: %d\n", receivedValue);          // Print received value
            xSemaphoreGive(mutex);                                  // Release mutex after printing
        }   
    }
}

/*------------BINARY SEMAPHORE DEMO------------*/
void Task_Wait(void *pvParameter)
{
    while (1)
    {
        if (xSemaphoreTake(binarySem, portMAX_DELAY))   // Wait for signal from Task_Give
        {
            printf("Task_wait: signal Received\n");     // Print message when signal is received
        }
    }
}

// Task that gives signal to Task_Wait every 2 seconds
void Task_Give(void *pvParameter)   
{
    while (1)
    {
        vTaskDelay(pdMS_TO_TICKS(2000));        // Delay for 2 seconds
        printf("Task_Give: Giving signal\n");   // Print message before giving signal to Task_Wait
        xSemaphoreGive(binarySem);              // Send signal to Task_Wait to unblock it    
    }
}

/*-------BUTTON INTERRUPT + SEMAPHORE---------*/       
static void IRAM_ATTR button_isr_handler(void *arg)  
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;  // Variable to check if a higher priority task was woken by the ISR

    xSemaphoreGiveFromISR(buttonSem, &xHigherPriorityTaskWoken); 

    // If a higher priority task was woken, yield to it immediately
    if (xHigherPriorityTaskWoken)   
        portYIELD_FROM_ISR();   
}

// Task to handle button press events signaled by the ISR
void ButtonTask(void *arg)  
{
    while (1)
    {
        // Wait for button press signal from ISR
        if (xSemaphoreTake(buttonSem, portMAX_DELAY))
        {
            printf("Button Pressed\n");  // Print message when button is pressed

            // Toggle LED state
            gpio_set_level(LED_GPIO, !gpio_get_level(LED_GPIO));
        }
    }
}

/*------------- MUTEX DEMO (PRINT) -------------*/
void task1(void *arg)
{
    while (1)
    {
        xSemaphoreTake(mutex, portMAX_DELAY);  
        printf("Hello ESP32-S3\n");
        vTaskDelay(pdMS_TO_TICKS(1000)); 
        xSemaphoreGive(mutex);  // Release mutex after printing

        vTaskDelay(pdMS_TO_TICKS(500));  // Short delay before next print to allow other task to run
    }
}

// Another task that also prints messages, demonstrating mutex protection for shared resource (printf)
void task2(void *arg)
{
    while (1)
    {
        xSemaphoreTake(mutex, portMAX_DELAY); 
        printf("Hello ESP32\n");
        vTaskDelay(pdMS_TO_TICKS(1000));
        xSemaphoreGive(mutex);

        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

/*-----------------LED CONTROL USING MUTEX--------------------*/
void LedTask1(void *arg)
{
    while (1)
    {
        xSemaphoreTake(mutex, portMAX_DELAY);

        gpio_set_level(LED_GPIO, 1);     // Turn LED ON
        printf("Task1: LED ON\n");
        vTaskDelay(pdMS_TO_TICKS(500));   

        gpio_set_level(LED_GPIO, 0);    // Turn LED OFF
        printf("Task1: LED OFF\n");

        xSemaphoreGive(mutex);

        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void LedTask2(void *arg)
{
    while (1)
    {
        xSemaphoreTake(mutex, portMAX_DELAY);

        gpio_set_level(LED_GPIO, 1);
        printf("Task2: LED ON\n");
        vTaskDelay(pdMS_TO_TICKS(200));

        gpio_set_level(LED_GPIO, 0);
        printf("Task2: LED OFF\n");

        xSemaphoreGive(mutex);

        vTaskDelay(pdMS_TO_TICKS(800));
    }
}

/* ----------- RTOS INITIALIZATION------------- */
void rtos_tasks_init(void)
{
    /* Create RTOS objects */
    myQueue   = xQueueCreate(5, sizeof(int));    // Create a queue that can hold 5 integers
    binarySem = xSemaphoreCreateBinary();       // Binary semaphore for signaling between Task_Give and Task_Wait
    buttonSem = xSemaphoreCreateBinary();       // Semaphore for button ISR to signal button press events
    mutex     = xSemaphoreCreateMutex();        // Mutex to protect shared resources (like printf) from concurrent access by multiple tasks

    /* ---------------- LED GPIO Configuration ---------------- */
    gpio_set_direction(LED_GPIO, GPIO_MODE_OUTPUT);

    /* ---------------- Button GPIO Configuration ---------------- */
    gpio_config_t btn_conf = {
        .pin_bit_mask = (1ULL << BUTTON_GPIO),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .intr_type = GPIO_INTR_NEGEDGE,
    };

    gpio_config(&btn_conf);

    /* Enable interrupt service for GPIO */
    gpio_install_isr_service(0);

    /* Attach ISR handler to button GPIO */
    gpio_isr_handler_add(BUTTON_GPIO, button_isr_handler, NULL);
}