/*
 * user_sketch.cpp
 *
 *  Created on: 2026/05/14
 *      Author: yoshi
 */
#include "ts.h"
#include "I2C_MPU6886.h"

I2C_MPU6886 imu;

void setup()
{
    Wire.begin();

    if (imu.begin() == 0) {
        TS_LOGI("MAIN", "imu ok");
    }
}

void loop()
{
    float ax, ay, az;

    imu.getAccel(&ax, &ay, &az);

    TS_LOGI("ACC",
            "x=%.2f y=%.2f z=%.2f",
            ax, ay, az);

    delay(100);
}


