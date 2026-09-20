/*
 * ts_button.cpp
 *
 *  Created on: 2026/05/05
 *      Author: yoshi
 */

#include "ts_button.hpp"

TS_Button::TS_Button(bsp_io_port_pin_t pin,
                     uint32_t debounce_ms,
                     uint32_t longpress_ms,
                     uint32_t doubleclick_ms)
    : _pin(pin),
      _stable(HIGH),
      _last_raw(HIGH),
      _last_change_ms(0),
      _press_start_ms(0),
      _debounce_ms(debounce_ms),
      _longpress_ms(longpress_ms),
      _doubleclick_ms(doubleclick_ms),
      _fell(0),
      _rose(0),
      _clicked(0),
      _double_clicked(0),
      _long_pressed(0),
      _click_pending(0),
      _first_click_ms(0),
      _long_fired(0)
{
}

void TS_Button::begin()
{
    _stable = digitalRead(_pin);
    _last_raw = _stable;
    _last_change_ms = millis();

    _press_start_ms = 0;
    _first_click_ms = 0;

    _fell = 0;
    _rose = 0;
    _clicked = 0;
    _double_clicked = 0;
    _long_pressed = 0;

    _click_pending = 0;
    _long_fired = 0;
}

void TS_Button::update()
{
    int raw = digitalRead(_pin);
    uint32_t now = millis();

    _fell = 0;
    _rose = 0;
    _clicked = 0;
    _double_clicked = 0;
    _long_pressed = 0;

    if (raw != _last_raw) {
        _last_raw = raw;
        _last_change_ms = now;
    }

    if ((uint32_t)(now - _last_change_ms) >= _debounce_ms) {
        if (raw != _stable) {
            int old = _stable;
            _stable = raw;

            if (old == HIGH && raw == LOW) {
                _fell = 1;
                _press_start_ms = now;
                _long_fired = 0;
            }

            if (old == LOW && raw == HIGH) {
                _rose = 1;

                if (!_long_fired) {
                    if (_click_pending &&
                        ((uint32_t)(now - _first_click_ms) <= _doubleclick_ms)) {
                        _double_clicked = 1;
                        _click_pending = 0;
                    } else {
                        _click_pending = 1;
                        _first_click_ms = now;
                    }
                }

                _press_start_ms = 0;
            }
        }
    }

    if (_stable == LOW && !_long_fired && _press_start_ms != 0) {
        if ((uint32_t)(now - _press_start_ms) >= _longpress_ms) {
            _long_pressed = 1;
            _long_fired = 1;
            _click_pending = 0;
        }
    }

    if (_click_pending &&
        ((uint32_t)(now - _first_click_ms) > _doubleclick_ms)) {
        _clicked = 1;
        _click_pending = 0;
    }
}

int TS_Button::read() const
{
    return _stable;
}

int TS_Button::fell() const
{
    return _fell;
}

int TS_Button::rose() const
{
    return _rose;
}

int TS_Button::clicked() const
{
    return _clicked;
}

int TS_Button::doubleClicked() const
{
    return _double_clicked;
}

int TS_Button::longPressed() const
{
    return _long_pressed;
}


