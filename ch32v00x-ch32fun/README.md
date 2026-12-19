# CH32V002 / CH32V006 ピンチェック

ch32fun を同梱した、手実装後の導通・ブリッジ確認用ファームウェア。
各 GPIO を内部プルアップ入力にし、ピンを GND に接触させると `C2: L`、
離すと `C2: H` を表示する。起動時には全監視ピンの状態を表示し、その後は
10 ms ごとに読み取り、変化したピンだけを表示する。
複数ピンが同時に L になれば、ブリッジや基板上の接続を調べる手掛かりになる。
自動で合否判定するものではなく、電源ピン・リセット・ログ用ピンの導通は別途確認する。

## 対応品種とログ配線

| DEVICE | パッケージ | SDI (SWIO) | UART TX → USB-UART RX | UART 設定 |
| --- | --- | --- | --- | --- |
| `ch32v002f4p6` | TSSOP20 | PD1 / 18番 | PD5 / 2番 | 115200 8N1 |
| `ch32v002j4m6` | SOP8 | PD1 / 8番 | PD6 (PA1と共用) / 1番 | 115200 8N1 |
| `ch32v006k8u7` | QFN32 | PD1 / 23番 | PD5 / 27番 | 115200 8N1 |
| `ch32v006f8p7` | TSSOP20 | PD1 / 18番 | PD5 / 2番 | 115200 8N1 |

UART は MCU の TX からの出力専用。USB-UART アダプターとは GND も接続する。
MCU の UART RX は受信に使用せず、共用でないものは GPIO として監視する。
SDI 版は ch32fun の debug printf を使い、WCH-LinkE などで SWIO に接続して読む。
両版とも SWIO を監視から除外し、デバッグ接続を維持する。

| 品種 | SDI版の監視 GPIO | UART版でさらに除外する GPIO |
| --- | --- | --- |
| CH32V002F4P6 | PA1–2, PC0–7, PD0, PD2–6 (16本) | PD5 (残り15本) |
| CH32V002J4M6 | PA1–2, PC1–2, PC4 (5本) | PA1/PD6 (残り4本) |
| CH32V006K8U7 | PA0–6, PB0–6, PC0–7, PD0, PD2–7 (29本) | PD5 (残り28本) |
| CH32V006F8P7 | PA1–2, PC0–7, PD0, PD2–6 (16本) | PD5 (残り15本) |

- J4M6: PA1 と PD6 は1番ピン、PD1・PD4・PD5 は8番ピンに内部接続される。
  同じ物理ピンを重複して報告しない。UART版は USART1 remap 1 で PD6 を TX に使う。
  PA1 は入力の既定状態のまま保持し、SWIO と同じ8番ピンを UART 出力にしない。
- K8U7: PA7 はリセットなので除外。PB7 は存在しない。
- F8P7: PA4 と PD7 は内部接続されたリセット端子なので両方とも変更しない。
- F4P6: PD7 はリセット用に残す。オプションバイトは変更しない。
- 全品種で内部 HSI 24 MHz + PLL の 48 MHz を使用し、外部水晶は使わない。
  デバウンスは行わないため、接触の揺れで複数の変化が出ることがある。

ピン配置の根拠は WCH のデータシート（公開版）:
[CH32V002DS0 V1.7](https://www.wch.cn/downloads/CH32V002DS0_PDF.html) の図2-1・表2-1・表2-2、
[CH32V006DS0 V2.0](https://www.wch.cn/downloads/CH32V006DS0_PDF.html) の図2-1・表2-1。

## ビルド

必要なものは GNU Make、RISC-V bare-metal GCC/binutils（GCC 13以降）、newlib のヘッダ。
Ubuntu の例:

```sh
sudo apt install make gcc-riscv64-unknown-elf binutils-riscv64-unknown-elf libnewlib-dev
cd ch32v00x-ch32fun
make DEVICE=ch32v002f4p6 MODE=sdi
make DEVICE=ch32v002j4m6 MODE=uart
make all
```

引数なしは `DEVICE=ch32v002f4p6 MODE=sdi`。`MODE` は `sdi` または `uart`。
各構成の ELF/BIN/HEX/MAP は `build/<device>-<mode>/firmware.*` に生成される。
構成別の出力先なので `make -j` や構成切替で混ざらない。
`PREFIX=riscv64-none-elf`、`NEWLIB=/path/to/newlib/include` で環境を指定できる。
GCC 12以前の場合は `ARCH=rv32ec` を指定する（この環境では未検証）。

このディレクトリだけをコピーしてビルドでき、submodule、MounRiverStudio、
PlatformIO、元のサンプル集は不要。ビルドに minichlink や接続済み実機は不要で、
`make` は書き込みを行わない。`make clean` はこのディレクトリ内の `build/` を削除する。

```sh
make test       # ホストの C コンパイラと Python 3 で8構成の GPIO/UART 設定・変化検出を検証
make release    # 8構成をビルドして ../release/<device>-<mode>.bin/.hex にコピー
```

既存の MounRiverStudio 版 `../ch32v002-uart/` と `../ch32v006-uart/` は旧版として残している。
この実装はそれらのソースやビルド環境には依存しない。

## 書き込みとログ観測

ビルド、書き込み、実行観測は別の段階。今回確認したのはビルドとホストテストであり、
実機への書き込み・ログ・GPIO の実測は未確認。

書き込みには新しい ch32fun の minichlink を明示したパスで指定する。
古い版は未接続でも成功扱いにしたり、CH32V002 を CH32V006 と表示する場合があるため使用しない。
この作業の基準版は [b28d285](https://github.com/cnlohr/ch32fun/commit/b28d285460ce052a179dba8f4a22c6f73ff8e328)。
`ch32v00x-sample-codes` の環境を使う場合は、その `externals/ch32fun/minichlink/minichlink` を使う。

```sh
MINICHLINK=/absolute/path/to/ch32fun/minichlink/minichlink
# まず識別領域を読み、接続先の型番を確認する（型番は値の上位12ビット）。
"$MINICHLINK" -r + 0x1ffff704 4 -b
# CH32V002 は 0x002、CH32V006 は 0x006。検出エラー時は書き込まない。
# 接続先のパッケージと選択した DEVICE も照合したうえで実行する。
"$MINICHLINK" -w build/ch32v002f4p6-sdi/firmware.bin flash -b
# Detected CH32V002/006 と Image written. を確認する。
# SDI版のログ（UART版はUSB-UARTのシリアル端末で観測）:
"$MINICHLINK" -T
```

SDI の起動ログを取り逃した場合は、端末接続後にリセットして再度読む。
最初から GND に接続されたピンも初期表示で L として報告する。
実機の合否確認では、各監視ピンを順に GND に接触させ、該当ピンだけが L/H に変化するか調べる。
基板上で意図した接続がある場合は、その回路条件と区別して判断する。

## 同梱 ch32fun

`vendor/ch32fun/` は upstream の固定リビジョンから対象用に抽出したコピー。
対象外の MCU のヘッダ、サンプル、プログラマは含めない。
共通 C/H からも対象外アーキテクチャ分岐を除去し、リンカスクリプトは
CH32V002 (16K/4K) と CH32V006 (62K/8K) の2種類に展開してある。
UART の初期化と出力関数は `main.c` に置く（upstream の SetupUART は CH32V00x を扱わない）。
ライセンスと抽出条件は [PROVENANCE.md](vendor/ch32fun/PROVENANCE.md) を参照。
