# OSS Portingに挑戦！

Arduino向けOSSをT-Sketch上で利用できるか試行した記録です。

対象     |結果      |対応
-------|-------|--------------------------------------------
MPU6886|動作確認|OSSドライバを無修正で利用
QMP6988|動作確認|`reset()`呼び出しを無効化
SHT3x|Timeout|ビルド・実行まで確認。実測値取得には至らず

## MPU6886

`MPU6886/I2C_MPU6886`のOSSを利用し、3軸加速度を取得しました。検証した`.cpp`
/ `.h`は原典とのバイナリ比較で相違なしでした。

## QMP6988

M5Unit-ENV由来のQMP6988ドライバとI2C関連コードを利用しました。初期化時の`reset()`呼び出しを無効化する小変更で、温度・気圧・高度を取得しました。

``` text
QMP6988 begin OK
temp=27.05 C press=1009.08 hPa altitude=36.29 m
```

## SHT3x

Arduino向けSHT3xライブラリはビルド・実行まで到達しましたが、測定データ受信時にTimeoutとなりました。

``` text
SHT3x begin
err=1 temp=0.00 C, hum=0.00 %
```

同じSHT30実機は`examples/03_sensor/sht30`では正常に取得できています。

``` text
MPU6886 : 無修正で動作
QMP6988 : 小変更で動作
SHT3x   : 追加対応が必要
```

各第三者OSSの著作権・利用条件は、それぞれの原典ディレクトリ内の`LICENSE`、`README.md`等を参照してください。
