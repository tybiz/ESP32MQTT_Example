//
// Created by Tymoteusz Biziuk on 20/03/2026.
//

#ifndef ESP32TEST_DEVICE_H
#define ESP32TEST_DEVICE_H

#include <Preferences.h>

class Device {
public:
    static Device& getInstance();

    int  getNumber() const;
    void reset();

    Device(const Device&)            = delete;
    Device& operator=(const Device&) = delete;

private:
    Device();

    int _number;
    Preferences _prefs;
};

#endif //ESP32TEST_DEVICE_H