/*
 * ts_gpio.h
 *
 *  Created on: 2026/05/04
 *      Author: yoshi
 */

#ifndef TS_TS_GPIO_H_
#define TS_TS_GPIO_H_

#include "tk/tkernel.h"
#include "hal_data.h"


#ifdef __cplusplus
extern "C" {
#endif

#define INPUT         0
#define OUTPUT        1
#define INPUT_PULLUP  2

#define HIGH        1
#define LOW         0
#define OUTPUT      1

#define LED1_PIN    BSP_IO_PORT_04_PIN_08
#define LED2_PIN    BSP_IO_PORT_04_PIN_07

#define D13         LED1_PIN
#define LED_BUILTIN D13

#define SW1_PIN BSP_IO_PORT_02_PIN_05
#define BTN     SW1_PIN

#if 0
IMPORT void pinMode(bsp_io_port_pin_t pin, int mode);
IMPORT void digitalWrite(bsp_io_port_pin_t pin, int value);
IMPORT int digitalRead(bsp_io_port_pin_t pin);
IMPORT void digitalToggle(bsp_io_port_pin_t pin);
#else
IMPORT void pinMode(uint32_t pin, int mode);
IMPORT void digitalWrite(uint32_t pin, int value);
IMPORT int  digitalRead(uint32_t pin);
IMPORT void digitalToggle(uint32_t pin);
#endif

#ifdef __cplusplus
}
#endif


#endif /* TS_TS_GPIO_H_ */
