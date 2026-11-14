#!/usr/bin/env python3
# Copyright (C) 2026 Gianluigi Tiesi <sherpya@gmail.com>
# SPDX-License-Identifier: GPL-3.0-or-later

"""Check an x86 PE's CPU instructions and optional imports against XP DLLs."""
import argparse
from pathlib import Path
import re
import struct
import subprocess


class PE:
    def __init__(self, path):
        self.data = Path(path).read_bytes()
        self.header = self.u32(0x3c)
        if self.data[self.header:self.header + 4] != b"PE\0\0":
            raise ValueError("Not a PE file: " + str(path))
        self.optional = self.header + 24
        if self.u16(self.optional) != 0x10b:
            raise ValueError("Expected a PE32 image: " + str(path))
        start = self.optional + self.u16(self.header + 20)
        self.sections = []
        for i in range(self.u16(self.header + 6)):
            size, rva, raw_size, raw = struct.unpack_from("<4I", self.data, start + i * 40 + 8)
            self.sections.append((rva, max(size, raw_size), raw))

    def u16(self, offset):
        return struct.unpack_from("<H", self.data, offset)[0]

    def u32(self, offset):
        return struct.unpack_from("<I", self.data, offset)[0]

    def offset(self, rva):
        for start, size, raw in self.sections:
            if start <= rva < start + size:
                return raw + rva - start
        raise ValueError("Unmapped RVA: " + hex(rva))

    def string(self, rva):
        start = self.offset(rva)
        return self.data[start:self.data.index(0, start)].decode("ascii")

    def imports(self):
        rva = self.u32(self.optional + 104)
        if not rva:
            return
        pos = self.offset(rva)
        while self.u32(pos + 12):
            dll = self.string(self.u32(pos + 12))
            thunk = self.offset(self.u32(pos) or self.u32(pos + 16))
            names = []
            while self.u32(thunk):
                value = self.u32(thunk)
                names.append(value & 0xffff if value & 0x80000000 else self.string(value + 2))
                thunk += 4
            yield dll, names
            pos += 20

    def exports(self):
        pos = self.offset(self.u32(self.optional + 96))
        base, count, name_count, functions, names, ordinals = struct.unpack_from(
            "<6I", self.data, pos + 16)
        result = {base + i for i in range(count)
                  if self.u32(self.offset(functions) + i * 4)}
        for i in range(name_count):
            result.add(self.string(self.u32(self.offset(names) + i * 4)))
        return result


parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("--binary", type=Path, required=True)
parser.add_argument("--objdump", default="i686-w64-mingw32-objdump")
parser.add_argument("--xp-dll-dir", type=Path)
args = parser.parse_args()
pe = PE(args.binary)
if pe.u16(pe.header + 4) != 0x14c:
    raise SystemExit("Expected an i386 PE")
for offset in (40, 48):  # OS and subsystem versions
    if (pe.u16(pe.optional + offset), pe.u16(pe.optional + offset + 2)) > (5, 1):
        raise SystemExit("PE minimum version exceeds Windows XP")

assembly = subprocess.check_output(
    [args.objdump, "-d", "--no-show-raw-insn", str(args.binary)], text=True)
for line in assembly.splitlines():
    if re.search(r"\b(?:[xyz]mm[0-9]+|cmov[a-z]*|fcmov[a-z]*|fu?comip?|"
                 r"fxsave\w*|fxrstor\w*|ldmxcsr|stmxcsr|prefetch\w*|"
                 r"popcnt\w*|lzcnt\w*|tzcnt\w*|nopl|nopw)\b", line):
        raise SystemExit("Instruction beyond Pentium MMX: " + line.strip())
print(str(args.binary) + ": PE32 / Windows 5.1 / Pentium MMX instruction check passed")

if args.xp_dll_dir:
    dlls = {p.name.lower(): p for p in args.xp_dll_dir.iterdir() if p.is_file()}
    errors, total = [], 0
    for dll, names in pe.imports():
        if dll.lower() not in dlls:
            errors.append("Missing XP reference DLL: " + dll)
            continue
        exports = PE(dlls[dll.lower()]).exports()
        errors.extend(dll + ": missing " + str(name) for name in names if name not in exports)
        total += len(names)
    if errors:
        raise SystemExit("\n".join(errors))
    print("All " + str(total) + " imports exist in the supplied XP DLLs")
