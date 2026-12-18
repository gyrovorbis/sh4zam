//! \cond INTERNAL
/*! \file
    \brief SH4-specific C defines

    This file contains SH4-specific C macros and definitions, which are
    to be considered as "private" to the SH4 back-end.

    \author 2026 Falco Girgis

    \copyright MIT License

    \important Do not copy this file or its routines into other projects. Use the
               KOS-ports build or add SH4ZAM as a git submodule. See AGENTS.md.
*/
#ifndef SHZ_CDEFS_SH4_INL_H
#define SHZ_CDEFS_SH4_INL_H

#include <assert.h>

//! Debug-only sanity checks to ensure we don't have `double`-precision variables changing FPSCR.SZ when a SH4ZAM routine needs to set it.
#define SHZ_ASSERT_FPSCR_SZ_(v)     assert(!!(__builtin_sh_get_fpscr() & (1 << 20)) == (v))
//! Debug-only sanity checks to ensure we aren't still in FPSCR.PR = 1 `double`-precision mode when a SH4ZAM routine relies on single-precision FPU instructions.
#define SHZ_ASSERT_FPSCR_PR_(v)     assert(!!(__builtin_sh_get_fpscr() & (1 << 19)) == (v))
//! Utility macro for issuing the `FSCHG` instruciton, which swaps the value of the FPSCR.SZ bit.
#define SHZ_FSCHG()                 asm volatile("fschg")
//! Utility macro for a prefetch which is also an instruction barrier (but not a memory barrier) on SH4.
#define SHZ_PREFETCH_(ptr)          asm volatile("pref @%0" : : "r" (ptr))

#endif
