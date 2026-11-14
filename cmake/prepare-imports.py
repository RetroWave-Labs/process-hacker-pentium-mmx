#!/usr/bin/env python3
# Copyright (C) 2026 Gianluigi Tiesi <sherpya@gmail.com>
# SPDX-License-Identifier: GPL-3.0-or-later

"""Make MinGW import aliases for GCC's -mrtd (undecorated stdcall ABI).

GCC -mrtd implements MSVC /Gz's callee stack cleanup, but omits the @N
suffix even on explicit stdcall declarations. Keep the normal libraries too:
the prebuilt MinGW CRT still references decorated symbols.
"""
import argparse
from pathlib import Path
import re
import subprocess

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("--compiler", required=True)
parser.add_argument("--nm", required=True)
parser.add_argument("--objcopy", required=True)
parser.add_argument("--output", type=Path, required=True)
parser.add_argument("libraries", nargs="+")
args = parser.parse_args()
args.output.mkdir(parents=True, exist_ok=True)
for library in args.libraries:
    source = Path(subprocess.check_output(
        [args.compiler, "-print-file-name=lib" + library + ".a"], text=True).strip())
    if not source.is_file():
        raise SystemExit("Missing MinGW import library: " + library)
    target = args.output / ("libph_" + library + ".a")
    if target.exists() and target.stat().st_mtime >= max(
            source.stat().st_mtime, Path(__file__).stat().st_mtime):
        continue
    symbols = subprocess.check_output(
        [args.nm, "--defined-only", str(source)], text=True)
    names = sorted(set(re.findall(r"(?m)^[0-9a-f]+ [TI] (\S+@\d+)$", symbols)))
    seen, pairs = set(), []
    for name in names:
        alias = re.sub(r"@\d+$", "", name)
        if alias not in seen:
            pairs.append(name + " " + alias + "\n")
            seen.add(alias)
    mapping = args.output / (library + ".map")
    mapping.write_text("".join(pairs))
    subprocess.run([args.objcopy, "--redefine-syms=" + str(mapping),
                    str(source), str(target)], check=True)
