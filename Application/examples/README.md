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

リポジトリ取得直後の`Application/user_sketch.cpp`にはBlinkサンプルが設定されています。
まずBlinkをビルド・実機デバッグしてLED点滅を確認し、その後、学習の流れに沿って各サンプルへ進んでください。

利用するサンプルを`Application/user_sketch.cpp`として配置してビルドします。
各サンプルの目的、必要なハードウェア、実行方法は各ディレクトリのREADMEを参照してください。

``` bat
copy examples\03_sensor\mpu6886\acc.cpp user_sketch.cpp
```

## 実行時の注意

SEGGER RTT
Viewerには、ビルド完了時に表示される最新の`SEGGER_RTT address:`を設定してください。
RTT Control Blockのアドレスはビルド内容によって変化する場合があります。

I2C
Scannerが`found=0`となった場合は、ボードと接続センサの電源を一度OFF/ONすることも
切り分け方法として試してください。ソフトの再書き込みだけでは、外付けI2Cデバイス側の状態が
残る場合があります。
