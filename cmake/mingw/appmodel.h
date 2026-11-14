/*
 * Copyright (C) 2026 Gianluigi Tiesi <sherpya@gmail.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#ifndef PH_MINGW_APPMODEL_H
#define PH_MINGW_APPMODEL_H
/* These APIs are resolved with GetProcAddress on Windows 8 and later. */
#define PACKAGE_INFORMATION_BASIC 0
typedef union PACKAGE_VERSION {
    UINT64 Version;
    struct { USHORT Revision, Build, Minor, Major; };
} PACKAGE_VERSION;
typedef struct PACKAGE_ID {
    UINT32 reserved;
    UINT32 processorArchitecture;
    PACKAGE_VERSION version;
    PWSTR name;
    PWSTR publisher;
    PWSTR resourceId;
    PWSTR publisherId;
} PACKAGE_ID;
#endif
