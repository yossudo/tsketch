/*
 * ts_button.hpp
 *
 *  Created on: 2026/05/05
 *      Author: yoshi
 */

#ifndef TS_TS_BUTTON_HPP_
#define TS_TS_BUTTON_HPP_

#ifndef TS_BUTTON_HPP
#define TS_BUTTON_HPP

#include <stdint.h>
#include "ts_gpio.h"
#include "ts_time.h"

class TS_Button
{
public:
    TS_Button(bsp_io_port_pin_t pin,
              uint32_t debounce_ms = 30,
              uint32_t longpress_ms = 1000,
              uint32_t doubleclick_ms = 400);

    void begin();
    void update();

    int read() const;

    int fell() const;
    int rose() const;

    int clicked() const;
    int doubleClicked() const;
    int longPressed() const;

private:
    bsp_io_port_pin_t _pin;

    int _stable;
    int _last_raw;

    uint32_t _last_change_ms;
    uint32_t _press_start_ms;

    uint32_t _debounce_ms;
    uint32_t _longpress_ms;
    uint32_t _doubleclick_ms;

    int _fell;
    int _rose;
    int _clicked;
    int _double_clicked;
    int _long_pressed;

    int _click_pending;
    uint32_t _first_click_ms;

    int _long_fired;
};

#endif

#endif /* TS_TS_BUTTON_HPP_ */
