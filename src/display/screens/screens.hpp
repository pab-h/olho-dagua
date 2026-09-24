#pragma once

#include <Arduino.h>

namespace display::screens {

    void drawStatusBar(
        bool lastUpdate, 
        bool readingTemp, 
        bool readingFlow, 
        bool wifiConnected,
        const char* horaAtualizacao);               // Barra de Status

    void drawTemperatureScreen(float currentTemp);  // Tela de Temperatura  

    void drawFilterScreen(const char* status);      // Tela do Filtro

}