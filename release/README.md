# ESP32 系ファームウェアの書き込み

各 `.bin` はブートローダー、パーティションテーブル、アプリを含む統合イメージです。以下のコマンドはリポジトリのルートで実行します。シリアルポートは各ツールが検出します。

書き込みには、以下のいずれかのツールを使用します。各コードブロックから、使用するツールのコマンドを1行選んで実行してください。

- [espflash](https://github.com/esp-rs/espflash) は、ESP32 系への書き込みやシリアルモニターに使えるコマンドラインツールです。
- [esptool](https://github.com/espressif/esptool) は、Espressif が提供する ESP32 系向けの書き込みツールです。

## ESP32（UART0）

```sh
espflash write-bin --chip esp32 0x0 release/esp32.bin
esptool --chip esp32 write-flash 0x0 release/esp32.bin
```

## ESP32-C2（UART0）

```sh
espflash write-bin --chip esp32c2 0x0 release/esp32c2.bin
esptool --chip esp32c2 write-flash 0x0 release/esp32c2.bin
```

## ESP32-C3（UART0）

```sh
espflash write-bin --chip esp32c3 0x0 release/esp32c3.bin
esptool --chip esp32c3 write-flash 0x0 release/esp32c3.bin
```

## ESP32-C6（UART0）

```sh
espflash write-bin --chip esp32c6 0x0 release/esp32c6.bin
esptool --chip esp32c6 write-flash 0x0 release/esp32c6.bin
```

## ESP32-H2（UART0）

```sh
espflash write-bin --chip esp32h2 0x0 release/esp32h2.bin
esptool --chip esp32h2 write-flash 0x0 release/esp32h2.bin
```

## ESP32-S3（UART0 / TXD0）

```sh
espflash write-bin --chip esp32s3 0x0 release/esp32s3.bin
esptool --chip esp32s3 write-flash 0x0 release/esp32s3.bin
```

## ESP32-S3（内蔵 USB Serial/JTAG）

```sh
espflash write-bin --chip esp32s3 0x0 release/esp32s3-usb.bin
esptool --chip esp32s3 write-flash 0x0 release/esp32s3-usb.bin
```

シリアル通信速度は 115200 bps です。ESP32-S3 の USB 版は GPIO 43・44（TXD0・RXD0）も検査します。ESP32-S3 の GPIO 47 と 48 はボード上の LED や他の回路に接続されている場合があります。

# CH32V / CH32X ファームウェアの書き込み

以下はリポジトリのルートで実行します。接続する MCU の型番とログ出力方式に合うファイルを選んでください。SDI / UART のピン配置と CH32V002・CH32V006 の詳細は [CH32V00x の README](../ch32v00x-ch32fun/README.md) を参照してください。

書き込みには、以下のいずれかのツールを使用します。各コードブロックから、使用するツールのコマンドを1行選んで実行してください。

- [minichlink](https://github.com/cnlohr/ch32fun/tree/master/minichlink) は、WCH-LinkE などの対応デバッガを使って書き込むコマンドラインツールです。
- [wlink](https://github.com/ch32-rs/wlink) は、WCH-Link を使って書き込むコマンドラインツールです。
- [wchisp](https://github.com/ch32-rs/wchisp) は、MCU の USB ISP を使って書き込むコマンドラインツールです。

minichlink と wlink は、デバッガを MCU のデバッグ端子と GND に接続して使います。CH32V002 / CH32V006 は対応する新しい minichlink と WCH-Link ファームウェアを使用してください。wlink での CH32V002 / CH32V006 の書き込みは未確認です。

wchisp を使う場合は、MCU を USB ブートローダーモードにして PC に接続してください。CH32V00x は USB ISP に対応しないため、ここでは CH32V203 と CH32X035 のコマンドを記載します。

## CH32V002F4P6（SDI）

```sh
minichlink -w release/ch32v002f4p6-sdi.bin flash -b
wlink flash release/ch32v002f4p6-sdi.bin
```

## CH32V002F4P6（UART）

```sh
minichlink -w release/ch32v002f4p6-uart.bin flash -b
wlink flash release/ch32v002f4p6-uart.bin
```

## CH32V002J4M6（SDI）

```sh
minichlink -w release/ch32v002j4m6-sdi.bin flash -b
wlink flash release/ch32v002j4m6-sdi.bin
```

## CH32V002J4M6（UART）

```sh
minichlink -w release/ch32v002j4m6-uart.bin flash -b
wlink flash release/ch32v002j4m6-uart.bin
```

## CH32V003F4P6（SDI）

```sh
minichlink -w release/ch32v003f4p6-sdi.bin flash -b
wlink flash release/ch32v003f4p6-sdi.bin
```

## CH32V003F4P6（UART）

```sh
minichlink -w release/ch32v003f4p6-uart.bin flash -b
wlink flash release/ch32v003f4p6-uart.bin
```

## CH32V003（SWDIO log）

```sh
minichlink -w release/ch32v003_swdio-log.bin flash -b
wlink flash release/ch32v003_swdio-log.bin
```

## CH32V006F8P7（SDI）

```sh
minichlink -w release/ch32v006f8p7-sdi.bin flash -b
wlink flash release/ch32v006f8p7-sdi.bin
```

## CH32V006F8P7（UART）

```sh
minichlink -w release/ch32v006f8p7-uart.bin flash -b
wlink flash release/ch32v006f8p7-uart.bin
```

## CH32V006K8U7（SDI）

```sh
minichlink -w release/ch32v006k8u7-sdi.bin flash -b
wlink flash release/ch32v006k8u7-sdi.bin
```

## CH32V006K8U7（UART）

```sh
minichlink -w release/ch32v006k8u7-uart.bin flash -b
wlink flash release/ch32v006k8u7-uart.bin
```

## CH32V203C8T6

```sh
minichlink -w release/ch32v203c8t6.bin flash -b
wlink flash release/ch32v203c8t6.bin
wchisp flash release/ch32v203c8t6.bin
```

## CH32X035

```sh
minichlink -w release/ch32x035.bin flash -b
wlink flash release/ch32x035.bin
wchisp flash release/ch32x035.bin
```

SDI ログを minichlink で読む場合は `minichlink -T` を実行します。wlink で CH32V003 の SDI ログを読む場合は、書き込み時に `--enable-sdi-print --watch-serial` を指定できます。

# Raspberry Pi RP2040 / RP2350 ファームウェアの書き込み

[picotool](https://github.com/raspberrypi/picotool) は RP2040・RP2350 の書き込みに使用するコマンドラインツールです。BOOTSEL ボタンを押しながら USB 接続し、BOOTSEL モードでリポジトリのルートから実行します。`-x` は書き込み後にプログラムを起動します。RP2350 には RP2350 対応版の picotool を使用してください。

## RP2040

```sh
picotool load -x release/rp2040.uf2
```

## RP2350

```sh
picotool load -x release/rp2350.uf2
```

# STM32 ファームウェアの書き込み

[probe-rs](https://probe.rs/) は Rust 製の書き込み・デバッグツールで、[ビルド済みバイナリ](https://github.com/probe-rs/probe-rs/releases) が提供されています。DAPLink を CMSIS-DAP プローブとして使えます。DAPLink の SWDIO・SWCLK・GND とターゲットの電源・基準電圧を接続し、リポジトリのルートで実行します。書き込み後にリセットして起動してください。

## STM32F103C8

```sh
probe-rs download --chip STM32F103C8 --protocol swd --binary-format bin --base-address 0x08000000 release/stm32f103c8.bin
probe-rs reset --chip STM32F103C8 --protocol swd
```

## STM32G030F6

```sh
probe-rs download --chip STM32G030F6 --protocol swd --binary-format bin --base-address 0x08000000 release/stm32g030f6.bin
probe-rs reset --chip STM32G030F6 --protocol swd
```

## STM32G431KB

```sh
probe-rs download --chip STM32G431KB --protocol swd --binary-format bin --base-address 0x08000000 release/stm32g431.bin
probe-rs reset --chip STM32G431KB --protocol swd
```

`release/stm32f103f6.bin` もありますが、対象 MCU の詳細と probe-rs の対応ターゲットを確認できていません。ターゲット名は `probe-rs chip list` で確認できます。
