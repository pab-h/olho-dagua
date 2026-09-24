#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#include "init.hpp"

#include "connection/tasks/tasks.hpp"
#include "connection/mqtt/mqtt.hpp"

namespace connection {

    void init() {

        mqtt::init();

        xTaskCreate(
            tasks::set_time_using_ntp,
            "Set time using NTP",
            4096,
            NULL,
            1,
            NULL
        );

        xTaskCreate(
            tasks::send_data_to_server,
            "Send data to server",
            4096,
            NULL,
            1,
            NULL
        );
        
        xTaskCreate(
            tasks::keep_wifi_alive,
            "Keep wifi alive",
            4096,
            NULL,
            1,
            NULL
        );

        xTaskCreate(
            tasks::keep_mqtt_alive,
            "Keep mqtt alive",
            4096,
            NULL,
            1,
            NULL
        );

        // xTaskCreate(
        //     tasks::test_publish_mqtt,
        //     "test_publish_mqtt",
        //     4096,
        //     NULL,
        //     1,
        //     NULL
        // );

    }

}