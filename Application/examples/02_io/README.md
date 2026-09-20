# 02_io

## I2CScanner

`I2CScanner/I2CScanner.cpp`は`Wire` APIでI2Cバスを走査します。

ENV IIIとMPU6886を接続した実機では次を確認しました。

``` text
0x44  SHT30
0x68  MPU6886
0x70  QMP6988
```

センサ用プログラムやOSSドライバを続けて実行したあと`found=0`となる場合があります。実機確認ではボードとセンサの電源OFF/ONで復帰しました。
