//
// Created by Tymoteusz Biziuk on 27/02/2026.
//

#include "button.h"

button::button(uint8_t pin, bool activeLow)
    : _pin(pin),
      _activeLow(activeLow),
      _lastState(false),
      _longPressFired(false),
      _pressedAt(0),
      _holdMs(1000),
      _heldMs(0) {
    pinMode(_pin, _activeLow ? INPUT_PULLUP : INPUT);
}

button& button::getInstance(uint8_t pin, bool activeLow) {
    static button instance(pin, activeLow);
    return instance;
}

bool button::_read() const {
    bool raw = digitalRead(_pin);
    return _activeLow ? !raw : raw;
}

void button::_emit(const std::vector<std::function<void()>>& signal) {
    for (auto& cb : signal) cb();
}

void button::tick() {
    bool current = _read();

    if (current != _lastState) {
        if (current) {
            _pressedAt      = millis();
            _longPressFired = false;
            _emit(_onPress);
        } else {
            _heldMs = millis() - _pressedAt;
            _emit(_onRelease);
        }
    }

    if (current && !_longPressFired) {
        if (millis() - _pressedAt >= _holdMs) {
            _longPressFired = true;
            _emit(_onLongPress);
        }
    }

    _lastState = current;
}

bool button::isPressed() const {
    return _read();
}

uint32_t button::getHeldMs() const {
    return _heldMs;
}

button& button::onPress(const std::function<void()>& cb) {
    _onPress.push_back(cb);
    return *this;
}

button& button::onRelease(const std::function<void()>& cb) {
    _onRelease.push_back(cb);
    return *this;
}

button& button::onLongPress(const std::function<void()>& cb, const uint32_t holdMs) {
    _holdMs = holdMs;
    _onLongPress.push_back(cb);
    return *this;
}
