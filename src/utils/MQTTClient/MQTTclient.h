//
// Created by Tymoteusz Biziuk on 27/02/2026.
//

#ifndef ESP32TEST_MQTTCLIENT_H
#define ESP32TEST_MQTTCLIENT_H

#include <Arduino.h>
#include <PubSubClient.h>
#include <WiFi.h>
#include <functional>

using MqttCallback = std::function<void(const char* topic, uint8_t* payload, unsigned int length)>;

class MQTTclient {
public:
    MQTTclient(const char* brokerIP, uint16_t port = 1883, const char* clientId = "ESP32Client");

    void connect();
    void disconnect();

    bool publish(const char* topic, const uint8_t* payload, size_t length);
    bool publish(const char* topic, const char* payload);

    void setCallback(MqttCallback callback);
    bool isConnected();

    void printStatus();

private:
    WiFiClient      _wifiClient;
    PubSubClient    _mqttClient;

    const char*     _brokerIP;
    uint16_t        _port;
    const char*     _clientId;

    MqttCallback    _userCallback;

    void _internalCallback(char* topic, uint8_t* payload, unsigned int length);
    void _reconnect();
};

extern MQTTclient mqttClient;

#endif //ESP32TEST_MQTTCLIENT_H