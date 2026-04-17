#ifndef GPIO_DRIVER_H
#define GPIO_DRIVER_H

/*......GPIO PIN DEFINITIONS (DEFINED ONCE)......*/

#define LED1_PIN 4          // GPIO pin for LED1
#define LED2_PIN 5          // GPIO pin for LED2
#define BUTTON_PIN 37       // GPIO pin for Push Button 

void led_blink_init(void);           
void button_polling_init(void);
void button_isr_init(void);
void pulse_generation_init(void);
void gpio_task1(void *pvParameters);
void gpio_task2(void *pvParameters);

#endif
