#!/usr/bin/env python3
"""Run the actual firmware scan/setup against host register substitutes."""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
# Independent package expectations, with SWIO/reset and UART output excluded.
parts = {
    'CH32V002F4P6': [(6, 0, 255, 125), (6, 0, 255, 93)],
    'CH32V002J4M6': [(6, 0, 22, 0), (4, 0, 22, 0)],
    'CH32V006K8U7': [(127, 127, 255, 253), (127, 127, 255, 221)],
    'CH32V006F8P7': [(6, 0, 255, 125), (6, 0, 255, 93)],
}
with tempfile.TemporaryDirectory(prefix='pin-check-host-') as temp:
    for part, modes in parts.items():
        for uart, masks in enumerate(modes):
            exe = str(Path(temp) / f'{part}-{uart}')
            subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Wno-unused-variable',
                            '-Werror', '-I' + str(root / 'tests'),
                            f'-DDEVICE_{part}=1', f'-DPIN_CHECK_UART={uart}',
                            *[f'-DEXPECT_{port}={mask}' for port, mask in zip('ABCD', masks)],
                            str(root / 'tests/test.c'), '-o', exe], check=True)
            subprocess.run([exe], check=True)
