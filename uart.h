#ifndef UART_H
#define UART_H

#include <stdint.h>
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"
#include <string.h>
#include "esp_log.h"
#include "sdkconfig.h"
#include "config.h"
#include "gpio_driver.h"
#include "esp_system.h"

#define UART_PORT UART_NUM_1
#define UART_TX_PIN 43
#define UART_RX_PIN 44
#define UART_BAUD_RATE 115200

#define LED_PIN 4

void uart_init(void);
void uart_send_string(const char *data);
void uart_receive_task(void *arg);

#endif