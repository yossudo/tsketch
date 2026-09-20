# T-Sketch Examples

## 学習の流れ

``` text
01_basic  LED / Button
    ↓
02_io     I2C Scanner
    ↓
03_sensor SHT30 / MPU6886 + Serial Studio
    ↓
04_realtime T-Kernelリアルタイム処理
    ↓
05_ai     センサ値からAI推論
```

利用するサンプルを`Application/user_sketch.cpp`として配置してビルドします。

``` bat
copy examples\03_sensor\mpu6886\acc.cpp user_sketch.cpp
```

RTT
Viewerには、ビルド完了時に表示される最新の`SEGGER_RTT address:`を設定してください。I2C
Scannerが`found=0`となった場合は、ボードとセンサの電源OFF/ONも切り分けとして試してください。
