#include "tasks.hpp"
#include "../oled/oled.hpp"
#include "../screens/screens.hpp"

#include "app/globals/queue/queue.hpp"
#include "app/globals/types/types.hpp"

#include "sensors/waterflow/waterflow.hpp"
#include "sensors/temperature/temperature.hpp"

using namespace app::globals;
using namespace app::globals::types;

namespace display::tasks {

    void update(void *pvParameters) {

        // Variável de controle de tempo
        TickType_t ultimoUpdateDados = xTaskGetTickCount();
        TickType_t ultimaTrocaTela = xTaskGetTickCount();

        // Constantes de tempo
        const TickType_t TEMPO_TROCA_TELA = pdMS_TO_TICKS(5000);            // 5 segundos
        const TickType_t TEMPO_UPDATE_DADOS = pdMS_TO_TICKS(5 * 60 * 1000); // 5 minutos

        // Variável de estados
        int telaAtual = 0; // 0 = Temperatura, 1 = Filtro

        float temperaturaReal = 0.0;
        
        // Mocks
        float mockTemp = 10;
        bool lastUpdate = true;
        bool readingTemp  = true;
        bool readingFlow = true;
        bool wifiConnected = true;
        char horaAtualizacao[6] = "--:--";
        char mockFiltroStatus[16] = "Excelente";


        // Loop - Task
        for(;;) {

            TickType_t now = xTaskGetTickCount();

            float tempRecebida;

            if (xQueueReceive(queue::get_temperature_queue(), &tempRecebida, 0) == pdPASS){
                temperaturaReal = tempRecebida;

                // // Transforma os milissegundos do ESP32 em Minutos e Segundos
                // unsigned long tempoLigadoSegundos = millis() / 1000;
                // int minutos = (tempoLigadoSegundos / 60) % 60;
                // int segundos = tempoLigadoSegundos % 60;

                // // Formata a string colocando os zeros à esquerda (ex: "05:09")
                // snprintf(horaAtualizacao, sizeof(horaAtualizacao), "%02d:%02d", minutos, segundos);
            }

            TickType_t tempoDeEspera = (telaAtual == 0) ? pdMS_TO_TICKS(10000) : pdMS_TO_TICKS(4000);

            // Checa se deu 5 segundos para trocar a tela
            if ((now - ultimaTrocaTela) >= tempoDeEspera) {
                // Alterna entre 0 e 1
                telaAtual = (telaAtual == 0) ? 1 : 0;
                ultimaTrocaTela = now;
            }

            // Renderização
            Adafruit_SSD1306* tela = display::oled::get();
            tela->clearDisplay();

            // Desenha a barra FIXA por cima de tudo
            display::screens::drawStatusBar(lastUpdate,readingTemp,readingFlow,wifiConnected,horaAtualizacao);

            // Desenha a tela DINÂMICA
            if (telaAtual == 0) {
                display::screens::drawTemperatureScreen(temperaturaReal);
            } else {
                display::screens::drawFilterScreen(mockFiltroStatus);
            }

            // Envia tudo para o hardware
            tela->display();

            vTaskDelay(pdMS_TO_TICKS(200)); 
        }
    }

}