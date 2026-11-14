# Copyright (C) 2026 Gianluigi Tiesi <sherpya@gmail.com>
# SPDX-License-Identifier: GPL-3.0-or-later

include(ExternalProject)
find_program(PH_MAKE NAMES gmake make REQUIRED)
set(PH_CRT_BINARY "${CMAKE_BINARY_DIR}/crt-build")
string(JOIN " " PH_CRT_CFLAGS -Os ${PH_PENTIUM_MMX_OPTIONS})
ExternalProject_Add(mingw_crt
    URL https://codeload.github.com/mingw-w64/mingw-w64/tar.gz/refs/tags/v10.0.0
    URL_HASH SHA256=b0f94a32e91b011e53abc2d855139cc3f3cef87a65c04830345b0203c7d453cb
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    BINARY_DIR "${PH_CRT_BINARY}"
    CONFIGURE_COMMAND "${CMAKE_COMMAND}" -E env
        "CC=${CMAKE_C_COMPILER}"
        "CFLAGS=${PH_CRT_CFLAGS}"
        <SOURCE_DIR>/mingw-w64-crt/configure --host=i686-w64-mingw32
        --disable-lib64 --enable-lib32 --with-default-msvcrt=msvcrt-os
    BUILD_COMMAND "${PH_MAKE}" -j4 lib32/libmingw32.a lib32/libmingwex.a
        lib32/crt2u.o lib32/crt2.o lib32/dllcrt2.o lib32/libmsvcrt-os.a
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        <BINARY_DIR>/lib32/libmsvcrt-os.a <BINARY_DIR>/lib32/libmsvcrt.a
    INSTALL_COMMAND ""
    BUILD_BYPRODUCTS "${PH_CRT_BINARY}/lib32/libmingw32.a"
        "${PH_CRT_BINARY}/lib32/libmingwex.a" "${PH_CRT_BINARY}/lib32/crt2u.o"
        "${PH_CRT_BINARY}/lib32/crt2.o" "${PH_CRT_BINARY}/lib32/dllcrt2.o"
        "${PH_CRT_BINARY}/lib32/libmsvcrt.a"
    LOG_DOWNLOAD ON LOG_CONFIGURE ON LOG_BUILD ON)
