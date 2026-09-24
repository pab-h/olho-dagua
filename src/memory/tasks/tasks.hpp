#pragma once

namespace memory::tasks {

    void save_to_flash(void* pvParameters);
    void send_backup_to_server(void* pvParameters);

    void test_save_to_flash(void* pvParameters);
    void test_connection_simulator(void* pvParameters);
    void monitor_server_upload(void* pvParameters);

}
