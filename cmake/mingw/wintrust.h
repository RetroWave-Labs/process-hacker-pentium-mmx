/*
 * Copyright (C) 2026 Gianluigi Tiesi <sherpya@gmail.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#ifndef PH_MINGW_WINTRUST_H
#define PH_MINGW_WINTRUST_H

#pragma push_macro("NTDDI_VERSION")
#undef NTDDI_VERSION
#define NTDDI_VERSION 0x06020000
#include_next <wintrust.h>
#pragma pop_macro("NTDDI_VERSION")

#endif
