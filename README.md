# T-Sketch

**From Sketch to Real-Time Systems**

T-Sketch は、Arduino のような `setup()` / `loop()` 形式から始めて、
センサ、リアルタイム処理、簡単な AI 推論へ段階的に進むための T-Kernel
ベースの教育用フレームワークです。

TRON / T-Kernel に初めて触れる人が、最初から RTOS
固有の知識を要求されるのではなく、
まず「動いた」という体験を得て、その先にあるリアルタイムシステムへ進めることを目指しています。

------------------------------------------------------------------------

## 1. 概要

マイコン学習では Arduino のようなスケッチ形式が広く利用されています。

一方、リアルタイム OS を使った組込み開発では、タスク、優先度、同期など、
初学者にとって新しい概念が一度に現れます。

T-Sketch では、その間を次のような学習経路でつなぎます。

``` text
Blink
  ↓
Button / GPIO
  ↓
I2C
  ↓
Sensor
  ↓
Real-Time
  ↓
AI
```

最初は Arduino に近いコードを書きながら、 必要になった段階で T-Kernel
の機能へ進む構成です。

------------------------------------------------------------------------

## 2. 開発環境・ハードウェア

### ターゲット

-   Renesas FPB-RA4E1
-   T-Kernel / μT-Kernel
-   Renesas e² studio / FSP

### センサ接続

FPB-RA4E1 には GROVE コネクタがないため、 Arduino UNO 互換コネクタに
GROVE シールドを装着してセンサを接続しています。

使用した主なセンサは次のとおりです。

-   M5Stack用温湿度気圧センサユニット ENV III
    -   SHT30 : 温湿度
    -   QMP6988 : 気圧
-   M5Stack用6軸IMUユニット
    -    MPU6886 : 3軸加速度

また、GROVE シールドは以下を使用しました。

- SeeedStudio Grove-ベースシールドV2

これらは低価格かつ入手しやすい、さらにはんだ付け不要でセンサを追加できるため、教育用に適した部材です。

<img src="doc/02_Program_Overview/tsketch_overview.png" width="50%">

------------------------------------------------------------------------

## 3. GitHub からの導入と動作確認

本リポジトリは、GitHub から新規に clone した環境を e² studio に Import
し、 ビルド、GDB/J-Link による実機デバッグまで再現確認しています。

### 3.1 リポジトリの clone

Git リポジトリは、e² studio の workspace とは別のディレクトリへ clone
することを推奨します。

``` text
例:

C:\work\tsketch\                 ← Git clone したプロジェクト
C:\Users\...\workspace_fsp640\   ← e² studio workspace
```

Eclipse / e² studio では、workspace
側にもプロジェクト情報が保持されます。 同じプロジェクトのコピーを
workspace
内に複数置いたり、同じプロジェクト名を持つコピーを混在させたりすると、
ビルドやデバッグ設定が正しく認識されない場合があります。

バックアップにはディレクトリコピーではなく、Git の commit / branch / tag
の利用を推奨します。

### 3.2 e² studio への Import

clone 後、e² studio から次の手順でプロジェクトを Import します。

``` text
File
  → Import...
    → General
      → Existing Projects into Workspace
```

clone した `tsketch` ディレクトリを指定して Import してください。

Git 管理しているディレクトリをそのまま使用する場合は、
`Copy projects into workspace` を OFF にします。

T-Sketch の e² studio プロジェクト設定には、`.project`、`.cproject`、
`.settings/`
などが含まれています。これらもプロジェクトの再現に必要なため、
リポジトリで管理しています。

### 3.3 最初の動作確認

clone 直後の `Application/user_sketch.cpp` には Blink を設定しています。

まずはプロジェクトを Build し、GDB/J-Link で実機デバッグを開始して、
FPB-RA4E1 の LED が点滅することを確認してください。

``` cpp
#include "ts/ts.h"

void setup()
{
    pinMode(LED_BUILTIN, OUTPUT);
}

void loop()
{
    digitalWrite(LED_BUILTIN, HIGH);
    delay(500);

    digitalWrite(LED_BUILTIN, LOW);
    delay(500);
}
```

Blink が動作すれば、T-Sketch
の基本的なビルド・書き込み・実行環境の確認は完了です。
その後、`Application/examples` の各サンプルへ進んでください。

------------------------------------------------------------------------

## 4. T-Sketch の基本

ユーザープログラムは Arduino と同様に `setup()` / `loop()`
から始められます。

``` cpp
#include "ts/ts.h"

void setup()
{
    // initialization
}

void loop()
{
    // repeated processing
}
```

T-Sketch は GPIO、時間、I2C、ログなどについて Arduino に近い API
を提供します。

``` cpp
pinMode()
digitalWrite()
digitalRead()
delay()
millis()

Wire.begin()
Wire.beginTransmission()
Wire.endTransmission()
```

