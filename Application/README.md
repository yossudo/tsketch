# T-Sketch Application

T-Sketchは、T-Kernel上でArduinoの`setup()` /
`loop()`に近い書き方を使い、GPIO、I2C、センサ、リアルタイム処理、簡単なAI推論へ段階的に進む教育用フレームワークです。

## 構成

``` text
Application/
├─ app_main.c
├─ user_sketch.cpp
├─ examples/        サンプル教材
├─ oss_porting/     Arduino向けOSSの活用・ポーティング試行
├─ SEGGER_RTT/      SEGGER RTT
└─ ts/              T-Sketch本体
```

正式な教材は`examples/`に置き、使用するサンプルを`Application/user_sketch.cpp`としてビルドします。

## SEGGER RTT

RTT Control
Blockのアドレスはビルド内容によって変化する場合があります。固定値を使わず、ビルド完了時にPost-buildの`print_rtt_addr.bat`が表示する最新値をSEGGER
RTT Viewerへ設定してください。(ビルド後のコンソールに自動表示されます)

``` text
SEGGER RTT address: 0x........
```

## Serial Studio

`examples/03_sensor/mpu6886`では、MPU6886の3軸加速度をSEGGER
RTTからTCPでSerial Studioへ送り、Quick Plotで可視化します。

``` text
MPU6886 → I2C → T-Sketch → SEGGER RTT
        → TCP localhost:19021 → Serial Studio / Quick Plot
```

出力形式は`$ACC,x,y,z`です。

なお、Serial-Studioは以下からダウンロードできます。

https://serial-studio.com/

ただし、試用版のため一定期間(14日間)は無償ですが、それを超えると有償となります。また、githubで公開されているソースコード(GPLv3版)から自分でビルドするなら無償です。


## I2Cが応答しない場合

別のセンササンプルやOSSドライバを実行したあと、I2C
Scannerが`found=0`となる場合がありました。実機確認では、ボードと接続センサの電源を一度OFF/ONすると復帰しました。ソフトの再書き込みだけでは外付けデバイス側の状態が残る場合があるため、切り分け方法として電源再投入を試してください。

## 関連資料

-   [サンプル一覧](examples/README.md)
-   [OSSポーティング試行](oss_porting/README.md)
-   [T-Sketchフレームワーク](ts/README.md)
