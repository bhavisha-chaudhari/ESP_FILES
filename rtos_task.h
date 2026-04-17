#ifndef RTOS_TASK_H
#define RTOS_TASK_H

#define LED_GPIO 4
#define BUTTON_GPIO 37                     

void rtos_tasks_init(void);                 // Initialize tasks

void SenderTask(void *pvParameters);        // Task to send data to queue
void ReceiverTask(void *pvParameters);      // Task to receive data from queue and print it

void Task_Wait(void *pvParameter);          // Task to wait for signal from Task_Give and print message when signal is received
void Task_Give(void *pvParameter);          // Task to give signal to Task_Wait every 2 seconds and print message before giving signal

void ButtonTask(void *arg);                 // Task to wait for button press signal from ISR and print message when button is pressed, also toggles LED state

void task1(void *arg);                      // Task to print "Hello ESP32-S3" every second, using mutex to protect printf and allow other task to run   
void task2(void *arg);                      // Task to print "Hello ESP32" every second, using mutex to protect printf and allow other task to run

void LedTask1(void *arg);                   // Task to toggle LED every 500ms, using mutex to protect printf and allow other task to run
void LedTask2(void *arg);                   // Task to toggle LED every 200ms, using mutex to protect printf and allow other task to run    

#endif