# Process Hacker 2.39 — Pentium MMX build

This branch (`v2.39-pentium-mmx`) provides a CMake/MinGW cross build of
Process Hacker 2.39 for 32-bit Windows XP and Pentium MMX processors. It uses
x87 floating point and requires neither SSE/SSE2 nor 3DNow!. The application
and its statically linked CRT are compiled for the same CPU baseline.

The [original upstream README](README.original.md) is preserved for reference.
See [HACKING.md](HACKING.md) for the original coding conventions.

## Compatibility and scope

The executable has Windows 5.1 PE OS/subsystem versions. Its static imports
have been checked against XP SP3 x86 DLLs. The application and tests have also
run under XP in QEMU, and the application has been reported working on the
target hardware.

The installer accepts XP without a Service Pack minimum. Testing with MiniXP
reporting SP0 does not establish compatibility with unmodified XP RTM DLLs;
XP SP3 is the reference system used for the import audit.

CMake builds the main application, phlib and two test executables. Plugins,
auxiliary tools and the kernel driver retain their original project files.
The 2.39 KProcessHacker driver requires Windows 7 or later; the XP application
runs without it, as in upstream 2.39. Normal monitoring and process operations
allowed by Windows permissions remain available. Driver-assisted access to
otherwise inaccessible processes/threads/tokens, kernel stack traces, remote
handle attribute changes and kernel-memory-backed pool limits are unavailable.
Prebuilt plugins require their own CPU and API checks.

## Cross build

On Debian Bookworm, install CMake 3.24 or later, Ninja, Python 3, GNU make,
and the `i686-w64-mingw32` GCC/binutils toolchain with MinGW-w64 10 headers.
The installed compiler and system runtime do not need to be replaced.

```sh
cmake --preset mingw-pentium-mmx
cmake --build --preset mingw-pentium-mmx -j4
cmake --build build/cmake-mingw --target check-pentium-mmx
```

The executable is `build/cmake-mingw/bin/ProcessHacker.exe`.
The first build downloads SHA-256-pinned MinGW-w64 10.0.0 sources and builds
the startup objects and static CRT inside the build directory. Subsequent
builds reuse them. PSEH2 is vendored for real structured exception handling.

The port preserves the original MSVC `/Gz` calling convention through GCC's
`-mrtd`, private import-library aliases and adapters for 64-bit division.
Compatibility headers and XP CRT replacements are isolated in `cmake/mingw`.
Newer SDK declarations allow the existing optional API paths to compile;
they do not raise the executable's Windows minimum.

## Verification

`check-pentium-mmx` checks the PE versions and scans disassembly for instructions
outside the CPU baseline. To check every static import as well, supply a
directory containing reference XP SP3 x86 DLLs:

```sh
cmake --preset mingw-pentium-mmx -DPH_XP_DLL_DIR=/path/to/xp-sp3-dlls
cmake --build build/cmake-mingw --target check-pentium-mmx
```

These checks complement execution on the target system. The tests cover the
existing phlib assertions, XP CRT replacements, scalar arrays, 64-bit division,
nested software/hardware exceptions and SEH registration cleanup. Assertions
remain enabled in Release builds. To run the tests through Wine:

```sh
cmake --preset mingw-pentium-mmx -DCMAKE_CROSSCOMPILING_EMULATOR=wine
cmake --build --preset mingw-pentium-mmx -j4
ctest --test-dir build/cmake-mingw --output-on-failure
```

## Installer

Use **Inno Setup 5.6.1 Unicode**, the
[last release supporting XP](https://jrsoftware.org/isdl-old.php).
The [official installer](https://files.jrsoftware.org/is/5/innosetup-5.6.1-unicode.exe)
is included unchanged in
[`third_party/innosetup`](third_party/innosetup/README.md), so CI does not need
to download it. Its SHA-256 is checked before extraction:

```text
27d49e9bc769e9d1b214c153011978db90dc01c2acd1ddcd9ed7b3fe3b96b538
```

```sh
innoextract --output-dir build/cmake-mingw/tools/inno-5.6.1 \
  third_party/innosetup/innosetup-5.6.1-unicode.exe
cmake --preset mingw-pentium-mmx \
  -DPH_ISCC="$PWD/build/cmake-mingw/tools/inno-5.6.1/app/ISCC.exe"
cmake --build build/cmake-mingw --target installer
```

On Linux this requires `innoextract` and Wine and invokes ISCC without a display
or Xvfb. The output is
`build/cmake-mingw/installer/processhacker-2.39-pentium-mmx-setup.exe`.
ZIP compression keeps decompression memory low. The application name remains
`Process Hacker`; the default installation directory and Start Menu group
remain `Process Hacker 2`. The separate setup AppId is
`Process_Hacker2_PentiumMMX`.

## GitHub builds and releases

See [manual builds and releases](RELEASING.md) for the Bookworm/Wine
GitHub Actions workflow, downloadable setup and binary ZIP, draft releases,
and local testing with `act`. The job container includes Node.js 24 for the
workflow's JavaScript actions; the Windows application still uses Bookworm's
MinGW GCC 12 toolchain.

## License and credits

Process Hacker is licensed under the GNU GPL, version 3 or later; see
[LICENSE.txt](LICENSE.txt) and [COPYRIGHT.txt](COPYRIGHT.txt).
Original upstream and third-party copyright notices are retained.
See [THIRD-PARTY-NOTICES.txt](THIRD-PARTY-NOTICES.txt) for PSEH2 and MinGW-w64
runtime notices.

Build integration and compatibility additions:
Copyright (C) 2026 Gianluigi Tiesi <sherpya@gmail.com>.
