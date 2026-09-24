#include "oled.hpp"

namespace display::oled {

    static Adafruit_SSD1306 oled(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
    
    void init() {
        oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
        oled.clearDisplay();
    }

    Adafruit_SSD1306* get(){
        return &oled;
    }
    
}