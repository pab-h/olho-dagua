#include "tasks.hpp"

#include <Arduino.h>
#include <LittleFS.h>

#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <freertos/semphr.h>

#include "app/env.hpp"
#include "app/globals/types/types.hpp"

#include "app/globals/queue/queue.hpp"
#include "app/globals/semaphore/semaphore.hpp"
#include "app/globals/events/events.hpp"

using namespace app::globals;
using namespace app::globals::types;

namespace memory::tasks {

    void send_backup_to_server(void* pvParameters) {

        float consume;
        float total_consume;
        File  file;

        SendToServerItem upload_item;

        while(true) {

            xEventGroupWaitBits(
                events::get_system_events(),
                IS_CONNECTED_BITS | HAS_DATA_TO_SEND_BIT,
                pdFALSE,
                pdTRUE,
                portMAX_DELAY
            );

            xSemaphoreTake(
                semaphore::get_flash_mutex(),
                portMAX_DELAY
            );

            total_consume = 0;

            file = LittleFS.open(LOG_FILENAME, "rb");

            if (!file) {

                xEventGroupClearBits(
                    events::get_system_events(),
                    HAS_DATA_TO_SEND_BIT
                );

                xSemaphoreGive(
                    semaphore::get_flash_mutex()
                );

                continue;
            }

            while (file.available() >= sizeof(float)) {

                file.read(
                    (uint8_t*) &consume,
                    sizeof(float)
                );

                total_consume += consume;
            
            }

            file.close();

            LittleFS.remove(LOG_FILENAME);

            Serial.printf(
                "Log cleared. Total consume aggregated: %.2f\n",
                total_consume
            );

            xEventGroupClearBits(
                events::get_system_events(),
                HAS_DATA_TO_SEND_BIT
            );

            xSemaphoreGive(
                semaphore::get_flash_mutex()
            );

            if (total_consume > 0) {

                upload_item = {
                    .value = total_consume,
                    .type = CONSUME
                };

                xQueueSend(
                    queue::get_send_to_server_queue(),
                    &upload_item,
                    portMAX_DELAY
                );
            }
        }
    }

    void save_to_flash(void* pvParameters) {

        SendToServerItem item;

        while (true) {

            xQueueReceive(
                queue::get_save_to_flash_queue(),
                &item,
                portMAX_DELAY
            );

            xSemaphoreTake(
                semaphore::get_flash_mutex(),
                portMAX_DELAY
            );

            File file = LittleFS.open(
                LOG_FILENAME,
                "ab"
            );

            if (!file) {

                Serial.println(
                    "Error: Could not open log file for appending."
                );

                xSemaphoreGive(
                    semaphore::get_flash_mutex()
                );

                continue;
            }

            file.write(
                (uint8_t*) &item.value,
                sizeof(float)
            );

            size_t currentSize = file.size();

            Serial.print("Data appended. Current log size: ");
            Serial.print(currentSize);
            Serial.println(" bytes");

            file.close();

            xSemaphoreGive(
                semaphore::get_flash_mutex()
            );

            xEventGroupSetBits(
                events::get_system_events(),
                HAS_DATA_TO_SEND_BIT
            );
            
        }
    }

    void test_save_to_flash(void* pvParameters) {

        SendToServerItem item = {
            .value = 10.0f,
            .type  = CONSUME
        };

        while(true) {

            Serial.print("Send: ");
            Serial.println(item.value);

            xQueueSend(
                queue::get_save_to_flash_queue(),
                &item,
                portMAX_DELAY
            );

            vTaskDelay(
                pdMS_TO_TICKS(1000)
            );

        }
    }
    
    void test_connection_simulator(void* pvParameters) {
        while(true) {

            Serial.println(">>> Simulating: Connection ESTABLISHED");
            xEventGroupSetBits(events::get_system_events(), IS_CONNECTED_BITS);
            
            vTaskDelay(pdMS_TO_TICKS(30000));
            
            Serial.println(">>> Simulating: Connection LOST");
            xEventGroupClearBits(events::get_system_events(), IS_CONNECTED_BITS);
            
            vTaskDelay(pdMS_TO_TICKS(10000));
            
        }
    }

    void monitor_server_upload(void* pvParameters) {

        SendToServerItem item;
        UBaseType_t      items_waiting;

        while(true) {

            items_waiting = uxQueueMessagesWaiting(
                queue::get_send_to_server_queue()
            );

            if (items_waiting > 0) {

                Serial.print(
                    "[Monitor] Items in upload queue: "
                );

                Serial.println(
                    items_waiting
                );
            }

            if (xQueueReceive(
                    queue::get_send_to_server_queue(),
                    &item,
                    portMAX_DELAY
                )) {

                Serial.println(
                    "----------------------------------------------"
                );

                Serial.printf(
                    "[SERVER UPLOAD] Type=%d Value=%.2f\n",
                    item.type,
                    item.value
                );

                Serial.println(
                    "----------------------------------------------"
                );

                vTaskDelay(
                    pdMS_TO_TICKS(500)
                );

            }
        }
    }

}
