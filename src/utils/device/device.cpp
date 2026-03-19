//
// Created by Tymoteusz Biziuk on 20/03/2026.
//

#include "device.h"

#include <input/input.h>

Device::Device() {
    _prefs.begin("device", false);
    _number = _prefs.getInt("number", -1);

    if (_number == -1) {
        _number = inputHandler::echo_input("First boot! Enter device number: ").toInt();
        _prefs.putInt("number", _number);
        Serial.printf("Device number set to: %d\n", _number);
    } else {
        Serial.printf("Device number: %d\n", _number);
    }

    _prefs.end();
}

Device& Device::getInstance() {
    static Device instance;
    return instance;
}

int Device::getNumber() const {
    return _number;
}

void Device::reset() {
    _prefs.begin("device", false);
    _prefs.remove("number");
    _prefs.end();
    _number = -1;
}