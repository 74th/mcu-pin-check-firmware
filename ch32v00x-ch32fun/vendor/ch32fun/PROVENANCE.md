# ch32fun provenance

- Upstream: https://github.com/cnlohr/ch32fun
- Revision: `b28d285460ce052a179dba8f4a22c6f73ff8e328`
- 2026-11-08 JST に `git ls-remote ... HEAD` とローカル参照コピーの一致を確認。
- License: MIT。著作権表示は各ソースと同梱 `LICENSE` を維持する。
- `ch32fun.c`, `ch32fun.h`: unifdef 2.12 で CH32V00x=1 とし、対象外の品種分岐と
  upstream UART printf を除去。抽出フラグは `tools/vendor_ch32fun.py` の通り。
- `ch32x00xhw.h`: 対象ファミリー共通の upstream ヘッダを無変更でコピー。
- `ch32v002.ld`, `ch32v006.ld`: upstream `ch32fun.ld` を GCC のプリプロセッサで
  `TARGET_MCU_LD=5/7`, `MCU_PACKAGE=1` として展開。後処理によるコード修正はない。
- 更新・再生成時のみ upstream checkout、unifdef 2.12、ホスト GCC、Python 3 が必要。
  通常のファームウェアビルドには不要。

```sh
python3 tools/vendor_ch32fun.py /path/to/ch32fun
```

抽出ファイルの SHA-256:

```text
06a117b8054b4a68b7151ae21346922afcdb28b31698b5f7f2a3ab93c1911d50  LICENSE
46ff5daf36788c53e10fcde5b1d070aa86d6bc300db96f3e501b5c814daf786f  ch32fun.c
8ac4613be7803d0b84358f59c7b74824854881d8820cf8ce5b2bf4e57376a2c1  ch32fun.h
051fb285ef73ca7c7808c89195b70ad6d013f83d4b9e3c2898bfb97562d04c9f  ch32v002.ld
5c2adada80616c71aa8f120c5c4744a0ef95dfe519e0301ca5f117d03c3f8fe2  ch32v006.ld
2f1e384c1653dbd37295e7b39af0b577a625b09c4c09d6a4228c4c338f10e0dd  ch32x00xhw.h
```
