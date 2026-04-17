#include "wifi_manager.h"
#include "lwip/sockets.h"
#include "lwip/netdb.h"

#define WIFI_SSID "Galaxy J80173"
#define WIFI_PASS "bhavisha@1996"
#define MAX_RETRY 5

/* TCP server */
#define TCP_SERVER_IP "93.184.216.34"  
#define TCP_SERVER_PORT 80

static const char *TAG = "wifi_manager";

static int retry_count = 0;
static bool wifi_connected = false;

/* TCP client task */
static void tcp_client_task(void *pvParameters)
{
    while (1)
    {
        if (wifi_connected)
        {
            struct sockaddr_in dest_addr;
            dest_addr.sin_addr.s_addr = inet_addr(TCP_SERVER_IP);
            dest_addr.sin_family = AF_INET;
            dest_addr.sin_port = htons(TCP_SERVER_PORT);

            int sock = socket(AF_INET, SOCK_STREAM, 0);

            if (sock < 0)
            {
                ESP_LOGE(TAG, "Unable to create socket");
                vTaskDelay(pdMS_TO_TICKS(5000));
                continue;
            }

            ESP_LOGI(TAG, "Socket created");

            int err = connect(sock, (struct sockaddr *)&dest_addr, sizeof(dest_addr));

            if (err != 0)
            {
                ESP_LOGE(TAG, "Socket unable to connect");
                close(sock);
                vTaskDelay(pdMS_TO_TICKS(5000));
                continue;
}

            ESP_LOGI(TAG, "Successfully connected to TCP server");

            const char *msg = "GET / HTTP/1.0\r\n\r\n";
            send(sock, msg, strlen(msg), 0);

            char rx_buffer[128];
            int len = recv(sock, rx_buffer, sizeof(rx_buffer) - 1, 0);

            if (len > 0)
            {
                rx_buffer[len] = 0;
                ESP_LOGI(TAG, "Received: %s", rx_buffer);
            }

            close(sock);
        }

        vTaskDelay(pdMS_TO_TICKS(10000));
    }
}

/* Event Handler */
static void wifi_event_handler(void *arg, esp_event_base_t event_base, int32_t event_id, void *event_data)
{
    if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_START)
    {
        ESP_LOGI(TAG, "WiFi starting...");
        esp_wifi_connect();
    }

    else if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED)
    {
        wifi_connected = false;

        if (retry_count < MAX_RETRY)
        {
            ESP_LOGI(TAG, "Retrying connection...");
            esp_wifi_connect();
            retry_count++;
        }
        else
        {
            ESP_LOGE(TAG, "WiFi connection failed");
        }
    }

    else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP)
    {
        ip_event_got_ip_t *event = (ip_event_got_ip_t *)event_data;
        ESP_LOGI(TAG, "Got IP: " IPSTR, IP2STR(&event->ip_info.ip));

        wifi_connected = true;
        retry_count = 0;

    }
}

void wifi_manager_init(void)
{
    nvs_flash_init();

    esp_netif_init();

    esp_event_loop_create_default();

    esp_netif_create_default_wifi_sta();

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    esp_wifi_init(&cfg);

    esp_event_handler_instance_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &wifi_event_handler, NULL, NULL);

    esp_event_handler_instance_register(IP_EVENT, IP_EVENT_STA_GOT_IP, &wifi_event_handler, NULL, NULL);

    wifi_config_t wifi_config = {
        .sta = {
            .ssid = WIFI_SSID,
            .password = WIFI_PASS,
        },
    };

    esp_wifi_set_mode(WIFI_MODE_STA);

    esp_wifi_set_config(WIFI_IF_STA, &wifi_config);

    esp_wifi_start();

    xTaskCreate(tcp_client_task, "tcp_client", 4096, NULL, 5, NULL);

    ESP_LOGI(TAG, "WiFi Manager Started");
}

bool wifi_is_connected(void)
{
    return wifi_connected;
}