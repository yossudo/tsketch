# 05_ai

## ComfortAI

SHT30の温度・湿度を入力し、PCで学習した小規模ニューラルネットワークをマイコン上で推論します。

``` text
temperature ─┐
             ├─ 4 hidden units ─ 1 output
humidity ────┘

2 → 4 → 1
```

推論結果はLEDとログで確認できます。

``` text
[I][AI] temp=27.85 C hum=69.10 % predict=0
$COMFORT,27.85,69.10,0
```

`ComfortAI/train.py`はPC側の学習コードです。学習した重み・バイアス等をC/C++の計算として組込み側で利用します。
