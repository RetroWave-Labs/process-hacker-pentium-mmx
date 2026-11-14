/*
 * Copyright (C) 2026 Gianluigi Tiesi <sherpya@gmail.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#ifndef PH_MINGW_MSTCPIP_H
#define PH_MINGW_MSTCPIP_H

/* Use the native declarations from phnt. */
#define RtlIpv6AddressToStringW MingwRtlIpv6AddressToStringW
#define RtlIpv6AddressToStringExW MingwRtlIpv6AddressToStringExW
#define RtlIpv4AddressToStringW MingwRtlIpv4AddressToStringW
#define RtlIpv4AddressToStringExW MingwRtlIpv4AddressToStringExW
#define RtlIpv4StringToAddressW MingwRtlIpv4StringToAddressW
#define RtlIpv4StringToAddressExW MingwRtlIpv4StringToAddressExW
#define RtlIpv6StringToAddressExW MingwRtlIpv6StringToAddressExW
#include_next <mstcpip.h>
#undef RtlIpv6AddressToStringW
#undef RtlIpv6AddressToStringExW
#undef RtlIpv4AddressToStringW
#undef RtlIpv4AddressToStringExW
#undef RtlIpv4StringToAddressW
#undef RtlIpv4StringToAddressExW
#undef RtlIpv6StringToAddressExW

#endif
