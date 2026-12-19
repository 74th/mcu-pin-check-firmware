#!/usr/bin/env python3
"""Reproduce the small CH32V002/006 vendor copy (requires unifdef 2.12)."""
import argparse
from pathlib import Path
import shutil
import subprocess

REVISION = 'b28d285460ce052a179dba8f4a22c6f73ff8e328'
REMOVED = '''CH32V003 CH32V10x CH32V20x CH32V20x_D6 CH32V20x_D8 CH32V20x_D8W
CH32V30x CH32V30x_D8 CH32V30x_D8C CH32X03x CH32L103 CH32H41x
CH5xx CH57x CH58x CH59x CH570_CH572 CH571_CH573 CH582_CH583
CH584_585 CH584_CH585 CH591_CH592'''.split()
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('source', type=Path, help='upstream ch32fun checkout root')
parser.add_argument('--unifdef', default='unifdef')
args = parser.parse_args()
actual = subprocess.check_output(['git', '-C', str(args.source), 'rev-parse', 'HEAD'], text=True).strip()
if actual != REVISION:
    parser.error(f'expected upstream revision {REVISION}, got {actual}')
dest = Path(__file__).resolve().parents[1] / 'vendor/ch32fun'
dest.mkdir(parents=True, exist_ok=True)
for name in ('ch32fun.c', 'ch32fun.h'):
    result = subprocess.run([args.unifdef, '-DCH32V00x=1', '-DFUNCONF_USE_UARTPRINTF=0',
                             *['-U' + m for m in REMOVED],
                             str(args.source / 'ch32fun' / name)], stdout=subprocess.PIPE, check=False)
    if result.returncode not in (0, 1):
        raise SystemExit(f'unifdef failed for {name}')
    (dest / name).write_bytes(result.stdout)
for name in ('ch32x00xhw.h',):
    shutil.copyfile(args.source / 'ch32fun' / name, dest / name)
shutil.copyfile(args.source / 'LICENSE', dest / 'LICENSE')
for family, ld in (('002', 5), ('006', 7)):
    result = subprocess.check_output(['gcc', '-E', '-P', '-x', 'c', f'-DTARGET_MCU_LD={ld}',
                                      '-DMCU_PACKAGE=1', str(args.source / 'ch32fun/ch32fun.ld')])
    (dest / f'ch32v{family}.ld').write_bytes(result)
