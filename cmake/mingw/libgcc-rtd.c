/*
 * Copyright (C) 2026 Gianluigi Tiesi <sherpya@gmail.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

/* GCC -mrtd expects its generated 64-bit division libcalls to pop arguments.
 * The toolchain's libgcc is cdecl. Keep the normal symbols for the CRT and
 * adapt only references emitted by the /Gz-compatible application sources. */
typedef unsigned long long U64;
typedef long long S64;
extern U64 __cdecl __udivdi3(U64, U64);
extern U64 __cdecl __umoddi3(U64, U64);
extern S64 __cdecl __divdi3(S64, S64);
extern S64 __cdecl __moddi3(S64, S64);
extern U64 __cdecl __udivmoddi4(U64, U64, U64 *);

#define BINARY_ADAPTER(name, routine, type) \
    type __stdcall name(type a, type b) __asm__("_" #name); \
    type __stdcall name(type a, type b) { return routine(a, b); }
BINARY_ADAPTER(PhRtdUdivdi3, __udivdi3, U64)
BINARY_ADAPTER(PhRtdUmoddi3, __umoddi3, U64)
BINARY_ADAPTER(PhRtdDivdi3, __divdi3, S64)
BINARY_ADAPTER(PhRtdModdi3, __moddi3, S64)

U64 __stdcall PhRtdUdivmoddi4(U64, U64, U64 *) __asm__("_PhRtdUdivmoddi4");
U64 __stdcall PhRtdUdivmoddi4(U64 a, U64 b, U64 *remainder)
{
    return __udivmoddi4(a, b, remainder);
}
