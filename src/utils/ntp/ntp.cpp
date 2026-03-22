//
// Created by Tymoteusz Biziuk on 27/02/2026.
//

#include "ntp.h"

#include <Arduino.h>
#include <ctime>
#include <HardwareSerial.h>

ntp ntpClient;

void ntp::get_current_time(tm &ti) {
    const time_t t = time(nullptr);
    ti = *localtime(&t);
}

void ntp::config_local_time() {
    configTime(3600, 0, "192.168.4.1");
    tm ti{};
    int retries = 0;
    while (!getLocalTime(&ti) && retries < 10) {
        Serial.println("Waiting for NTP...");
        delay(500);
        retries++;
    }
    if (retries >= 10) {
        Serial.println("NTP sync failed, continuing without time");
    }
}
