#include "queue.hpp"

#include "app/globals/types/types.hpp"

namespace app::globals::queue {

    static QueueHandle_t save_to_flash_queue; 
    static QueueHandle_t send_to_server_queue; 
    static QueueHandle_t filter_status_queue;
    static QueueHandle_t temperature_queue;

    void init() {

        save_to_flash_queue  = xQueueCreate(
            10, 
            sizeof(int32_t)
        );
        
        send_to_server_queue = xQueueCreate(
            10, 
            sizeof(types::SendToServerItem)
        );

        filter_status_queue = xQueueCreate(
            3,
            16 * sizeof(char)
        );

        temperature_queue = xQueueCreate(
            3,
            sizeof(float)
        );
        
    }

    QueueHandle_t get_filter_status_queue() {
        return filter_status_queue;
    }

    QueueHandle_t get_save_to_flash_queue() {
        return save_to_flash_queue;
    }

    QueueHandle_t get_send_to_server_queue() {
        return send_to_server_queue;
    }

    QueueHandle_t get_temperature_queue() {
        return temperature_queue;
    }

}

