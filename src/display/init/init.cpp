#include "init.hpp"
#include "../oled/oled.hpp"
#include "../tasks/tasks.hpp"

namespace display {

    void init() {

        oled::init();
        
        Adafruit_SSD1306* screen = display::oled::get();

        screen->clearDisplay();
        screen->setTextSize(1);
        screen->setTextColor(SSD1306_WHITE);
        screen->setCursor(12, 30);
        screen->println(F("Olho D'agua Boot..."));
        screen->display();
        
        vTaskDelay(pdMS_TO_TICKS(5000));

        xTaskCreate(
            tasks::update,
            "Update Display",
            8192,           
            NULL,
            1,              
            NULL
        );

    }

}