# T-Sketch Framework

T-Sketchは、μT-Kernel 3.0上でArduinoライクな`setup()` / `loop()`形式のプログラミングを行うための小規模フレームワークです。

組込み開発やRTOSを初めて扱う利用者が、LED点滅やGPIO、I2Cセンサなどの身近な処理から入り、必要に応じてμT-Kernelのタスク制御へ進めることを目的としています。

本ディレクトリ`Application/ts/`には、スケッチ実行、GPIO、時間、ログ、I2C、ボタンなど、T-Sketchの基本機能を実装しています。

---

## 1. 全体構成

T-Sketchでは、ユーザは主に`Application/user_sketch.cpp`へ`setup()`と`loop()`を記述します。

```text
+--------------------------------------------------+
|               user_sketch.cpp                    |
|                                                  |
|        void setup()     void loop()              |
|                                                  |
|   LED / Button / Wire / Sensor / AI ...          |
+-------------------------+------------------------+
                          |
                          v
+--------------------------------------------------+
|             T-Sketch Framework                   |
|              Application/ts/                     |
|                                                  |
|  Sketch   GPIO   Time   Log   Wire   Button      |
|                                                  |
|  setup()/loop()形式と周辺機能を提供              |
+-------------------------+------------------------+
                          |
                          v
+--------------------------------------------------+
|                μT-Kernel 3.0                     |
|                                                  |
|  Task / Delay / Scheduler / System Time ...      |
+-------------------------+------------------------+
                          |
                          v
+--------------------------------------------------+
|         Renesas FSP / FPB-RA4E1 Hardware         |
|                                                  |
|          GPIO / I2C / MCU peripherals            |
+--------------------------------------------------+
```

T-SketchはμT-Kernelを隠して別のOSとして動作するものではありません。

`delay()`や`yield()`、スケッチ実行タスクなどの内部ではμT-Kernel APIを利用しており、利用者は簡単なスケッチから始めた後、必要に応じてμT-Kernel APIを直接利用できます。

---

## 2. スケッチの実行

T-Sketchの起点は`Application/app_main.c`の`usermain()`です。

`usermain()`ではT-Sketch用タスクを生成し、そのタスクからユーザの`setup()`と`loop()`を呼び出します。

```text
μT-Kernel起動
     |
     v
usermain()
     |
     +-- ts_time_init()
     |
     +-- tk_cre_tsk()
     |
     +-- tk_sta_tsk()
     |
     v
tsketch_task
     |
     +-- ts_call_setup()
     |       |
     |       +--> setup()       1回だけ実行
     |
     +-- while (1)
             |
             +-- ts_call_loop()
                     |
                     +--> loop()
                     |
                     +--> loop()
                     |
                     +--> ...
```

`app_main.c`ではT-Sketchタスクを以下の条件で生成しています。

```text
Priority : 10
Stack    : 2048 bytes
Attribute: TA_HLNG | TA_RNG0
```

`ts_sketch.cpp`はC側の`app_main.c`と、C++で記述されるユーザスケッチを接続するラッパです。

```text
app_main.c (C)
     |
     | ts_call_setup()
     | ts_call_loop()
     v
ts_sketch.cpp (C/C++ bridge)
     |
     +--> setup()
     +--> loop()
            |
            v
user_sketch.cpp (C++)
```

---

## 3. 最小スケッチ

最小構成では、ユーザは次のように記述できます。

```cpp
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

この形式からGPIO、I2C、センサ、タスク、AI推論へ段階的に発展させることを想定しています。

---

## 4. `ts.h`

`ts.h`はT-Sketchの基本ヘッダです。

ユーザスケッチから`ts.h`をインクルードすることで、主なT-Sketch機能を利用できます。

```text
ts.h
 |
 +-- ts_gpio.h
 +-- ts_time.h
 +-- ts_log.h
 +-- ts_sketch.h
 |
 +-- C++の場合
      |
      +-- ts_kernel.hpp
      +-- ts_button.hpp
      +-- ts_wire.hpp
      +-- ts_mpu6886.hpp
