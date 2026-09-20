/*
 * I2CScanner.cpp
 *
 *  Created on: 2026/05/05
 *      Author: yoshi
 */

#include "ts/ts.h"

void setup(void)
{

    TS_LOGI("MAIN", "I2C scanner start");
    Wire.begin();

}


void loop(void)
{

    int count = 0;

    for (uint8_t addr = 1; addr < 127; addr++) {
        Wire.beginTransmission(addr);
        uint8_t err = Wire.endTransmission();

        if (err == 0) {
            TS_LOGI("I2C", "device found: 0x%02X", addr);
            count++;
        }

        delay(5);
    }

    TS_LOGI("I2C", "scan done. found=%d", count);

    delay(3000);

}




