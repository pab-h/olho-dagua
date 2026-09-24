#pragma once

#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>

namespace app::globals::queue {

    void init();

    QueueHandle_t get_filter_status_queue();
    QueueHandle_t get_save_to_flash_queue();
    QueueHandle_t get_send_to_server_queue();
    QueueHandle_t get_temperature_queue();

}
