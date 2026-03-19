//
// Created by Tymoteusz Biziuk on 27/02/2026.
//

#ifndef ESP32TEST_BUTTON_H
#define ESP32TEST_BUTTON_H

#include <Arduino.h>
#include <functional>
#include <vector>

class button {
public:
    static button& getInstance(uint8_t pin = 0, bool activeLow = true);

    void tick();

    button& onPress(const std::function<void()>& cb);
    button& onRelease(const std::function<void()>& cb);
    button& onLongPress(const std::function<void()>& cb, uint32_t holdMs = 1000);

    [[nodiscard]] bool isPressed() const;
    uint32_t    getHeldMs() const;

    button(const button&)            = delete;
    button& operator=(const button&) = delete;

private:
    button(uint8_t pin, bool activeLow);

    uint8_t  _pin;
    bool     _activeLow;
    bool     _lastState;
    bool     _longPressFired;
    uint32_t _pressedAt;
    uint32_t _holdMs;

    std::vector<std::function<void()>> _onPress;
    std::vector<std::function<void()>> _onRelease;
    std::vector<std::function<void()>> _onLongPress;

    bool _read() const;
    static void _emit(const std::vector<std::function<void()>>& signal);

    uint32_t _heldMs = 0;
};

#endif //ESP32TEST_BUTTON_H