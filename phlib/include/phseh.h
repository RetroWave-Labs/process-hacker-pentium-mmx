/*
 * Copyright (C) 2026 Gianluigi Tiesi <sherpya@gmail.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#ifndef PH_SEH_H
#define PH_SEH_H

/* Preserve actual Windows SEH on both MSVC and 32-bit GCC. */
#ifdef __GNUC__
#include <pseh/pseh2.h>
#define PH_TRY _SEH2_TRY
#define PH_EXCEPT(x) _SEH2_EXCEPT(x)
#define PH_END_EXCEPT _SEH2_END;
#define PH_SEH_RETURN(x) _SEH2_YIELD(return (x))
#define PH_EXCEPTION_CODE() _SEH2_GetExceptionCode()
#else
#define PH_TRY __try
#define PH_EXCEPT(x) __except(x)
#define PH_END_EXCEPT
#define PH_SEH_RETURN(x) return (x)
#define PH_EXCEPTION_CODE() GetExceptionCode()
#endif

#endif
