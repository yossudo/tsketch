# MPU6886 + Serial Studio

MPU6886の3軸加速度をSEGGER RTT経由でSerial Studioへ送り、Quick
Plotでリアルタイム表示します。

## 出力

``` text
$ACC,x,y,z
```

例:

``` text
$ACC,-0.0890,-0.5550,0.9050
```

## 手順

1.  T-Sketchをビルドする。
2.  ビルドログの`SEGGER_RTT address: 0x........`を確認する。
3.  その最新アドレスをSEGGER RTT Viewerへ設定して接続する。
4.  Serial StudioでNetwork Socketを選択する。
5.  TCP / `127.0.0.1` / `19021`を設定する。
6.  Quick Plotを選び接続する。
7.  ボードを傾けたり動かしたりしてX/Y/Zの変化を見る。

![Serial Studio graph sample](serial-studio_graph_sample.png)

RTTアドレスはビルド内容によって変化する場合があるため、固定値を使わないでください。
