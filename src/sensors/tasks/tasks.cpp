#include <Arduino.h>

#include "tasks.hpp"

#include "app/pins.hpp"
#include "app/config.hpp"
#include "app/globals/queue/queue.hpp"
#include "app/globals/types/types.hpp"

#include "sensors/waterflow/waterflow.hpp"
#include "sensors/temperature/temperature.hpp"

using namespace app::globals;
using namespace app::globals::types;

namespace sensors::tasks {

    void infer_consume(void* pvParameters) {

        TickType_t last_wake_time = xTaskGetTickCount();

        SendToServerItem consume;
        consume.type = CONSUME;

        while(true) {

            vTaskDelayUntil(
                &last_wake_time,
                pdMS_TO_TICKS(CONSUME_READ_PERIOD_MS)
            );

            uint16_t pulses = waterflow::get_and_release_pulse_count();

            consume.value = static_cast<float>(pulses) / PULSE_PER_LITER;

            Serial.printf(
                "[CONSUME] Pulsos: %u | Consumo: %.3f L\n", 
                pulses, 
                consume.value
            );

            if (consume.value > 0.00009) {

                xQueueSend(
                    queue::get_send_to_server_queue(), 
                    &consume, 
                    portMAX_DELAY
                );

            }

        }

    }

    void test_pulse_count(void* pvParameters) {

        while(true) {

            Serial.printf("Count: %u\n", waterflow::get_and_release_pulse_count());
            vTaskDelay(pdMS_TO_TICKS(1000));

        }

    }

    void temperature_read(void* pvParameters){

        // 1. Inicializa a variável de controle de tempo exato do FreeRTOS
        TickType_t xLastWakeTime = xTaskGetTickCount();
        
        // Converte os 10 minutos (em milissegundos) para Ticks do FreeRTOS
        const TickType_t xFrequency = pdMS_TO_TICKS(TEMPERATURE_READ_PERIOD_MS);

        SendToServerItem temperature_item;
        temperature_item.type = TEMPERATURE;

        for(;;) {
            // 2. Faz a leitura do sensor
            float tempAtual = sensors::temperature::read_temperature();
            
            // 3. Tratamento de Erro (O DS18B20 retorna -127.0 se falhar)
            if (tempAtual <= -127.0) {

                Serial.println(F("[SENSOR] ERRO: DS18B20 desconectado ou com falha!"));
                Serial.print(tempAtual);
                Serial.println(F(" C"));
                // Em breve: Aqui enviaremos para a Fila um alerta de "Sensores: Falha"
            } else {
                Serial.print(F("[SENSOR] Temperatura atual: "));
                Serial.print(tempAtual);
                Serial.println(F(" C"));

            temperature_item.value = tempAtual;

            xQueueSend(
                queue::get_send_to_server_queue(), 
                &temperature_item, 
                pdMS_TO_TICKS(250)
            );

            xQueueSend(
                queue::get_temperature_queue(), 
                &tempAtual, 
                pdMS_TO_TICKS(250)
            );
                // Em breve: Aqui enviaremos o valor real para a Fila do Display
            }

            // 4. Pausa a Task com precisão matemática até o próximo ciclo de 10 minutos
            xTaskDelayUntil(&xLastWakeTime, xFrequency);
        }

    }
}