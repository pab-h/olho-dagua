#pragma once

#include <Arduino.h>

namespace display::icons {

    #define ICON_SIZE_16 16
    #define ICON_SIZE_32 32

    enum class TempState {
        COLD,
        AVERAGE,
        WARM
    };

    const unsigned char* getTempIcon(TempState state);
    const unsigned char* getUpdateIcon();
    const unsigned char* getTemp16Icon();
    const unsigned char* getWifiIcon();
    const unsigned char* getFlowIcon();

}