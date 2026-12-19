# ESP32 系ファームウェアの書き込み

各 `.bin` はブートローダー、パーティションテーブル、アプリを含む統合イメージです。以下のコマンドはリポジトリのルートで実行します。シリアルポートは各ツールが検出します。

## ESP32（UART0）

espflash

```sh
espflash write-bin --chip esp32 0x0 release/esp32.bin
```

esptool

```sh
esptool --chip esp32 write-flash 0x0 release/esp32.bin
```

## ESP32-C2（UART0）

espflash

```sh
espflash write-bin --chip esp32c2 0x0 release/esp32c2.bin
```

esptool

```sh
esptool --chip esp32c2 write-flash 0x0 release/esp32c2.bin
```

## ESP32-C3（UART0）

espflash

```sh
espflash write-bin --chip esp32c3 0x0 release/esp32c3.bin
```

esptool

```sh
esptool --chip esp32c3 write-flash 0x0 release/esp32c3.bin
```

## ESP32-C6（UART0）

espflash

```sh
espflash write-bin --chip esp32c6 0x0 release/esp32c6.bin
```

esptool

```sh
esptool --chip esp32c6 write-flash 0x0 release/esp32c6.bin
```

## ESP32-H2（UART0）

espflash

```sh
espflash write-bin --chip esp32h2 0x0 release/esp32h2.bin
```

esptool

```sh
esptool --chip esp32h2 write-flash 0x0 release/esp32h2.bin
```

## ESP32-S3（UART0 / TXD0）

espflash

```sh
espflash write-bin --chip esp32s3 0x0 release/esp32s3.bin
```

esptool

```sh
esptool --chip esp32s3 write-flash 0x0 release/esp32s3.bin
```

## ESP32-S3（内蔵 USB Serial/JTAG）

espflash

```sh
espflash write-bin --chip esp32s3 0x0 release/esp32s3-usb.bin
```

esptool

```sh
esptool --chip esp32s3 write-flash 0x0 release/esp32s3-usb.bin
```

シリアル通信速度は 115200 bps です。ESP32-S3 の USB 版は GPIO 43・44（TXD0・RXD0）も検査します。ESP32-S3 の GPIO 47 と 48 はボード上の LED や他の回路に接続されている場合があります。
