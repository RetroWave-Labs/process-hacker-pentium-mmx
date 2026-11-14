#!/usr/bin/env python3
# Copyright (C) 2026 Gianluigi Tiesi <sherpya@gmail.com>
# SPDX-License-Identifier: GPL-3.0-or-later

"""Invoke the XP-compatible Inno Setup compiler, optionally through Wine."""
import argparse
from pathlib import Path
import subprocess

p = argparse.ArgumentParser(description=__doc__)
p.add_argument("--wine")
p.add_argument("--iscc", required=True)
p.add_argument("--source", type=Path, required=True)
p.add_argument("--bin", type=Path, required=True)
p.add_argument("--output", type=Path, required=True)
args = p.parse_args()
args.output.mkdir(parents=True, exist_ok=True)

def windows(path):
    path = str(Path(path).resolve())
    if args.wine:
        return "Z:" + path.replace("/", "\\")
    return path

command = [args.iscc]
if args.wine:
    command.insert(0, args.wine)
command += ["/DPH_BUILD_DIR=" + windows(args.bin),
            "/DPH_SOURCE_DIR=" + windows(args.source),
            "/O" + windows(args.output),
            windows(args.source / "build/Installer/Process_Hacker_PentiumMMX.iss")]
subprocess.run(command, check=True)
