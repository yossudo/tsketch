# 03_sensor

I2CセンサをT-Sketchから利用する教材です。

## SHT30

`sht30/TempratureHumifity.cpp`でM5Stack ENV
IIIのSHT30から温度・湿度を取得します。

``` text
[I][SHT30] temp=27.84 C, hum=69.95 %
$ENV,27.84,69.95
```

## MPU6886 + Serial Studio

`mpu6886/user_sketch.cpp`で3軸加速度を取得し、SEGGER RTTとSerial
Studioを使ってリアルタイム可視化します。

![MPU6886 3-axis acceleration](mpu6886/serial-studio_graph_sample.png)

``` text
MPU6886 → I2C → T-Sketch → SEGGER RTT
        → TCP localhost:19021 → Serial Studio / Quick Plot
```

詳細は[mpu6886/README.md](mpu6886/README.md)を参照してください。
