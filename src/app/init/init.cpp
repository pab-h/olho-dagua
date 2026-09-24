#include "init.hpp"

#include <Arduino.h>

#include "app/globals/queue/queue.hpp"
#include "app/globals/semaphore/semaphore.hpp"
#include "app/globals/events/events.hpp"

#include "memory/init/init.hpp"
#include "connection/init/init.hpp"
#include "display/init/init.hpp"
#include "sensors/init/init.hpp"

#include <Wire.h>

namespace app {

    void init() {

        Serial.begin(115200);
        Wire.begin();
        vTaskDelay(pdMS_TO_TICKS(1000));

        globals::queue::init();
        globals::semaphore::init();
        globals::events::init();

        // memory::init();
        connection::init();
        display::init();
        sensors::init();

    }

}