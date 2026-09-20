/*
 * ComfortAI.cpp
 *
 * SHT30 + Small Neural Network
 */

#include "ts/ts.h"
#include <stdio.h>
#include <math.h>

#define LED_UNCOMFORTABLE  LED1_PIN
#define LED_COMFORTABLE    LED2_PIN

#define SHT30_ADDR 0x44


/* =========================================================
 * ComfortAI model
 *
 * Input  : temperature, humidity
 * Hidden : 4 neurons (tanh)
 * Output : binary classification
 *
 * Network:
 *   2 -> 4 -> 1
 * =========================================================
 */

/* StandardScaler parameters */
static const float mean[2] = {
    24.0f,
    50.0f
};

static const float scale[2] = {
    4.47213595f,
    16.32993162f
};

/* Input -> Hidden weights */
static const float w1[2][4] = {
    {
         0.24881566f,
         3.00754866f,
        -2.79197528f,
        -5.15838451f
    },
    {
        -4.94627204f,
        -4.39310296f,
        -1.11753436f,
        -1.03179449f
    }
};

/* Hidden layer bias */
static const float b1[4] = {
    -4.20664223f,
     2.92654390f,
    -2.45451707f,
     4.17868692f
};

/* Hidden -> Output weights */
static const float w2[4] = {
    -8.36691031f,
     8.38798958f,
    -0.68182095f,
     7.89316921f
};

/* Output bias */
static const float b2 = -17.69138941f;


/* =========================================================
 * AI inference
 * =========================================================
 */

static int predict(float temp, float hum)
{
    float x[2];
    float h[4];

    /* StandardScaler */
    x[0] = (temp - mean[0]) / scale[0];
    x[1] = (hum  - mean[1]) / scale[1];

    /* Hidden layer */
    for (int j = 0; j < 4; j++) {

        float z =
            x[0] * w1[0][j] +
            x[1] * w1[1][j] +
            b1[j];

        h[j] = tanhf(z);
    }

    /* Output layer */
    float z =
        h[0] * w2[0] +
        h[1] * w2[1] +
        h[2] * w2[2] +
        h[3] * w2[3] +
        b2;

    return (z >= 0.0f) ? 1 : 0;
}


/* =========================================================
 * SHT30
 * =========================================================
 */

static bool readSHT30(float *temp_c, float *humidity)
{
    /* High repeatability measurement,
       clock stretching disabled */
    Wire.beginTransmission(SHT30_ADDR);
    Wire.write(0x24);
    Wire.write(0x00);

    if (Wire.endTransmission() != 0) {
        TS_LOGE("SHT30", "command failed");
        return false;
    }

    delay(20);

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

    uint16_t raw_t =
        ((uint16_t)t_msb << 8) | t_lsb;

    uint16_t raw_h =
        ((uint16_t)h_msb << 8) | h_lsb;

    *temp_c =
        -45.0f +
        175.0f * ((float)raw_t / 65535.0f);

    *humidity =
        100.0f * ((float)raw_h / 65535.0f);

    return true;
}


/* =========================================================
 * T-Sketch
 * =========================================================
 */

void setup()
{
    ts_time_init();

    TS_LOGI("MAIN", "ComfortAI start");
    TS_LOGI("AI", "network: 2 -> 4 -> 1");

    pinMode(LED_UNCOMFORTABLE, OUTPUT);
    pinMode(LED_COMFORTABLE, OUTPUT);

    digitalWrite(LED_UNCOMFORTABLE, LOW);
    digitalWrite(LED_COMFORTABLE, LOW);

    Wire.begin();
}


void loop()
{
    float temp;
    float hum;

    if (readSHT30(&temp, &hum)) {

        int result = predict(temp, hum);

        if (result == 1) {

            /* Comfortable */
            digitalWrite(LED_UNCOMFORTABLE, LOW);
            digitalWrite(LED_COMFORTABLE, HIGH);

        }
        else {

            /* Uncomfortable */
            digitalWrite(LED_UNCOMFORTABLE, HIGH);
            digitalWrite(LED_COMFORTABLE, LOW);
        }

        TS_LOGI(
            "AI",
            "temp=%.2f C hum=%.2f %% predict=%d %s",
            temp,
            hum,
            result,
            result ? "COMFORTABLE" : "UNCOMFORTABLE"
        );

        /* Serial Studio */
        printf(
            "$COMFORT,%.2f,%.2f,%d\r\n",
            temp,
            hum,
            result
        );
    }

    delay(1000);
}
