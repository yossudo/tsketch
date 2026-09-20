#include "ts/ts.h"
#include "SHT3x.h"

#if 1
static SHT3x sht;
#else
static SHT3x Sensor(0x44,
                    SHT3x::Zero,
                    255,
                    SHT3x::SHT30,
                    SHT3x::Single_HighRep_NoClockStretch);
#endif

void setup()
{
    Wire.begin();
    delay(100);

    TS_LOGI("MAIN", "SHT3x begin");

    //sht.SetTimeout(1000);
    sht.Begin();
    delay(100);
}

void loop()
{
    sht.UpdateData();
    uint8_t err = sht.GetError();

    float temp = sht.GetTemperature();
    float hum  = sht.GetRelHumidity();

    TS_LOGI("SHT",
            "err=%d temp=%.2f C, hum=%.2f %%",
            err,
            temp,
            hum);

    delay(1000);
}
