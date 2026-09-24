#pragma once

#include "utils/log_levels.hpp"

#define LOG_LEVEL LOG_LEVEL_DEBUG

#define NTP_SERVER      "pool.ntp.org"
#define GMT_OFFSET      -3 * 3600
#define DAYLIGHT_OFFSET 0

#define WIFI_SSID       "WiFi_Legal"
#define WIFI_PASSWORD   "SenhaForte"
#define WIFI_TIMEOUT_MS 5000

#define MQTT_HOST         "127.0.0.1"
#define MQTT_PORT         1883
#define MQTT_TOPIC_PREFIX "olho_dagua"
#define MQTT_CLIENT_ID    "6576df83"

#define MQTT_TEMPERATURE_TOPIC MQTT_TOPIC_PREFIX "/" MQTT_CLIENT_ID "/temperature"
#define MQTT_CONSUME_TOPIC     MQTT_TOPIC_PREFIX "/" MQTT_CLIENT_ID "/consume"
#define MQTT_FILTER_TOPIC      MQTT_TOPIC_PREFIX "/" MQTT_CLIENT_ID "/filter"

#define LOG_FILENAME "/log.bin"