```

---

## 5. GPIO

### ファイル

```text
ts_gpio.h
ts_gpio.c
```

ArduinoライクなGPIO APIを提供します。

```cpp
pinMode(pin, mode);
digitalWrite(pin, value);
digitalRead(pin);
digitalToggle(pin);
```

主な定数は以下です。

```text
INPUT
OUTPUT
INPUT_PULLUP

HIGH
LOW

LED1_PIN
LED2_PIN
LED_BUILTIN
SW1_PIN
BTN
```

FPB-RA4E1では現在、以下を定義しています。

```text
LED1_PIN : BSP_IO_PORT_04_PIN_08
LED2_PIN : BSP_IO_PORT_04_PIN_07
SW1_PIN  : BSP_IO_PORT_02_PIN_05
```

`digitalWrite()` / `digitalRead()`はRenesas FSPのIOPORT APIを利用します。

```text
digitalWrite()
      |
      +--> R_IOPORT_PinWrite()

digitalRead()
      |
      +--> R_IOPORT_PinRead()
```

### `pinMode()`について

現在の`pinMode()`はAPI互換のために用意されていますが、実際のピン初期設定はFSP側のPin Configuratorに任せています。

そのため、スケッチで`pinMode()`を記述するだけでFSPのピン設定自体が変更されるわけではありません。

---

## 6. 時間制御

### ファイル

```text
ts_time.h
ts_time.c
```

以下のAPIを提供します。

```cpp
millis();
delay(ms);
delayMicroseconds(us);
```

### `millis()`

μT-Kernelのシステム時刻を`tk_get_tim()`で取得し、T-Sketch開始時からの経過時間をミリ秒で返します。

```text
millis()
   |
   +--> tk_get_tim()
```

### `delay()`

`delay()`は単純なCPUビジーループではなく、μT-Kernelの`tk_dly_tsk()`を使用します。

```text
User Sketch
    |
    | delay(500)
    v
T-Sketch
    |
    | tk_dly_tsk(500)
    v
μT-Kernel
    |
    +--> T-Sketchタスクを待ち状態へ
    |
    +--> 他の実行可能タスクをスケジュール可能
```

このため、スケッチ内で`delay()`している間も、別のμT-Kernelタスクを動作させる構成が可能です。

`delayMicroseconds()`は現在、NOPによるビジーウェイトで実装しています。

---

## 7. `yield()`

### ファイル

```text
ts_kernel.hpp
ts_kernel.cpp
```

`yield()`はμT-Kernelの実行可能キューをローテーションします。

```cpp
yield();
```

内部では次のAPIを呼び出します。

```text
yield()
   |
   +--> tk_rot_rdq(TPRI_RUN)
```

現在は主にI2C完了待ち処理で利用しています。

---

## 8. I2C / Wire

### ファイル

```text
Wire.h
ts_wire.hpp
ts_wire.cpp
```

ArduinoのWireライブラリに近い`TwoWire` APIを提供します。

グローバルオブジェクトとして`Wire`を定義しています。

```cpp
Wire.begin();

Wire.beginTransmission(address);
Wire.write(data);
Wire.endTransmission();

Wire.requestFrom(address, length);

while (Wire.available()) {
    int data = Wire.read();
}
```

### 内部構成

```text
User Sketch / Sensor Driver
          |
          | Wire API
          v
+---------------------------+
|         TwoWire           |
|      ts_wire.cpp          |
+-------------+-------------+
              |
              | Renesas FSP
              v
+---------------------------+
|     R_IIC_MASTER_*        |
+-------------+-------------+
              |
              v
          I2C Device
```

送受信完了はFSPのI2Cコールバック`i2c_master_callback()`で受け取ります。

```text
R_IIC_MASTER_Write()/Read()
          |
          v
      I2C transfer
          |
          v
i2c_master_callback()
          |
          +--> 完了イベントを保存
          +--> s_i2c_done = true
