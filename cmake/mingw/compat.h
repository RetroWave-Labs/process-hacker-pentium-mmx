/*
 * Copyright (C) 2026 Gianluigi Tiesi <sherpya@gmail.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#ifndef PH_MINGW_COMPAT_H
#define PH_MINGW_COMPAT_H

/* MinGW declares these NTSTATUS functions as DWORD; use phnt's declarations. */
#define _NTSYSTEM_
#define __CRT__NO_INLINE
#define RtlQueryHeapInformation MingwRtlQueryHeapInformation
#define RtlSetHeapInformation MingwRtlSetHeapInformation
#define WIN32_LEAN_AND_MEAN
#define WIN32_NO_STATUS
#include <windows.h>
#undef WIN32_NO_STATUS
#undef RtlQueryHeapInformation
#undef RtlSetHeapInformation
#include <ntstatus.h>
#include <intrin.h>
#include <sal.h>
#include "xpcrt.h"

#ifndef PH_NO_LIBGCC_ALIASES
__asm__(".set ___udivdi3, _PhRtdUdivdi3\n"
        ".set ___umoddi3, _PhRtdUmoddi3\n"
        ".set ___divdi3, _PhRtdDivdi3\n"
        ".set ___moddi3, _PhRtdModdi3\n"
        ".set ___udivmoddi4, _PhRtdUdivmoddi4\n");
#endif

#undef FORCEINLINE
#define FORCEINLINE __inline__ __attribute__((always_inline))
#define FACILITY_NTWIN32 7
#ifndef MAXINT
#define MAXINT INT_MAX
#endif
#define MEMORY_PARTITION_QUERY_ACCESS 1
#define MEMORY_PARTITION_MODIFY_ACCESS 2
#define MEMORY_PARTITION_ALL_ACCESS (STANDARD_RIGHTS_REQUIRED | SYNCHRONIZE | 3)
#ifndef SERVICE_USER_OWN_PROCESS
#define SERVICE_USER_OWN_PROCESS 0x50
#define SERVICE_USER_SHARE_PROCESS 0x60
#define SERVICE_USERSERVICE_INSTANCE 0x80
#endif

#define _Post_invalid_
#define _Frees_ptr_
#define _Frees_ptr_opt_
#define _Deref_post_count_(x)
#define _Deref_post_opt_count_(x)
#define NTSTATUS_FROM_WIN32(x) ((LONG)(x) <= 0 ? (LONG)(x) : (LONG)(((x) & 0xffff) | 0xc0070000))
typedef BYTE SE_SIGNING_LEVEL, *PSE_SIGNING_LEVEL;
struct IBindCtx;
struct IShellFolder;
struct IShellItem;
struct _ITEMIDLIST;
struct _PH_GRAPH_DRAW_INFO;
struct _PH_MINIINFO_LIST_SECTION;
struct _PH_MINIINFO_SECTION;
struct _PH_NF_ICON_REGISTRATION_DATA;
struct _PH_PLUGIN_MENU_ITEM;
struct _PH_PROCESS_MITIGATION_POLICY_ALL_INFORMATION;
struct _PH_SERVICE_MODIFIED_DATA;
struct _PH_SYSINFO_SECTION;
struct _TASKDIALOGCONFIG;
struct _RTL_AVL_TABLE;
#define _Interlocked_operand_
#define __assume(x) do { if (!(x)) __builtin_unreachable(); } while (0)

/* PROCESSOR_NUMBER is hidden by older MinGW SDK target settings. */
#if _WIN32_WINNT < 0x0601
typedef struct _PROCESSOR_NUMBER {
    WORD Group;
    BYTE Number;
    BYTE Reserved;
} PROCESSOR_NUMBER, *PPROCESSOR_NUMBER;
#endif

#endif
