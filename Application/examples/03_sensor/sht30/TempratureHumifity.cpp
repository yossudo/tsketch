/*
 * user_sketch.cpp
 *
 *  Created on: 2026/05/06
 *      Author: yoshi
 */


#include "ts/ts.h"
#include <stdio.h>

#define SHT30_ADDR 0x44

static bool readSHT30(float *temp_c, float *humidity)
{
    // SHT30: High repeatability measurement, clock stretching disabled
    Wire.beginTransmission(SHT30_ADDR);
    Wire.write(0x24);
    Wire.write(0x00);

    if (Wire.endTransmission() != 0) {
        TS_LOGE("SHT30", "command failed");
        return false;
    }

    delay(20);  // 測定待ち

    int n = Wire.requestFrom(SHT30_ADDR, 6);
    if (n != 6) {
        TS_LOGE("SHT30", "read failed: n=%d", n);
        return false;
    }

    uint8_t t_msb = Wire.read();
    uint8_t t_lsb = Wire.read();
    uint8_t t_crc = Wire.read();
    uint8_t h_msb = Wire.read();
    uint8_t h_lsb = Wire.read();
    uint8_t h_crc = Wire.read();

    (void)t_crc;
    (void)h_crc;

    uint16_t raw_t = ((uint16_t)t_msb << 8) | t_lsb;
    uint16_t raw_h = ((uint16_t)h_msb << 8) | h_lsb;

    *temp_c = -45.0f + 175.0f * ((float)raw_t / 65535.0f);
    *humidity = 100.0f * ((float)raw_h / 65535.0f);

    return true;
}

void setup()
{
    ts_time_init();

    TS_LOGI("MAIN", "SHT30 sample start");

    Wire.begin();
}

void loop()
{
    float temp;
    float hum;

    if (readSHT30(&temp, &hum)) {
        TS_LOGI("SHT30", "temp=%.2f C, hum=%.2f %%", temp, hum);

        // Serial Studio用
        printf("$ENV,%.2f,%.2f;\r\n", temp, hum);
    }

    delay(1000);
}