```

待機中は`yield()`を呼び出しており、100msでタイムアウトします。

送信バッファ、受信バッファは現在それぞれ32バイトです。

---

## 9. Button

### ファイル

```text
ts_button.hpp
ts_button.cpp
```

`TS_Button`クラスはGPIO入力を利用し、ボタン操作をイベントとして扱いやすくします。

主なAPI:

```cpp
TS_Button button(BTN);

button.begin();
button.update();

button.read();
button.fell();
button.rose();
button.clicked();
button.doubleClicked();
button.longPressed();
```

デフォルト値:

```text
Debounce     : 30 ms
Long press   : 1000 ms
Double click : 400 ms
```

`update()`を周期的に呼び出すことで状態を更新します。

```text
GPIO
 |
 v
digitalRead()
 |
 v
TS_Button::update()
 |
 +-- debounce
 |
 +-- fell / rose
 |
 +-- single click
 |
 +-- double click
 |
 +-- long press
```

---

## 10. Log

### ファイル

```text
ts_log.h
ts_log.c
```

以下のログマクロを提供します。

```cpp
TS_LOGE(tag, fmt, ...);
TS_LOGW(tag, fmt, ...);
TS_LOGI(tag, fmt, ...);
TS_LOGD(tag, fmt, ...);
```

出力形式:

```text
[ elapsed_ms ][level][tag] message
```

例:

```text
[  1000][I][SHT30] temp=25.00 C, hum=50.00 %
```

ログはSEGGER RTTへ出力します。

```text
TS_LOGI()
   |
   v
ts_log_printf()
   |
   v
SEGGER_RTT_WriteString()
```

`TS_LOG_LEVEL`により出力レベルを切り替えられます。

---

## 11. `printf()` / newlib syscall

### ファイル

```text
ts_syscall.c
```

newlibの最小syscallを実装し、`printf()`等の標準出力をSEGGER RTTへ接続しています。

```text
printf()
   |
   v
_write()
   |
   v
SEGGER_RTT_Write()
```

これにより、T-Sketchのログだけでなく、既存ライブラリやサンプルの`printf()`出力もRTTへ送ることができます。

---

## 12. Arduino互換用ヘッダ

既存のArduino向けコードを移植しやすくするため、互換用の薄いヘッダを用意しています。

### `Arduino.h`

```text
Arduino.h
 |
 +-- ts.h
 +-- Wire.h
 +-- esp_log.h
 |
 +-- byte
 +-- boolean
```

### `Wire.h`

`ts_wire.hpp`を読み込む互換ヘッダです。

### `esp_log.h`

ESP-IDF形式のログマクロの一部をT-Sketchログへマッピングします。

```text
ESP_LOGD() --> TS_LOGD()
ESP_LOGI() --> TS_LOGI()
ESP_LOGE() --> TS_LOGE()
```

これらは完全なArduino / ESP-IDF互換環境を提供するものではなく、既存コード移植時の差分を小さくするための補助層です。

---

## 13. センサ関連

### `ts_mpu6886.hpp / .cpp`

MPU6886用のT-Sketchドライバです。

加速度、ジャイロ、温度のRAW値および変換値を取得するAPIを持ちます。

```text
TS_MPU6886
 |
 +-- begin()
 +-- setAccelRange()
 +-- setGyroRange()
 +-- readAccelRaw()
 +-- readGyroRaw()
 +-- readTemperatureRaw()
 +-- readAccelG()
 +-- readGyroDps()
 +-- readTemperatureC()
 +-- readAllRaw()
