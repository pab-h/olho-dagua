#pragma once

#include <Arduino.h>

namespace utils::logger {

    void init(unsigned long baudrate);

    void info(const char* message);
    void warn(const char* message);
    void error(const char* message);
    void debug(const char* message);

}