//
// Created by Tymoteusz Biziuk on 27/02/2026.
//

#ifndef ESP32TEST_MQTTSUBSCRIBER_H
#define ESP32TEST_MQTTSUBSCRIBER_H

#include <Arduino.h>
#include <PubSubClient.h>
#include <vector>
#include <functional>
#include "MQTTClient/MQTTclient.h"

struct Subscription {
    String topic;
    std::function<void(const char* topic, uint8_t* payload, unsigned int length)> handler;
};

class MQTTsubscriber {
public:
    explicit MQTTsubscriber(MQTTclient& client);

    void subscribe(const char* topic,
                   std::function<void(const char* topic,
                                      uint8_t* payload,
                                      unsigned int length)> handler);

    void unsubscribe(const char* topic);
    void dispatch(const char* topic, uint8_t* payload, unsigned int length);

    void printSubscriptions();

private:
    MQTTclient&               _client;
    std::vector<Subscription> _subscriptions;
};

extern MQTTsubscriber mqttSubscriber;

#endif //ESP32TEST_MQTTSUBSCRIBER_H