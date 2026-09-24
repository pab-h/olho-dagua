#pragma once

namespace sensors::waterflow {
 
    void     pulse_count_isr();
    uint16_t get_pulse_count();
    uint16_t get_and_release_pulse_count(); 
    
    void init();

}