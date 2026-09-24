#include <Arduino.h>
#include <OneWire.h>
#include <DallasTemperature.h>

#include "app/pins.hpp"
#include "temperature.hpp"


namespace sensors::temperature {

    static OneWire thermometer_oneWire_obj(THERMOMETER_PIN);
    static DallasTemperature thermometer_sensors_obj(&thermometer_oneWire_obj);

    void init() {

        thermometer_sensors_obj.begin();

    }

    float read_temperature() {
        // Envia o comando para o sensor fazer a conversão física de temperatura
        thermometer_sensors_obj.requestTemperatures(); 

        // Pega a temperatura em Celsius do primeiro sensor encontrado no pino (índice 0)
        float tempC = thermometer_sensors_obj.getTempCByIndex(0);

        // Retorna o valor (se o sensor desconectar, tempC receberá automaticamente -127.0)
        return tempC; 
    }
}
