/*
 * Copyright (C) 2026 Gianluigi Tiesi <sherpya@gmail.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#ifndef PH_XP_CRT_H
#define PH_XP_CRT_H
#include <stdlib.h>
#include <wchar.h>

/* XP's system msvcrt predates these secure-CRT entry points. */
void __cdecl PhCrtQsort(void *, size_t, size_t,
    int (__cdecl *)(void *, const void *, const void *), void *);
errno_t __cdecl PhCrtWcsncpy(wchar_t *, size_t, const wchar_t *, size_t);
errno_t __cdecl PhCrtWcscpy(wchar_t *, size_t, const wchar_t *);
wchar_t *__cdecl PhCrtWcstok(wchar_t *, const wchar_t *, wchar_t **);
#define qsort_s PhCrtQsort
#define wcsncpy_s PhCrtWcsncpy
#define wcscpy_s PhCrtWcscpy
#define wcstok_s PhCrtWcstok
#endif