Arduino 完全互換を目的とするものではなく、 分かりやすい入口を残しながら
T-Kernel の機能へ進むためのフレームワークです。

------------------------------------------------------------------------

## 5. サンプル教材

サンプルは `Application/examples` にまとめています。

リポジトリ取得直後は `01_basic/Blink` 相当を
`Application/user_sketch.cpp` に設定しています。 まず Blink
で開発環境を確認し、その後、学習目的に応じて各サンプルを試してください。

``` text
examples/
├─ 01_basic/
│  ├─ Blink/
│  └─ Button/
├─ 02_io/
│  └─ I2CScanner/
├─ 03_sensor/
│  ├─ sht30/
│  └─ mpu6886/
├─ 04_realtime/
│  └─ HelloRealtime/
└─ 05_ai/
   └─ ComfortAI/
```

### 01_basic --- Blink / Button

最初のステップです。

LED 点滅とボタン入力を使い、 `setup()` / `loop()` と GPIO
の基本を体験します。

### 02_io --- I2C Scanner

Arduino の `Wire` に近い API を使って I2C バスを走査します。

実機では次のデバイスを確認しました。

``` text
0x44  SHT30
0x68  MPU6886
0x70  QMP6988
```

### 03_sensor --- SHT30 / MPU6886

SHT30 から温度・湿度を取得します。

``` text
[I][SHT30] temp=27.84 C, hum=69.95 %
$ENV,27.84,69.95
```

MPU6886 では3軸加速度を取得し、 SEGGER RTT と Serial Studio
を使ってリアルタイムに可視化します。

``` text
$ACC,-0.0890,-0.5550,0.9050
```

<img src="Application/examples/03_sensor/mpu6886/serial-studio_graph_sample.png" width="50%">

### 04_realtime --- HelloRealtime

表側の `loop()` では LED を点滅させながら、
バックグラウンドではボタン入力を監視します。

``` text
              T-Sketch
                  |
          +-------+-------+
          |               |
          v               v
       loop()       Background Task
          |               |
      LED Blink       Button Watch
          |               |
          +-------+-------+
                  |
            同時に動作
```

「表の処理を動かしながら、裏でも別の処理が動く」ことを通して、
リアルタイム OS による複数並列処理(マルチタスク)を体験します。

### 05_ai --- ComfortAI

SHT30 から取得した温度・湿度を入力し、 PC
上で学習した小規模ニューラルネットワークをマイコン上で推論します。

``` text
Temperature ─┐
             ├─ 4 hidden units ─ 1 output
Humidity ────┘

2 → 4 → 1
```

推論結果は LED とログで確認できます。

``` text
[I][AI] temp=27.85 C hum=69.10 % predict=0 UNCOMFORTABLE
$COMFORT,27.85,69.10,0
```

温湿度が判定境界付近にあると結果が行き来し、
環境が変化して境界から離れると判定が安定する様子も実機で確認できます。

------------------------------------------------------------------------

## 6. SEGGER RTT

ログ出力には SEGGER RTT を利用しています。

``` cpp
TS_LOGI("MAIN", "Hello T-Sketch");
```

RTT Control Block のアドレスはビルド内容によって変化する場合があります。

Post-build 処理で `print_rtt_addr.bat` が `tsketch.map` を解析し、
ビルド終了時にアドレスを表示します。(ビルドコンソールウインドウの中に自動表示)

``` text
SEGGER RTTのコントロールブロックアドレス表示
(SEGGER_RTT_Viewerでconnect時に指定すること！)

SEGGER_RTT address: 0x........
```

SEGGER RTT Viewer では、固定値ではなく、
そのビルドで表示された最新のアドレスを指定します。

------------------------------------------------------------------------

## 7. Serial Studio によるリアルタイム可視化

MPU6886 サンプルでは、SEGGER RTT のデータを PC 側から TCP で取得し、
Serial Studio の Quick Plot で3軸加速度を可視化できます。

``` text
MPU6886
   │ I2C
   ▼
FPB-RA4E1 / T-Sketch
   │ SEGGER RTT
   ▼
J-Link RTT Server
   │ TCP localhost:19021
   ▼
Serial Studio
   │ Quick Plot
   ▼
X / Y / Z graph
```

Serial Studio の設定例:

``` text
I/O Interface : Network Socket
Socket Type   : TCP
Address       : 127.0.0.1
Port          : 19021
Mode          : Quick Plot
```

MPU6886 サンプルでは Quick Plot 用に、

``` text
$ACC,x,y,z
```

の形式で出力します。

Serial Studio の Quick Plot は、設定を作り込まずにセンサ値の変化を
視覚的に確認する教材として利用しています。(Arduino
IDEのシリアルプロッタ機能相当)

------------------------------------------------------------------------

## 8. Arduino OSS の活用

