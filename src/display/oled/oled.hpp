#pragma once

#include <Wire.h>           // Para comunicação I2C
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128    // Largura do display OLED
#define SCREEN_HEIGHT 64    // Altura do display OLED
#define OLED_RESET    -1    // Reset pin

namespace display::oled {
    
    void init();

    Adafruit_SSD1306* get();
    
}