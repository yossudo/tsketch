# T-Sketch Framework

`Application/ts`はT-Sketchのフレームワーク本体です。T-Kernel上でArduinoに慣れた利用者が`setup()`
/
`loop()`を入口に、GPIO、I2C、センサ、リアルタイム処理へ段階的に進むことを目的としています。

## 構成

``` text
user_sketch.cpp
      │ setup() / loop()
      ▼
T-Sketch API
GPIO / Time / Wire / Log / Button / Kernel
      ▼
T-Kernel / Renesas FSP
      ▼
FPB-RA4E1
```

主な実装は`ts_sketch`、`ts_gpio`、`ts_wire`、`ts_time`、`ts_log`、`ts_button`、`ts_kernel`、`ts_syscall`です。

## Wire / I2C

Arduinoの`Wire`に近いI2C
APIを提供します。この互換APIによりMPU6886のArduino向けOSSを無修正で動作させることができました。一方、QMP6988は小変更、SHT3xは追加対応が必要でした。Arduino完全互換を目的とするものではありません。

## Log / SEGGER RTT

`TS_LOGI()`等のログはSEGGER RTTで確認できます。RTT Control
Blockアドレスはビルド内容によって変化する場合があるため、Post-buildで表示される最新の`SEGGER_RTT address:`をRTT
Viewerへ設定してください。

## 学習経路

``` text
Blink → GPIO / Button → I2C → Sensor → Realtime → AI
```

実際の教材は`../examples/`を参照してください。
