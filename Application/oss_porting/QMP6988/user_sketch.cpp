/*
 * user_sketch.cpp
 *
 *  Created on: 2026/05/19
 *      Author: yoshi
 */
#include "ts.h"

#include "QMP6988.h"
#define QMP_ADDR  0x70
static QMP6988 qmp;

void scan_i2c()
{
    TS_LOGI("SCAN", "I2C scan start");

    for (uint8_t addr = 0x08; addr <= 0x77; addr++) {
        Wire.beginTransmission(addr);
        uint8_t err = Wire.endTransmission();

        if (err == 0) {
            TS_LOGI("SCAN", "found addr=0x%02X", addr);
        }
    }

    TS_LOGI("SCAN", "I2C scan end");
}


static uint8_t read_reg(uint8_t addr, uint8_t reg)
{
    Wire.beginTransmission(addr);
    Wire.write(reg);
    uint8_t err = Wire.endTransmission();

    uint8_t n = Wire.requestFrom(addr, 1);
    uint8_t v = 0;

    if (n > 0) {
        v = Wire.read();
    }

    TS_LOGI("REG", "addr=0x%02X reg=0x%02X err=%d n=%d val=0x%02X",
            addr, reg, err, n, v);

    return v;
}
void setup()
{
    Wire.begin();
    delay(100);

    scan_i2c();

    TS_LOGI("QMP", "QMP6988 test start");
    read_reg(QMP_ADDR, 0xD1);  // CHIP ID。期待値 0x5C
    read_reg(QMP_ADDR, 0xF4);  // CTRL_MEAS
    read_reg(QMP_ADDR, 0xF5);  // CONFIG
    bool ok = qmp.begin(
        &Wire,
        QMP_ADDR,
        21,
        22,
        400000U
    );

    if (!ok) {
        TS_LOGE("QMP", "QMP6988 begin failed");
        return;
    }
    read_reg(QMP_ADDR, 0xD1);  // CHIP ID。期待値 0x5C
    read_reg(QMP_ADDR, 0xF4);  // CTRL_MEAS
    read_reg(QMP_ADDR, 0xF5);  // CONFIG
    TS_LOGI("QMP", "QMP6988 begin OK");
}

void loop()
{
    static uint32_t last_ms = 0;
    uint32_t now = millis();

    if ((now - last_ms) >= 1000) {
        last_ms = now;

        Wire.beginTransmission(QMP6988_SLAVE_ADDRESS_L);
        Wire.write(0xF7);   // pressure/temp raw start
        uint8_t err = Wire.endTransmission();

        uint8_t n = Wire.requestFrom(QMP6988_SLAVE_ADDRESS_L, 6);

        uint8_t b[6] = {0};
        for (uint8_t i = 0; i < n && i < 6; i++) {
            b[i] = Wire.read();
        }

        TS_LOGI("RAW",
                "err=%d n=%d F7=%02X F8=%02X F9=%02X FA=%02X FB=%02X FC=%02X",
                err, n, b[0], b[1], b[2], b[3], b[4], b[5]);

        if (qmp.update()) {
            TS_LOGI("QMP",
                    "temp=%.2f C press=%.2f hPa altitude=%.2f m",
                    qmp.cTemp,
                    qmp.pressure/100,
                    qmp.altitude);
        } else {
            TS_LOGW("QMP", "update failed");
        }
    }
}
