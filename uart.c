#include "uart.h"
#include "driver/gpio.h"

static const char *TAG = "UART_SHELL";

static const char *correct_password = "1234";
static int access_granted = 0;

// ---------------- UART INIT ---------------- //
void uart_init(void)
{
    uart_config_t uart_config = {
        .baud_rate = UART_BAUD_RATE,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT};

    uart_param_config(UART_PORT, &uart_config);
    uart_set_pin(UART_PORT, UART_TX_PIN, UART_RX_PIN,
                 UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);
    uart_driver_install(UART_PORT, 1024, 1024, 0, NULL, 0);

    gpio_reset_pin(LED_PIN);
    gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);
    gpio_set_level(LED_PIN, 0);

    ESP_LOGI(TAG, "UART Shell Ready");
    uart_write_bytes(UART_PORT, "Enter Password:\r\n", 17);
}

// ---------------- SEND STRING ---------------- //
void uart_send_string(const char *data)
{
    uart_write_bytes(UART_PORT, data, strlen(data));
}

// ---------------- COMMAND HANDLER ---------------- //
void process_command(char *cmd)
{
    char *token = strtok(cmd, " ");

    if (token == NULL)
        return;

    // ---- LED COMMAND ---- //
    if (strcmp(token, "led") == 0)
    {
        char *param = strtok(NULL, " ");

        if (param == NULL)
        {
            uart_send_string("Usage: led on/off/blink <ms>\r\n");
            return;
        }

        if (strcmp(param, "on") == 0)
        {
            gpio_set_level(LED_PIN, 1);
            uart_send_string("LED ON\r\n");
        }
        else if (strcmp(param, "off") == 0)
        {
            gpio_set_level(LED_PIN, 0);
            uart_send_string("LED OFF\r\n");
        }
        else if (strcmp(param, "blink") == 0)
        {
            char *delay_str = strtok(NULL, " ");
            if (delay_str)
            {
                int delay_ms = atoi(delay_str);
                gpio_set_level(LED_PIN, 1);
                vTaskDelay(pdMS_TO_TICKS(delay_ms));
                gpio_set_level(LED_PIN, 0);
                uart_send_string("LED Blinked\r\n");
            }
        }
    }

    // ---- STATUS COMMAND ---- //
    else if (strcmp(token, "status") == 0)
    {
        uart_send_string("System OK\r\n");
    }

    // ---- HELP COMMAND ---- //
    else if (strcmp(token, "help") == 0)
    {
        uart_send_string(
            "Available Commands:\r\n"
            "led on\r\n"
            "led off\r\n"
            "led blink <ms>\r\n"
            "status\r\n");
    }

    else
    {
        uart_send_string("Unknown Command\r\n");
    }
}

// ---------------- UART RX TASK ---------------- //
void uart_receive_task(void *arg)
{
    uint8_t data[128];

    while (1)
    {
        int len = uart_read_bytes(UART_PORT, data, sizeof(data) - 1,
                                  pdMS_TO_TICKS(1000));

        if (len > 0)
        {
            data[len] = '\0';

            char *newline = strchr((char *)data, '\r');
            if (newline)
                *newline = '\0';

            newline = strchr((char *)data, '\n');
            if (newline)
                *newline = '\0';

            ESP_LOGI(TAG, "RX: %s", data);

            if (!access_granted)
            {
                if (strcmp((char *)data, correct_password) == 0)
                {
                    access_granted = 1;
                    uart_send_string("Access Granted! Welcome Bhavisha Chaudhari!\r\nType help\r\n");
                }
                else
                {
                    uart_send_string("Wrong Password\r\n");
                }
            }
            else
            {
                process_command((char *)data);
            }
        }
    }
}