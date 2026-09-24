#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#include "init.hpp"

#include "sensors/tasks/tasks.hpp"
#include "sensors/waterflow/waterflow.hpp"
#include "sensors/temperature/temperature.hpp"

namespace sensors {

    void init() {

        waterflow::init();
        temperature::init();
        
        xTaskCreate(
            tasks::temperature_read,
            "Use thermometer",
            4096,
            NULL,
            1,
            NULL
        );

        xTaskCreate(
            tasks::infer_consume,
            "test",
            4096,
            NULL,
            1,
            NULL
        );

        // xTaskCreate(
        //     tasks::test_pulse_count,
        //     "test",
        //     4096,
        //     NULL,
        //     1,
        //     NULL
        // );

    }

}
