#pragma once

namespace sensors::tasks {
 
    void infer_consume(void* pvParameters);
    void temperature_read(void* pvParameters);
    
    // void test_pulse_count(void* pvParameters);

}