```

I2CアクセスにはT-Sketchの`Wire`を使用します。

---

## 14. ソース構成

```text
Application/
|
+-- app_main.c
|     μT-Kernel側のT-Sketch起動処理
|
+-- user_sketch.cpp
|     ユーザが実行するsetup() / loop()
|
+-- ts/
      |
      +-- ts.h
      |     T-Sketch基本ヘッダ
      |
      +-- ts_sketch.h
      +-- ts_sketch.cpp
      |     CとC++のsetup()/loop()接続
      |
      +-- ts_gpio.h
      +-- ts_gpio.c
      |     GPIO API
      |
      +-- ts_time.h
      +-- ts_time.c
      |     millis()/delay()
      |
      +-- ts_kernel.hpp
      +-- ts_kernel.cpp
      |     yield()
      |
      +-- ts_wire.hpp
      +-- ts_wire.cpp
      |     I2C / Wire API
      |
      +-- ts_button.hpp
      +-- ts_button.cpp
      |     ボタンイベント
      |
      +-- ts_log.h
      +-- ts_log.c
      |     RTTログ
      |
      +-- ts_syscall.c
      |     printf() -> RTT
      |
      +-- ts_mpu6886.hpp
      +-- ts_mpu6886.cpp
      |     MPU6886ドライバ
      |
      +-- Arduino.h
      +-- Wire.h
      +-- esp_log.h
            既存コード移植用の互換ヘッダ
```

---

## 15. T-SketchからμT-Kernelへ

T-Sketchは、Arduinoライクな記述だけで完結することを最終目的としていません。

学習の入口では、

```text
setup()
loop()
pinMode()
digitalWrite()
delay()
Wire
```

などを使い、組込み開発を体験します。

その後、必要に応じてμT-Kernel APIを直接利用できます。

```text
Step 1
Arduinoライクなスケッチ
        |
        v
Step 2
GPIO / I2C / Sensor
        |
        v
Step 3
T-Sketch内部でRTOSが動いていることを理解
        |
        v
Step 4
tk_cre_tsk() / tk_sta_tsk() 等を利用
        |
        v
Step 5
μT-Kernelを使った組込み・リアルタイム開発へ
```

たとえば`examples/04_realtime/HelloRealtime`では、通常のスケッチとμT-Kernelタスクを同時に利用します。

これにより、`delay()`を含む簡単なスケッチから、複数タスクによるリアルタイム処理へ段階的に進むことができます。

---

## 16. examplesとの関係

T-Sketchのサンプルは、段階的に機能を学べる構成を想定しています。

```text
01_basic
   |
   | setup / loop
   | GPIO / LED / Button
   v
02_io
   |
   | I2C / Wire
   v
03_sensor
   |
   | Temperature / Humidity
   v
04_realtime
   |
   | μT-Kernel Task
   v
05_ai
   |
   | Sensor -> Small Neural Network -> LED
   v
AI推論を含む組込みアプリケーション
```

最初のLチカで使用したLED制御や、I2C・センサ取得で学んだ機能を、後半のサンプルでも再利用します。

---

## 17. 現在の実装範囲と注意点

T-Sketchは教育・学習用途を目的とした小規模フレームワークです。

現時点の実装には以下の特徴があります。

- `pinMode()`の実際のピン設定はFSP Pin Configurator側で行う
- `delay()`は`tk_dly_tsk()`を使用する
- `delayMicroseconds()`はビジーウェイト
- `Wire`の送受信バッファは32バイト
- I2C送受信待ちは100msでタイムアウト
- `Wire`は現在`g_i2c_master0`を使用する
- ログおよび標準出力はSEGGER RTTを使用する
- Arduino / ESP-IDF互換ヘッダは部分的な互換層であり、完全互換ではない

既存のArduino向けライブラリについても、使用しているAPIの範囲によっては少ない修正で利用できる場合がありますが、すべてのArduinoライブラリの無修正動作を保証するものではありません。

---

## 18. 設計方針

T-Sketchでは、次の流れを重視しています。

```text
「まず動かす」
      |
      v
setup() / loop()
      |
      v
GPIO / I2C / Sensor
      |
      v
RTOSの存在を知る
      |
      v
μT-Kernel APIへ進む
```

RTOSの概念やAPIを最初から要求するのではなく、ArduinoやRaspberry Piなどの経験を持つ利用者が、既存の知識を足場としてμT-Kernelへ進めることを狙っています。

T-Sketchはそのための「入口」となる薄いフレームワークです。
