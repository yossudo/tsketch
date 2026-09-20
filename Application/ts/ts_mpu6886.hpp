/*
 * ts_mpu6886.hpp
 *
 *  Created on: 2026/05/13
 *      Author: yoshi
 */

#ifndef TS_TS_MPU6886_HPP_
#define TS_TS_MPU6886_HPP_

#include <stdint.h>
#include "ts_wire.hpp"
#include "ts_time.h"

class TS_MPU6886 {
public:
    enum AccelRange {
        ACCEL_2G  = 0,
        ACCEL_4G  = 1,
        ACCEL_8G  = 2,
        ACCEL_16G = 3
    };

    enum GyroRange {
        GYRO_250DPS  = 0,
        GYRO_500DPS  = 1,
        GYRO_1000DPS = 2,
        GYRO_2000DPS = 3
    };

    explicit TS_MPU6886(uint8_t address = 0x68);

    bool begin();
    bool setAccelRange(AccelRange range);
    bool setGyroRange(GyroRange range);

    bool readAccelRaw(int16_t *x, int16_t *y, int16_t *z);
    bool readGyroRaw(int16_t *x, int16_t *y, int16_t *z);
    bool readTemperatureRaw(int16_t *raw);

    bool readAccelG(float *x, float *y, float *z);
    bool readGyroDps(float *x, float *y, float *z);
    bool readTemperatureC(float *temp_c);

    bool readAllRaw(int16_t *ax, int16_t *ay, int16_t *az,
                    int16_t *temp,
                    int16_t *gx, int16_t *gy, int16_t *gz);

private:
    uint8_t _addr;
    AccelRange _accel_range;
    GyroRange _gyro_range;
    float _accel_lsb_per_g;
    float _gyro_lsb_per_dps;

    bool writeReg(uint8_t reg, uint8_t value);
    bool readReg(uint8_t reg, uint8_t *value);
    bool readBytes(uint8_t reg, uint8_t *buf, uint8_t len);

    static int16_t makeInt16(uint8_t high, uint8_t low);
};



#endif /* TS_TS_MPU6886_HPP_ */
