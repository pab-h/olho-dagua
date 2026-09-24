#include "init.hpp"

#include <LittleFS.h>
#include "memory/tasks/tasks.hpp"

namespace memory {

    void init() {

        if(!LittleFS.begin(true)){
            Serial.println("Erro ao montar LittleFS");
            return;
        }

        xTaskCreate(
            tasks::save_to_flash,
            "save_to_flash",
            4096, 
            NULL,
            1,
            NULL
        );

        xTaskCreate(
            tasks::send_backup_to_server,
            "send_backup_to_server",
            4096, 
            NULL,
            1,
            NULL
        );

        // xTaskCreate(
        //     tasks::test_save_to_flash,
        //     "test_save_to_flash",
        //     2048,
        //     NULL,
        //     1,
        //     NULL
        // );
        // xTaskCreate(
        //     tasks::test_connection_simulator,
        //     "test_connection_simulator",
        //     2048,
        //     NULL,
        //     1,
        //     NULL
        // );
        // xTaskCreate(
        //     tasks::monitor_server_upload,
        //     "monitor_server_upload",
        //     2048,
        //     NULL,
        //     1,
        //     NULL
        // );

    }

}