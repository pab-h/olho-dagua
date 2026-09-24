#pragma once

namespace connection::tasks {

    void set_time_using_ntp(void* pvParameters);

    void keep_wifi_alive(void* pvParameters);
    void keep_mqtt_alive(void* pvParameters);

    void send_data_to_server(void* pvParameters);
    
    void test_publish_mqtt(void* pvParameters);
    
}
