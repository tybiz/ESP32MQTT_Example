#include <Arduino.h>
#include <button/button.h>
#include <Preferences.h>
#include <device/device.h>
#include <WIFImanager/WIFImanager.h>

Preferences prefs;

void setup() {
    Serial.begin(115200);

    while (!Serial) delay(100);

    Device::getInstance();
    //wifi_manager::connectSTA("raspAP", "12345678");

    button::getInstance(0)
        .onPress([]() {
            Serial.printf("Device: %d | Pressed!\n", Device::getInstance().getNumber());
        })
        .onRelease([]() {
            Serial.printf("Device: %d | Released after %lu ms\n", Device::getInstance().getNumber() , button::getInstance().getHeldMs());
        })
        .onLongPress([]() {
            Serial.printf("Device: %d | Long press!\n",Device::getInstance().getNumber());
            Device::getInstance().reset();
        }, 2000);
}

void loop() {
    button::getInstance().tick();
}