#include "screens.hpp"
#include "../oled/oled.hpp"    
#include "../icons/icons.hpp"  

namespace display::screens {

    void drawStatusBar(bool lastUpdate, bool readingTemp, bool readingFlow, bool wifiConnected, const char* horaAtualizacao) {
        Adafruit_SSD1306* tela = display::oled::get();

        tela->drawLine(0, 16, 128, 16, SSD1306_WHITE);                      // Desenha a linha separadora

        // Atualização da hora
        const unsigned char* updateIcon = display::icons::getUpdateIcon();
        tela->drawBitmap(1, 0, updateIcon, ICON_SIZE_16, ICON_SIZE_16, SSD1306_WHITE);

        tela->setTextSize(1);
        tela->setCursor(18, 7);
        tela->print(horaAtualizacao);

        // Lendo Fluxo
        if (readingFlow) {
            const unsigned char* updateIcon = display::icons::getFlowIcon();
            tela->drawBitmap(64, 0, updateIcon, 16, 16, SSD1306_WHITE);
        }
        
        // Lendo Temperatura
        if (readingTemp) {
            const unsigned char* updateIcon = display::icons::getTemp16Icon();
            tela->drawBitmap(86, 0, updateIcon, 16, 16, SSD1306_WHITE);
        }
        
        // Wifi Connectado
        if (wifiConnected) {
            const unsigned char* wifiIcon = display::icons::getWifiIcon();
            tela->drawBitmap(108, 0, wifiIcon, 16, 16, SSD1306_WHITE);
        }
    }

    void drawTemperatureScreen(float currentTemp) {
        Adafruit_SSD1306* tela = display::oled::get();

        // Pega o ícone certo (Gelada, Normal, Morna) baseado no valor
        display::icons::TempState estado;
        if (currentTemp < 15.0) estado = display::icons::TempState::COLD;
        else if (currentTemp > 26.0) estado = display::icons::TempState::WARM;
        else estado = display::icons::TempState::AVERAGE;

        const unsigned char* tempIcon = display::icons::getTempIcon(estado);

        // Desenha o ícone grande no meio da tela
        tela->drawBitmap(10, 24, tempIcon, 32, 32, SSD1306_WHITE);

        // Desenha o texto da temperatura
        tela->setTextSize(2);
        tela->setCursor(50, 32);
        tela->print(currentTemp, 1);                                                // Imprime com 1 casa decimal
        tela->print(" C");
    }

    void drawFilterScreen(const char* status) {
        Adafruit_SSD1306* tela = display::oled::get();

        tela->setTextSize(1);
        tela->setCursor(16, 25);
        tela->print(F("Status do Filtro"));

        tela->setTextSize(2);
        tela->setCursor(10, 42);
        tela->print(F(status));
      
    }

}