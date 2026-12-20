# ESP32 系ピンチェック

PlatformIO で `platformio.ini` の環境を指定してビルドします。

```sh
pio run -d esp32-series -e esp32s3-usb
```

ESP32-C2 のビルドは Python 3.10 と PlatformIO Core 6.1.18 で確認しました。使用した pioarduino では、C2 用ライブラリの生成後にビルドが停止する場合があります。その場合は `pio run -d esp32-series -e esp32c2` を再実行してください。他の ESP32 環境をビルドした後にも、C2 用ライブラリが再生成される場合があります。

環境は `esp32`、`esp32c2`、`esp32c3`、`esp32c6`、`esp32h2`、`esp32s3`、`esp32s3-usb` です。ESP32-S3 の `esp32s3` は UART0、`esp32s3-usb` は内蔵 USB Serial/JTAG で出力します。

GPIO の監視対象は `src/main.cpp` のチップ別一覧で管理しています。ESP32-S3 USB 版では GPIO 43・44 も監視します。

既存の監視対象外ピンは以下のとおりです。

- ESP32-C3 の GPIO 18・19 は USB、GPIO 20・21 は UART0。
- ESP32-H2 の GPIO 13・14 は 32 kHz 水晶、GPIO 26・27 は USB。
- ESP32-S3 の GPIO 19・20 は USB、GPIO 35〜37 はフラッシュ、GPIO 43・44 は UART0 版のシリアルに使います。
