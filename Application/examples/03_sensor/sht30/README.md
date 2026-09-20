# SHT30 Temperature / Humidity

M5Stack ENV III に搭載された SHT30
から、温度・湿度を取得するサンプルです。

## ハードウェア

-   FPB-RA4E1
-   Arduino UNO 互換コネクタ用 GROVE シールド
-   M5Stack ENV III
    -   SHT30: 温湿度センサ
    -   QMP6988: 気圧センサ

FPB-RA4E1 には GROVE コネクタがないため、Arduino UNO 互換コネクタに
GROVE シールドを装着し、I2C で ENV III を接続します。

## 実行

SHT30 の I2C アドレスは `0x44` です。

実行すると約1秒ごとに温度・湿度を取得します。

``` text
[I][SHT30] temp=27.84 C, hum=69.95 %
$ENV,27.84,69.95
```

`$ENV`
で始まる行は、センサ値を機械的に扱いやすい形式でも出力したものです。

## I2C が応答しない場合

I2C Scanner で SHT30 が検出されない場合は、ボードと接続センサの
電源を一度 OFF/ON してから再確認してください。

別のセンササンプルや OSS ドライバを実行したあとなど、 外付け I2C
デバイス側に状態が残る場合があります。

## 次のステップ

このサンプルで取得した温度・湿度は、`05_ai/ComfortAI` では
ニューラルネットワークへの入力として利用します。

``` text
SHT30
  ↓
Temperature / Humidity
  ↓
ComfortAI
  ↓
Comfortable / Uncomfortable
```