T-Sketch では Arduino に近い API を用意することで、 既存の Arduino 向け
OSS を活用できる可能性も検証しました。

検証結果は `Application/oss_porting` にまとめています。

  対象|結果|対応
  ----|----|-------------------
  MPU6886|動作確認|OSS ドライバを無修正で利用
  QMP6988|動作確認|`reset()` 呼び出しを無効化
  SHT3x|Timeout|ビルド・実行まで確認。実測値取得には至らず

-   MPU6886 は OSS ドライバを無修正で利用できました。

-   QMP6988 は初期化時の `reset()` 呼び出しを無効化する小変更で、
    温度・気圧・高度を取得できました。

-   SHT3x はビルド・実行まで到達しましたが、 測定データ受信時に Timeout
    となりました。 同じ SHT30 実機は T-Sketch のシンプルな SHT30
    サンプルでは正常に動作しています。

成功例だけでなく、既存 OSS がそのまま利用できる場合と、
プラットフォーム差を吸収する必要がある場合の両方を検証例として残しています。

第三者 OSS の著作権および利用条件は、 各原典ディレクトリに含まれる
`LICENSE`、`README.md` 等を参照してください。

------------------------------------------------------------------------

## 9. I2C 使用時の注意

複数のセンササンプルや OSS ドライバを続けて試したあと、 I2C Scanner
でデバイスを検出できなくなる場合がありました。

``` text
scan done. found=0
```

実機確認では、FPB-RA4E1 と接続センサの電源を一度 OFF にし、 再度 ON
にすることで復帰しました。

プログラムの再書き込みだけでは外付け I2C
デバイス側の状態が残る場合があるため、 I2C
の応答がおかしい場合の切り分け方法として電源再投入を試してください。

------------------------------------------------------------------------

## 10. ソース構成

主要部分は次のように構成しています。

``` text
Application/
├─ app_main.c
├─ user_sketch.cpp
│
├─ examples/
│  ├─ 01_basic/
│  ├─ 02_io/
│  ├─ 03_sensor/
│  ├─ 04_realtime/
│  └─ 05_ai/
│
├─ oss_porting/
├─ SEGGER_RTT/
│
└─ ts/
   ├─ Arduino.h
   ├─ Wire.h
   ├─ ts.h
   ├─ ts_sketch.*
   ├─ ts_gpio.*
   ├─ ts_wire.*
   ├─ ts_time.*
   ├─ ts_log.*
   ├─ ts_button.*
   ├─ ts_kernel.*
   └─ ts_syscall.c
```

各ディレクトリには README を配置し、
サンプルの目的や使い方、検証結果を記載しています。

------------------------------------------------------------------------

## 11. T-Sketch が目指すもの

T-Sketch の目的は、Arduino を T-Kernel
上にそのまま再現することではありません。

``` text
「LED が点いた」
       ↓
「センサが読めた」
       ↓
「グラフで動きが見えた」
       ↓
「表と裏で処理が同時に動いた」
       ↓
「センサ値から AI が判断した」
```

という小さな成功体験を積み重ねながら、 組込みシステム、リアルタイム
OS、AI へ自然に進める入口を作ることを目指しています。

<div align="center" style="text-align: center; font-size: 28px; font-weight: bold;">
From Sketch to Real-Time Systems.
</div> 

## 12. 参考ドキュメント
- [T-Sketchプログラム計画書](doc/01_program_plan/20260314TRONプロコン2026プログラム計画書.pdf) - TRONプログラミングコンテスト2026エントリ時に提出したプログラム計画書
- [T-Sketch紹介資料](doc/02_Program_Overview/T-Sketch紹介.pdf) - TRONプログラミングコンテスト2026応募時に提出したT-Sketch紹介資料

## 13. TRONプログラミングコンテスト2026 入賞をいただきました！
- [TRONプログラミングコンテスト2026・結果発表](https://www.tron.org/ja/programming_contest-2026/programming_contest_2026_awards/) - 2026 TRON Symposium-TRONSHOW- @渋谷パルコDGビル18Fカンファレンスホール「Dragon Gate」にて表彰式に参加！(2026/12/10)
  
  ![集合写真](https://www.tron.org/ja/wp-content/uploads/sites/2/2026/12/tpc-500x141.png)

- [TRONプログラミングコンテスト2026表彰式発表向け資料](doc/03_Finalist_Pitch/20261128TRONプログラミングコンテスト2026発表資料.pdf) - 表彰式でのピッチ資料
- [TRONプログラミングコンテスト2026表彰式発表向け資料(english)](doc/03_Finalist_Pitch/20261128T-Sketch_TRON2026_EN.pdf) - Pitch for the Award Ceremony
- [TRONプログラミングコンテスト2026表彰作品一覧冊子向け資料](doc/03_Finalist_Pitch/20261128表彰作品一覧冊子用原稿_須藤.docx) - 表彰作品一覧冊子向け原稿
