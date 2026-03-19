//
// Created by Tymoteusz Biziuk on 27/02/2026.
//

#include "MQTTclient.h"

MQTTclient::MQTTclient(const char* brokerIP, uint16_t port, const char* clientId)
    : _brokerIP(brokerIP),
      _port(port),
      _clientId(clientId),
      _mqttClient(_wifiClient) {
}

void MQTTclient::connect() {
}

void MQTTclient::disconnect() {
}

bool MQTTclient::publish(const char* topic, const uint8_t* payload, size_t length) {
    return false;
}

bool MQTTclient::publish(const char* topic, const char* payload) {
    return false;
}

void MQTTclient::setCallback(MqttCallback callback) {
}

bool MQTTclient::isConnected() {
    return false;
}

void MQTTclient::printStatus() {
}

void MQTTclient::_internalCallback(char* topic, uint8_t* payload, unsigned int length) {
}

void MQTTclient::_reconnect() {
}