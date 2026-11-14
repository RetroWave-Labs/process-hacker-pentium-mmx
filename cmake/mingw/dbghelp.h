/*
 * Copyright (C) 2026 Gianluigi Tiesi <sherpya@gmail.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#ifndef PH_MINGW_DBGHELP_H
#define PH_MINGW_DBGHELP_H
/* MinGW-w64 10 names SYMBOL_INFO.Index "info". Fix the SDK declaration. */
#pragma push_macro("info")
#undef info
#define info Index
#include_next <dbghelp.h>
#pragma pop_macro("info")

typedef struct _IMAGEHLP_DEFERRED_SYMBOL_LOADW64 {
    DWORD SizeOfStruct;
    DWORD64 BaseOfImage;
    DWORD CheckSum;
    DWORD TimeDateStamp;
    WCHAR FileName[MAX_PATH + 1];
    BOOLEAN Reparse;
    HANDLE hFile;
    DWORD Flags;
} IMAGEHLP_DEFERRED_SYMBOL_LOADW64, *PIMAGEHLP_DEFERRED_SYMBOL_LOADW64;
#endif
