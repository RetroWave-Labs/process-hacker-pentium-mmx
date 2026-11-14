/*
 * Copyright (C) 2026 Gianluigi Tiesi <sherpya@gmail.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "xpcrt.h"
#include <errno.h>
#include <string.h>

typedef int (__cdecl *PH_CRT_COMPARE)(void *, const void *, const void *);

static void PhCrtSwap(unsigned char *a, unsigned char *b, size_t width)
{
    while (width--)
    {
        unsigned char value = *a;
        *a++ = *b;
        *b++ = value;
    }
}

static void PhCrtSift(unsigned char *base, size_t root, size_t count,
    size_t width, PH_CRT_COMPARE compare, void *context)
{
    while (root < count / 2)
    {
        size_t child = root * 2 + 1;
        if (child + 1 < count && compare(context,
            base + child * width, base + (child + 1) * width) < 0)
            child++;
        if (compare(context, base + root * width, base + child * width) >= 0)
            break;
        PhCrtSwap(base + root * width, base + child * width, width);
        root = child;
    }
}

void __cdecl PhCrtQsort(void *base, size_t count, size_t width,
    PH_CRT_COMPARE compare, void *context)
{
    size_t i;
    if (count < 2 || !width) return;
    if (!base || !compare || count > (size_t)-1 / width)
    {
        errno = EINVAL;
        return;
    }
    for (i = count / 2; i; i--)
        PhCrtSift(base, i - 1, count, width, compare, context);
    for (i = count - 1; i; i--)
    {
        PhCrtSwap(base, (unsigned char *)base + i * width, width);
        PhCrtSift(base, 0, i, width, compare, context);
    }
}

errno_t __cdecl PhCrtWcsncpy(wchar_t *dest, size_t capacity,
    const wchar_t *source, size_t count)
{
    size_t i = 0;
    if (!dest || !capacity) return EINVAL;
    if (!count) { dest[0] = 0; return 0; }
    if (!source) { dest[0] = 0; return EINVAL; }
    while (i < count && source[i])
    {
        if (i + 1 == capacity)
        {
            dest[i] = 0;
            if (count == _TRUNCATE) return STRUNCATE;
            dest[0] = 0;
            return ERANGE;
        }
        dest[i] = source[i];
        i++;
    }
    dest[i] = 0;
    return 0;
}

errno_t __cdecl PhCrtWcscpy(wchar_t *dest, size_t capacity, const wchar_t *source)
{
    return PhCrtWcsncpy(dest, capacity, source, (size_t)-2);
}

wchar_t *__cdecl PhCrtWcstok(wchar_t *string, const wchar_t *delimiters,
    wchar_t **context)
{
    wchar_t *end;
    if (!context || !delimiters) return NULL;
    if (!string) string = *context;
    if (!string) return NULL;
    string += wcsspn(string, delimiters);
    if (!*string) { *context = NULL; return NULL; }
    end = wcspbrk(string, delimiters);
    if (end) *end++ = 0;
    *context = end;
    return string;
}
