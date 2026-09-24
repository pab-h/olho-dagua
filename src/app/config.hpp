#pragma once

#include "utils/log_levels.hpp"

#define LOG_LEVEL LOG_LEVEL_DEBUG

// #define CONSUME_READ_PERIOD_MS     1000
// #define TEMPERATURE_READ_PERIOD_MS 1000

#define CONSUME_READ_PERIOD_MS     (60 * 60 * 1000)
#define TEMPERATURE_READ_PERIOD_MS (0.1  * 60 * 1000)

#define PULSE_PER_LITER 330.0f