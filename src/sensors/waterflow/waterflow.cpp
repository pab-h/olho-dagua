#include <Arduino.h>

#include "app/pins.hpp"

#include "waterflow.hpp"

namespace sensors::waterflow {

    static volatile uint16_t pulse_count = 0;

    void IRAM_ATTR pulse_count_isr() {
        pulse_count++;
    }

    uint16_t get_pulse_count() {
        return pulse_count;
    }

    uint16_t get_and_release_pulse_count() {

        portDISABLE_INTERRUPTS();

        uint16_t tmp = pulse_count;
        pulse_count  = 0;
        
        portENABLE_INTERRUPTS();

        return tmp;
    }

    void init() {

        pinMode(WATERFLOW_PIN, INPUT);
        attachInterrupt(
            WATERFLOW_PIN,
            pulse_count_isr,
            RISING
        );

    }

}