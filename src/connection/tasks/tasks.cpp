#include "tasks.hpp"

#include <Arduino.h>
#include <WiFi.h>
#include <time.h>

#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <freertos/semphr.h>

#include "connection/mqtt/mqtt.hpp"

#include "app/env.hpp"
#include "app/globals/queue/queue.hpp"
#include "app/globals/semaphore/semaphore.hpp"
#include "app/globals/events/events.hpp"
#include "app/globals/types/types.hpp"

using namespace app::globals;
using namespace app::globals::types;

namespace connection::tasks {

    void set_time_using_ntp(void* pvParameters) {

        struct tm timeinfo;

        xEventGroupWaitBits(
            events::get_system_events(),
            IS_WIFI_ALIVE_BIT,
            pdFALSE,
            pdTRUE,
            portMAX_DELAY
        );
        
        xSemaphoreTake(semaphore::get_wifi_mutex(), portMAX_DELAY);

        configTime(
            GMT_OFFSET,
            DAYLIGHT_OFFSET,
            NTP_SERVER
        );

        xSemaphoreGive(semaphore::get_wifi_mutex());

        getLocalTime(&timeinfo);
        Serial.println(&timeinfo, "%A, %B %d %Y %H:%M:%S");

        vTaskDelete(NULL);

    }

    void send_data_to_server(void* pvParameters) {

        PubSubClient* client = mqtt::get_client();
        SendToServerItem item;

        char buffer[32];

        while (true) {

            xQueueReceive(
                queue::get_send_to_server_queue(), 
                &item, 
                portMAX_DELAY
            );

            EventBits_t bits = xEventGroupGetBits(events::get_system_events());

            bool is_connected = (bits & IS_CONNECTED_BITS) == IS_CONNECTED_BITS;

            if (!is_connected) {
                if (item.type == CONSUME) {
                    xQueueSend(
                        queue::get_save_to_flash_queue(), 
                        &item.value, 
                        portMAX_DELAY
                    );
                }
                continue; 
            }

            snprintf(
                buffer, 
                sizeof(buffer), 
                "{\"value\": %.3f}", 
                item.value
            );

            xSemaphoreTake(semaphore::get_wifi_mutex(), portMAX_DELAY);

            if (item.type == CONSUME) {
                client->publish(MQTT_CONSUME_TOPIC, buffer);
            }

            if (item.type == TEMPERATURE) {
                client->publish(MQTT_TEMPERATURE_TOPIC, buffer);
            }

            xSemaphoreGive(semaphore::get_wifi_mutex());
        
        }

    }

    void test_publish_mqtt(void* pvParameters) {

        SendToServerItem item;

        while (true) {

            xEventGroupWaitBits(
                events::get_system_events(),
                IS_CONNECTED_BITS,
                pdFALSE,
                pdTRUE,
                portMAX_DELAY
            );

            item.value = static_cast<float>(rand() %  100);

            item.type = (rand() % 2) ? CONSUME : TEMPERATURE;

            Serial.print("Sending ");

            if (item.type == CONSUME) {
                Serial.print("CONSUME: ");
                Serial.print(item.value);
                Serial.print(" L to ");
                Serial.println(MQTT_CONSUME_TOPIC);
            }

            if (item.type == TEMPERATURE) {
                Serial.print("TEMPERATURE: ");
                Serial.print(item.value);
                Serial.print(" *C to ");
                Serial.println(MQTT_TEMPERATURE_TOPIC);
            }

            xQueueSend(
                queue::get_send_to_server_queue(),
                &item,
                portMAX_DELAY
            );

            vTaskDelay(pdMS_TO_TICKS(2500));
        }
    }

    void keep_mqtt_alive(void* pvParameters) {

        PubSubClient* client = connection::mqtt::get_client();

        while (true) {

            xEventGroupWaitBits(
                events::get_system_events(),
                IS_WIFI_ALIVE_BIT,
                pdFALSE,
                pdTRUE,
                portMAX_DELAY
            );

            xSemaphoreTake(semaphore::get_wifi_mutex(), portMAX_DELAY);

            if (!client->connected()) {

                xEventGroupClearBits(
                    events::get_system_events(),
                    IS_MQTT_ALIVE_BIT
                );

                if (!client->connect(MQTT_CLIENT_ID)) {

                    Serial.println("MQTT failed");

                    xSemaphoreGive(semaphore::get_wifi_mutex());
                    vTaskDelay(pdMS_TO_TICKS(1000));

                    continue;

                }

                Serial.println("MQTT connected");

                client->subscribe(MQTT_FILTER_TOPIC);

                xEventGroupSetBits(
                    events::get_system_events(),
                    IS_MQTT_ALIVE_BIT
                );

            }

            client->loop();

            xSemaphoreGive(semaphore::get_wifi_mutex());

            vTaskDelay(pdMS_TO_TICKS(50));

        }

    }

    void keep_wifi_alive(void* pvParameters) {

        unsigned long start_attempt_time;

        while (true) {

            xSemaphoreTake(semaphore::get_wifi_mutex(), portMAX_DELAY);

            if (WiFi.status() == WL_CONNECTED) {

                xSemaphoreGive(semaphore::get_wifi_mutex());
                vTaskDelay(pdMS_TO_TICKS(1000));

                continue;

            }

            xEventGroupClearBits(
                events::get_system_events(),
                IS_WIFI_ALIVE_BIT
            );

            WiFi.mode(WIFI_STA);
            WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

            start_attempt_time = millis();

            while (
                WiFi.status() != WL_CONNECTED && 
                millis() - start_attempt_time < WIFI_TIMEOUT_MS
            ) {
                vTaskDelay(pdMS_TO_TICKS(100));
            }

            if (WiFi.status() != WL_CONNECTED) {
                
                xSemaphoreGive(semaphore::get_wifi_mutex());
                vTaskDelay(pdMS_TO_TICKS(5000));

                continue;
            
            } 

            xEventGroupSetBits(
                events::get_system_events(),
                IS_WIFI_ALIVE_BIT
            );

            xSemaphoreGive(semaphore::get_wifi_mutex());

        }

    }

}
