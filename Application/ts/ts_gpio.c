/*
 * ts_gpio.c
 *
 *  Created on: 2026/05/04
 *      Author: yoshi
 */

#include "ts_gpio.h"

void pinMode(uint32_t pin, int mode)
{
    (void) pin;
    (void) mode;
    /* 初期設定はFSP側 pin configurator に任せる */
}

void digitalWrite(uint32_t pin, int value)
{
    R_IOPORT_PinWrite(&g_ioport_ctrl,
                      pin,
                      value ? BSP_IO_LEVEL_HIGH : BSP_IO_LEVEL_LOW);
}

int digitalRead(uint32_t pin)
{
    bsp_io_level_t level;

    R_IOPORT_PinRead(&g_ioport_ctrl, pin, &level);

    return (level == BSP_IO_LEVEL_HIGH) ? HIGH : LOW;
}

void digitalToggle(uint32_t pin)
{
    int v = digitalRead(pin);
    digitalWrite(pin, v ? LOW : HIGH);
}
