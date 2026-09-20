/*
 * ts_mpu6886.cpp
 *
 *  Created on: 2026/05/13
 *      Author: yoshi
 */


#include "ts_mpu6886.hpp"

#define MPU6886_WHO_AM_I      0x75
#define MPU6886_PWR_MGMT_1    0x6B
#define MPU6886_ACCEL_CONFIG  0x1C
#define MPU6886_GYRO_CONFIG   0x1B
#define MPU6886_ACCEL_XOUT_H  0x3B
#define MPU6886_TEMP_OUT_H    0x41
#define MPU6886_GYRO_XOUT_H   0x43

TS_MPU6886::TS_MPU6886(uint8_t address)
    : _addr(address),
      _accel_range(ACCEL_2G),
      _gyro_range(GYRO_250DPS),
      _accel_lsb_per_g(16384.0f),
      _gyro_lsb_per_dps(131.0f)
{
}

bool TS_MPU6886::begin()
{
    uint8_t whoami = 0;

    if (!readReg(MPU6886_WHO_AM_I, &whoami)) {
        return false;
    }

    if (whoami != 0x19) {
        return false;
    }

    // Wake up
    if (!writeReg(MPU6886_PWR_MGMT_1, 0x00)) {
        return false;
    }

    delay(100);

    if (!setAccelRange(_accel_range)) {
        return false;
    }

    if (!setGyroRange(_gyro_range)) {
        return false;
    }

    return true;
}

bool TS_MPU6886::setAccelRange(AccelRange range)
{
    uint8_t value = 0;

    switch (range) {
    case ACCEL_2G:
        value = 0x00;
        _accel_lsb_per_g = 16384.0f;
        break;
    case ACCEL_4G:
        value = 0x08;
        _accel_lsb_per_g = 8192.0f;
        break;
    case ACCEL_8G:
        value = 0x10;
        _accel_lsb_per_g = 4096.0f;
        break;
    case ACCEL_16G:
        value = 0x18;
        _accel_lsb_per_g = 2048.0f;
        break;
    default:
        return false;
    }

    if (!writeReg(MPU6886_ACCEL_CONFIG, value)) {
        return false;
    }

    _accel_range = range;
    return true;
}

bool TS_MPU6886::setGyroRange(GyroRange range)
{
    uint8_t value = 0;

    switch (range) {
    case GYRO_250DPS:
        value = 0x00;
        _gyro_lsb_per_dps = 131.0f;
        break;
    case GYRO_500DPS:
        value = 0x08;
        _gyro_lsb_per_dps = 65.5f;
        break;
    case GYRO_1000DPS:
        value = 0x10;
        _gyro_lsb_per_dps = 32.8f;
        break;
    case GYRO_2000DPS:
        value = 0x18;
        _gyro_lsb_per_dps = 16.4f;
        break;
    default:
        return false;
    }

    if (!writeReg(MPU6886_GYRO_CONFIG, value)) {
        return false;
    }

    _gyro_range = range;
    return true;
}

bool TS_MPU6886::readAccelRaw(int16_t *x, int16_t *y, int16_t *z)
{
    uint8_t buf[6];

    if (!readBytes(MPU6886_ACCEL_XOUT_H, buf, 6)) {
        return false;
    }

    *x = makeInt16(buf[0], buf[1]);
    *y = makeInt16(buf[2], buf[3]);
    *z = makeInt16(buf[4], buf[5]);

    return true;
}

bool TS_MPU6886::readGyroRaw(int16_t *x, int16_t *y, int16_t *z)
{
    uint8_t buf[6];

    if (!readBytes(MPU6886_GYRO_XOUT_H, buf, 6)) {
        return false;
    }

    *x = makeInt16(buf[0], buf[1]);
    *y = makeInt16(buf[2], buf[3]);
    *z = makeInt16(buf[4], buf[5]);

    return true;
}

bool TS_MPU6886::readTemperatureRaw(int16_t *raw)
{
    uint8_t buf[2];

    if (!readBytes(MPU6886_TEMP_OUT_H, buf, 2)) {
        return false;
    }

    *raw = makeInt16(buf[0], buf[1]);
    return true;
}

bool TS_MPU6886::readAccelG(float *x, float *y, float *z)
{
    int16_t rx, ry, rz;

    if (!readAccelRaw(&rx, &ry, &rz)) {
        return false;
    }

    *x = (float)rx / _accel_lsb_per_g;
    *y = (float)ry / _accel_lsb_per_g;
    *z = (float)rz / _accel_lsb_per_g;

    return true;
}

bool TS_MPU6886::readGyroDps(float *x, float *y, float *z)
{
    int16_t rx, ry, rz;

    if (!readGyroRaw(&rx, &ry, &rz)) {
        return false;
    }

    *x = (float)rx / _gyro_lsb_per_dps;
    *y = (float)ry / _gyro_lsb_per_dps;
    *z = (float)rz / _gyro_lsb_per_dps;

    return true;
}

bool TS_MPU6886::readTemperatureC(float *temp_c)
{
    int16_t raw;

    if (!readTemperatureRaw(&raw)) {
        return false;
    }

    *temp_c = ((float)raw / 326.8f) + 25.0f;
    return true;
}

bool TS_MPU6886::readAllRaw(int16_t *ax, int16_t *ay, int16_t *az,
                            int16_t *temp,
                            int16_t *gx, int16_t *gy, int16_t *gz)
{
    uint8_t buf[14];

    if (!readBytes(MPU6886_ACCEL_XOUT_H, buf, 14)) {
        return false;
    }

    *ax   = makeInt16(buf[0],  buf[1]);
    *ay   = makeInt16(buf[2],  buf[3]);
    *az   = makeInt16(buf[4],  buf[5]);
    *temp = makeInt16(buf[6],  buf[7]);
    *gx   = makeInt16(buf[8],  buf[9]);
    *gy   = makeInt16(buf[10], buf[11]);
    *gz   = makeInt16(buf[12], buf[13]);

    return true;
}

bool TS_MPU6886::writeReg(uint8_t reg, uint8_t value)
{
    Wire.beginTransmission(_addr);
    Wire.write(reg);
    Wire.write(value);

    return (Wire.endTransmission() == 0);
}

bool TS_MPU6886::readReg(uint8_t reg, uint8_t *value)
{
    Wire.beginTransmission(_addr);
    Wire.write(reg);

    if (Wire.endTransmission() != 0) {
        return false;
    }

    if (Wire.requestFrom(_addr, (uint8_t)1) != 1) {
        return false;
    }

    int v = Wire.read();
    if (v < 0) {
        return false;
    }

    *value = (uint8_t)v;
    return true;
}

bool TS_MPU6886::readBytes(uint8_t reg, uint8_t *buf, uint8_t len)
{
    Wire.beginTransmission(_addr);
    Wire.write(reg);

    if (Wire.endTransmission() != 0) {
        return false;
    }

    if (Wire.requestFrom(_addr, len) != len) {
        return false;
    }

    for (uint8_t i = 0; i < len; i++) {
        int v = Wire.read();
        if (v < 0) {
            return false;
        }
        buf[i] = (uint8_t)v;
    }

    return true;
}

int16_t TS_MPU6886::makeInt16(uint8_t high, uint8_t low)
{
    return (int16_t)(((uint16_t)high << 8) | low);
}

