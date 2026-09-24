#include <Arduino.h>

#include "logger.hpp"
#include "app/env.hpp"

namespace utils::logger {

    void init(unsigned long baudrate) {
        #if LOG_LEVEL != LOG_LEVEL_NONE
            Serial.begin(baudrate);
            while (!Serial) { }
        #endif
    }

    void error(const char* message) {
        #if LOG_LEVEL >= LOG_LEVEL_ERROR
            Serial.print("[ERROR] ");
            Serial.println(message);
        #endif
    }

    void warn(const char* message) {
        #if LOG_LEVEL >= LOG_LEVEL_WARN
            Serial.print("[WARN] ");
            Serial.println(message);
        #endif
    }

    void info(const char* message) {
        #if LOG_LEVEL >= LOG_LEVEL_INFO
            Serial.print("[INFO] ");
            Serial.println(message);
        #endif
    }

    void debug(const char* message) {
        #if LOG_LEVEL >= LOG_LEVEL_DEBUG
            Serial.print("[DEBUG] ");
            Serial.println(message);
        #endif
    }

}