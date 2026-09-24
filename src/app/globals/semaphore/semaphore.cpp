#include "semaphore.hpp"

namespace app::globals::semaphore {

    static SemaphoreHandle_t flash_mutex;
    static SemaphoreHandle_t wifi_mutex;

    void init() {

        flash_mutex = xSemaphoreCreateMutex();
        wifi_mutex  = xSemaphoreCreateMutex();

    }

    SemaphoreHandle_t get_flash_mutex() {
        return flash_mutex;
    }

    SemaphoreHandle_t get_wifi_mutex() {
        return wifi_mutex;
    }

}

