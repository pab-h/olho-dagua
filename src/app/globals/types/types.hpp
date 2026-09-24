#pragma once

#include <Arduino.h>

namespace app::globals::types {

    enum SendToServerItemType {
        CONSUME,
        TEMPERATURE
    };

    typedef struct {
        float                value;
        SendToServerItemType type;
    } SendToServerItem;

}