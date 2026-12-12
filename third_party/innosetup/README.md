# Inno Setup 5.6.1 Unicode

This directory contains an unmodified copy of the official Inno Setup installer
used to build the Windows XP packages. Keeping it in the repository avoids a
build-time dependency on the download server. It is extracted with `innoextract`;
its command-line compiler, `ISCC.exe`, runs under Wine without a display.

- File: `innosetup-5.6.1-unicode.exe`
- Original download: https://files.jrsoftware.org/is/5/innosetup-5.6.1-unicode.exe
- SHA-256: `27d49e9bc769e9d1b214c153011978db90dc01c2acd1ddcd9ed7b3fe3b96b538`
- Upstream: https://jrsoftware.org/isdl-old.php
- License: [LICENSE.txt](LICENSE.txt), also included in the installer.

Inno Setup is copyright Jordan Russell and Martijn Laan; original copyright
notices and binaries are retained unchanged. Version 5.6.1 is the last release
supporting Windows XP.

Integration documentation: Copyright (C) 2026 Gianluigi Tiesi <sherpya@gmail.com>.
SPDX-License-Identifier: GPL-3.0-or-later
