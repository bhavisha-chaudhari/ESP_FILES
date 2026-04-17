#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"
#include "esp_random.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_log.h"
#include "nvs_flash.h"
#include "esp_netif.h"
#include "mqtt_client.h"
#include "driver/gpio.h"
#include "gpio_driver.h"
#include "cJSON.h"

/* WiFi Credentials */
#define WIFI_SSID "Galaxy J80173"
#define WIFI_PASS "bhavisha@1996"

static const char *TAG = "APP";

/* MQTT Handle */
esp_mqtt_client_handle_t mqtt_client;

/* ---------------- SENSOR TASK ---------------- */

void sensor_publish_task(void *pvParameters)
{
    char data[100]; // Buffer to hold JSON formatted sensor data

    while (1)
    {
        /* Simulated Sensor Data */
        int temperature = esp_random() % 40;  // Simulate temperature between 0-39°C
        int humidity = esp_random() % 100;    // Simulate humidity between 0-99%

        // Format sensor data as JSON
        sprintf(data, "{\"temperature\":%d,\"humidity\":%d}", temperature, humidity);

        ESP_LOGI(TAG, "Publishing Sensor Data: %s", data); // Log the data being published

        esp_mqtt_client_publish(mqtt_client,"esp32/sensor", data, 0, 1, 0); // Publish to MQTT topic

        vTaskDelay(pdMS_TO_TICKS(5000)); // Delay for 5 seconds before publishing next data
    }
}

/* ---------------- MQTT EVENT HANDLER ---------------- */

static void mqtt_event_handler(void *handler_args, esp_event_base_t base, int32_t event_id, void *event_data)
{
    esp_mqtt_event_handle_t event = event_data;

    switch (event_id)
    {
        case MQTT_EVENT_CONNECTED:

        ESP_LOGI(TAG,"MQTT Connected");

        /* Subscribe to control topic */
        esp_mqtt_client_subscribe(mqtt_client,"bhavisha/esp32/control",0);
        
        /* Publish initial state to control topic */
        esp_mqtt_client_publish(mqtt_client,"bhavisha/esp32/control","{\"red\":false,\"green\":false,\"blue\":true,\"buzzer\":true}", 0,1,0);

        /* Start Sensor Task */
        xTaskCreate(sensor_publish_task, "sensor_task", 4096, NULL, 5, NULL);  

        break;

        case MQTT_EVENT_DATA:

            ESP_LOGI(TAG,"Topic: %.*s", event->topic_len, event->topic); // Log the topic of the received message
            ESP_LOGI(TAG,"Data: %.*s", event->data_len, event->data);   // Log the data of the received message
            {
                /* Parse the received JSON data */
                if (strncmp(event ->data, "ON" , event->data_len) == 0) 
                {
                    gpio_set_level(LED_PIN1, 1);
                }
                else if (strncmp(event ->data, "OFF" , event->data_len) == 0)
                {
                    gpio_set_level(LED_PIN1, 0);
                }
            }

            break;

        case MQTT_EVENT_DISCONNECTED:
            ESP_LOGI(TAG, "MQTT Disconnected");
            break;

        default:
            break;
    }
}

/* ---------------- START MQTT ---------------- */

static void mqtt_app_start(void)
{
    /* MQTT Client Configuration */
    esp_mqtt_client_config_t mqtt_cfg = {
    .broker.address.uri = "mqtt://broker.hivemq.com", // Public MQTT broker URI
    .credentials.client_id = "ESP32_Device_01"        // Unique client ID for MQTT connection
   };
    
    mqtt_client = esp_mqtt_client_init(&mqtt_cfg);  // Initialize MQTT client with the specified configuration

    /* Register MQTT event handler for all MQTT events */
    esp_mqtt_client_register_event(mqtt_client, ESP_EVENT_ANY_ID, mqtt_event_handler, NULL);

    esp_mqtt_client_start(mqtt_client);
}

/* ---------------- WIFI EVENT HANDLER ---------------- */
static void wifi_event_handler(void *arg, esp_event_base_t event_base, int32_t event_id, void *event_data)
{
    /* Handle WiFi events */
    if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_START)
    {
        ESP_LOGI(TAG, "Connecting to WiFi...");
        esp_wifi_connect();
    }

    /* Handle WiFi disconnection event and attempt to reconnect */
    else if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED)
    {
        ESP_LOGI(TAG, "WiFi disconnected, retrying...");
        esp_wifi_connect();
    }

    /* Handle successful WiFi connection event and log the assigned IP address */
    else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP)
    {
        ip_event_got_ip_t *event = (ip_event_got_ip_t *)event_data;

        ESP_LOGI(TAG, "WiFi Connected");
        ESP_LOGI(TAG, "IP Address: " IPSTR, IP2STR(&event->ip_info.ip));

        mqtt_app_start();
    }
}

/* ---------------- WIFI INIT ---------------- */

void wifi_init(void)
{
    esp_netif_init();                                           // Initialize the TCP/IP stack

    esp_event_loop_create_default();                           // Create the default event loop

    esp_netif_create_default_wifi_sta();                       // Create default WiFi station network interface

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();

    esp_wifi_init(&cfg);

    /* Register WiFi event handler for all WiFi events */
    esp_event_handler_instance_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &wifi_event_handler, NULL, NULL);

    /* Register IP event handler for successful IP acquisition event */
    esp_event_handler_instance_register(IP_EVENT, IP_EVENT_STA_GOT_IP, &wifi_event_handler, NULL, NULL);

    wifi_config_t wifi_config =
    {
        .sta =
        {
            .ssid = WIFI_SSID,
            .password = WIFI_PASS,
        },
    };

    esp_wifi_set_mode(WIFI_MODE_STA);    // Set WiFi mode to station

    esp_wifi_set_config(WIFI_IF_STA,   
                        &wifi_config); 

    esp_wifi_start();
}
