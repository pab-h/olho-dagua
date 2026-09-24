#include "mqtt.hpp"

#include <WiFi.h>
#include <PubSubClient.h>

#include "app/env.hpp"

#include "app/globals/queue/queue.hpp"

using namespace app::globals;

namespace connection::mqtt {

    static WiFiClient   wifi_client;
    static PubSubClient mqtt_client(wifi_client);
    static char         buffer[16];

    void topic_callback(char* topic, uint8_t* payload, uint length) {

        Serial.print("Message arrived in topic: ");
        Serial.print(topic);
        Serial.print(" with ");
        Serial.print(length);
        Serial.print(" bytes | ");

        memcpy(buffer, payload, length);
        buffer[length] = '\0';   

        Serial.println(buffer);

        xQueueSend(
            queue::get_filter_status_queue(),
            buffer,
            pdMS_TO_TICKS(500)
        );

    }

    PubSubClient* get_client() {
        return &mqtt_client;
    }

    void init() {

        mqtt_client.setServer(MQTT_HOST, MQTT_PORT);
        mqtt_client.setCallback(topic_callback);

    }

}

