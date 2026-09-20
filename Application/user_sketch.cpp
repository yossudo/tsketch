#include "ts/ts.h"

static TS_MPU6886 imu;

static uint32_t prev_ms = 0;

void setup(void)
{
    TS_LOGI("MAIN", "MPU6886 millis sample");

    Wire.begin();

    if (!imu.begin()) {

        TS_LOGE("MPU6886",
                "begin failed");

        while (1) {
            delay(1000);
        }
    }

    imu.setAccelRange(TS_MPU6886::ACCEL_2G);
    imu.setGyroRange(TS_MPU6886::GYRO_250DPS);

    TS_LOGI("MPU6886", "begin ok");
}

void loop(void)
{
    uint32_t now = millis();

    /*
     * 10ms周期
     */
    if ((uint32_t)(now - prev_ms) >= 10) {

        prev_ms = now;

        float ax, ay, az;

        if (imu.readAccelG(&ax, &ay, &az)) {

 /*
            TS_LOGI("ACC",
                    "x=%.3fG y=%.3fG z=%.3fG",
                    ax, ay, az);
*/

            /*
             * plotter用
             */
            printf("$ACC,%.3f,%.3f,%.3f\r\n",
                   ax, ay, az);

        } else {

            TS_LOGE("MPU6886",
                    "read failed");
        }
    }

    /*
     * CPU占有防止
     */
    //delay(1);
}
