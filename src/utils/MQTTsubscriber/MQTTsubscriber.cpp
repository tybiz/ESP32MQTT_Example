//
// Created by Tymoteusz Biziuk on 27/02/2026.
//

#include "MQTTsubscriber.h"

MQTTsubscriber::MQTTsubscriber(MQTTclient& client)
    : _client(client) {
}

void MQTTsubscriber::subscribe(const char* topic,
                               std::function<void(const char* topic,
                                                  uint8_t* payload,
                                                  unsigned int length)> handler) {
}

void MQTTsubscriber::unsubscribe(const char* topic) {
}

void MQTTsubscriber::dispatch(const char* topic, uint8_t* payload, unsigned int length) {
}

void MQTTsubscriber::printSubscriptions() {
}