/*
 * Copyright (C) 2026 Gianluigi Tiesi <sherpya@gmail.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include <ph.h>
#include <mapimg.h>
#include <errno.h>

static int __cdecl Compare(void *context, const void *a, const void *b)
{
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y ? 1 : x < y ? -1 : 0) * *(int *)context;
}

static void TestCrt(void)
{
    int values[] = { 5, 2, -4, 5, 0, 1, -9 };
    int order = -1;
    size_t i;
    WCHAR buffer[4], first[] = L"a,b;c", second[] = L"x:y";
    WCHAR *one = NULL, *two = NULL;

    PhCrtQsort(values, RTL_NUMBER_OF(values), sizeof(int), Compare, &order);
    for (i = 1; i < RTL_NUMBER_OF(values); i++) assert(values[i - 1] >= values[i]);
    PhCrtQsort(NULL, 0, sizeof(int), Compare, &order);
    assert(PhCrtWcscpy(buffer, 4, L"abc") == 0 && !wcscmp(buffer, L"abc"));
    assert(PhCrtWcscpy(buffer, 4, L"abcd") == ERANGE && !buffer[0]);
    assert(PhCrtWcsncpy(buffer, 4, L"abcdef", _TRUNCATE) == STRUNCATE);
    assert(!wcscmp(buffer, L"abc"));
    assert(PhCrtWcsncpy(buffer, 4, L"abcdef", 2) == 0 && !wcscmp(buffer, L"ab"));
    assert(!wcscmp(PhCrtWcstok(first, L",;", &one), L"a"));
    assert(!wcscmp(PhCrtWcstok(second, L":", &two), L"x"));
    assert(!wcscmp(PhCrtWcstok(NULL, L",;", &one), L"b"));
    assert(!wcscmp(PhCrtWcstok(NULL, L":", &two), L"y"));
    assert(!PhCrtWcstok(NULL, L":", &two));
}

static void TestScalar(void)
{
    ULONG words[67];
    FLOAT numbers[67];
    size_t offset, count, i;
    for (offset = 0; offset < 4; offset++)
        for (count = 0; count < 64; count++)
        {
            memset(words, 0, sizeof(words));
            for (i = 0; i < RTL_NUMBER_OF(numbers); i++) numbers[i] = 12;
            PhFillMemoryUlong(words + offset, 0x12345678, count);
            PhDivideSinglesBySingle(numbers + offset, 4, count);
            for (i = 0; i < RTL_NUMBER_OF(words); i++)
            {
                BOOLEAN inside = i >= offset && i < offset + count;
                assert(words[i] == (inside ? 0x12345678 : 0));
                assert(numbers[i] == (inside ? 3 : 12));
            }
        }
}

static void TestSeh(void)
{
    ULONG chain = __readfsdword(0);
    volatile ULONG caught = 0;
    LONG *page = VirtualAlloc(NULL, 4096, MEM_RESERVE | MEM_COMMIT, PAGE_NOACCESS);
    PH_MAPPED_IMAGE image;
    BYTE truncated[1] = { 0 };
    size_t i;
    assert(page);
    PH_TRY
    {
        PH_TRY { *(volatile LONG *)page = 1; }
        PH_EXCEPT (PH_EXCEPTION_CODE() == STATUS_ACCESS_VIOLATION ?
            EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH)
        { caught++; }
        PH_END_EXCEPT
        RtlRaiseStatus(STATUS_NO_MEMORY);
    }
    PH_EXCEPT (PH_EXCEPTION_CODE() == STATUS_NO_MEMORY ?
        EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH)
    { caught++; }
    PH_END_EXCEPT
    assert(caught == 2 && chain == __readfsdword(0));
    VirtualFree(page, 0, MEM_RELEASE);
    for (i = 0; i < 100; i++)
    {
        assert(!NT_SUCCESS(PhInitializeMappedImage(&image, truncated, sizeof(truncated))));
        assert(chain == __readfsdword(0));
    }
}

int __cdecl main(void)
{
    volatile unsigned long long a = 0x123456789abcdef0ULL, b = 123456789ULL;
    volatile long long negative = -0x123456789abcdef0LL;
    assert(NT_SUCCESS(PhInitializePhLib()));
    assert(a / b == 10625324683ULL && a % b == 18167433ULL);
    assert(negative / (long long)b == -10625324683LL);
    assert(negative % (long long)b == -18167433LL);
    TestCrt();
    TestScalar();
    TestSeh();
    puts("MinGW compatibility tests passed.");
    return 0;
}
