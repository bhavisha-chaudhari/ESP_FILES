#include "sdkconfig.h"
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_rom_sys.h"
#include "driver/gpio.h"
#include "gpio_driver.h"

/*.......GPIO DRIVER IMPLEMENTATION.............*/
#ifndef CONFIG_FREERTOS_HZ
#define CONFIG_FREERTOS_HZ 1000  // Default tick rate if not defined
#endif

/*.......LED BLINK (Polling / Delay)........*/

void led_blink_init(void)
{
    gpio_reset_pin(LED1_PIN);                          // Reset LED1 pin to default state
    gpio_set_direction(LED1_PIN, GPIO_MODE_OUTPUT);   // Set LED1 pin as output

    while (1)
    {
        gpio_set_level(LED1_PIN, 1);        // Turn LED1 ON
        vTaskDelay(pdMS_TO_TICKS(500));

        gpio_set_level(LED1_PIN, 0);        // Turn LED1 OFF
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

/*..............PUSH BUTTON (Polling)...............*/

void button_polling_init(void)
{
    gpio_set_direction(LED2_PIN, GPIO_MODE_OUTPUT);     // Set LED2 pin as output
    gpio_set_direction(BUTTON_PIN, GPIO_MODE_INPUT);    // Set BUTTON pin as input
    gpio_pullup_en(BUTTON_PIN);

    while (1)
    {
        // Active low button: when pressed, the pin reads 0, otherwise it reads 1
        if (gpio_get_level(BUTTON_PIN) == 0)    // Check if button is pressed (active low)
            gpio_set_level(LED2_PIN, 1);        // Turn LED2 ON
        else
            gpio_set_level(LED2_PIN, 0);        // Turn LED2 OFF    

        vTaskDelay(pdMS_TO_TICKS(10));          
    }
}

/*..............BUTTON INTERRUPT (ISR)..............*/

static volatile int led_state = 0;  // Variable to keep track of LED state (0 = OFF, 1 = ON)

static void IRAM_ATTR button_isr_handler(void *arg)  // Interrupt Service Routine (ISR) for button press
{
    led_state = !led_state;                          // Toggle LED state
    gpio_set_level(LED2_PIN, led_state);            // Set LED2 to the new state
}

/*..............BUTTON INTERRUPT (ISR) SETUP)..............*/
void button_isr_init(void)
{
    gpio_set_direction(LED2_PIN, GPIO_MODE_OUTPUT);             // Set LED2 pin as output
    gpio_set_direction(BUTTON_PIN, GPIO_MODE_INPUT);            // Set BUTTON pin as input
    gpio_pullup_en(BUTTON_PIN);                                 // Enable pull-up resistor for BUTTON pin
    gpio_set_intr_type(BUTTON_PIN, GPIO_INTR_NEGEDGE);         // Configure interrupt on falling edge (active low button)

    gpio_install_isr_service(0);                                    // Install GPIO ISR service with default configuration
    gpio_isr_handler_add(BUTTON_PIN, button_isr_handler, NULL);     // Add ISR handler for the button pin

    while (1)
    {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

/*................PULSE GENERATION.................*/

void pulse_generation_init(void)
{
    gpio_set_direction(LED1_PIN, GPIO_MODE_OUTPUT);     // Set LED1 pin as output
    gpio_set_direction(LED2_PIN, GPIO_MODE_OUTPUT);     // Set LED2 pin as output

    while (1)
    {
        gpio_set_level(LED1_PIN, 1);    // Turn LED1 ON
        gpio_set_level(LED2_PIN, 0);    // Turn LED2 OFF
        esp_rom_delay_us(20000);        // Delay for 20 milliseconds (20000 microseconds)

        gpio_set_level(LED1_PIN, 0);    // Turn LED1 OFF
        gpio_set_level(LED2_PIN, 1);    // Turn LED2 ON
        esp_rom_delay_us(20000);        // Delay for 20 milliseconds (20000 microseconds)
    }
}

/*.............GPIO TASK CREATE.............*/

// ---------------- Task 1 Function ---------------- //
void gpio_task1(void *pvParameters)
{
    // gpio_reset_pin(LED1_PIN);
    gpio_set_direction(LED1_PIN, GPIO_MODE_OUTPUT);

    while (1)
    {
        gpio_set_level(LED1_PIN, 1);
        vTaskDelay(pdMS_TO_TICKS(500));

        gpio_set_level(LED1_PIN, 0);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

// ---------------- Task 2 Function ---------------- //
void gpio_task2(void *pvParameters)
{
    // gpio_reset_pin(LED2_PIN);
    gpio_set_direction(LED2_PIN, GPIO_MODE_OUTPUT);

    while (1)
    {
        gpio_set_level(LED2_PIN, 1);
        vTaskDelay(pdMS_TO_TICKS(500));

        gpio_set_level(LED2_PIN, 0);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}
