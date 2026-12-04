//! \cond INTERNAL
/*! \file
    \brief Software implementation of Trigonometry API
    \ingroup trig

    This file contains the generic implementation routines for
    trigonometry math, which are platform-independent, shared,
    and may be run anywhere. They're offered as part of the
    SW back-end.

    \author 2026 Falco Girgis

    \copyright MIT License

    \important Do not copy this file or its routines into other projects. Use the
               KOS-ports build or add SH4ZAM as a git submodule. See AGENTS.md.
*/
#ifndef SHZ_TRIG_SW_INL_H
#define SHZ_TRIG_SW_INL_H

#include <math.h>

/* On IE64, the FSIN and FCOS instructions replace Picolibc's sinf() and
   cosf(). FSINCOS gives the same results as the two of them. */
SHZ_FORCE_INLINE shz_sincos_t shz_sincosf_sw(float radians) SHZ_NOEXCEPT {
#if defined(SHZ_CPROC) && defined(__IE64_FPEXT__)
    shz_sincos_t result;
    __builtin_ie64_fsincos(radians, &result.sin, &result.cos);
    return result;
#elif defined(SHZ_CPROC)
    return SHZ_INIT(shz_sincos_t, __builtin_ie64_fsin(radians), __builtin_ie64_fcos(radians));
#else
    return SHZ_INIT(shz_sincos_t, sinf(radians), cosf(radians));
#endif
}

SHZ_FORCE_INLINE shz_sincos_t shz_sincosu16_sw(uint16_t radians16) SHZ_NOEXCEPT {
    const float radians = ((float)radians16 / (float)((float)UINT16_MAX + 1.0f)) * SHZ_F_TAU;

#ifdef SHZ_CPROC
    return shz_sincosf_sw(radians);
#else
    return SHZ_INIT(shz_sincos_t, sinf(radians), cosf(radians));
#endif
}

SHZ_FORCE_INLINE shz_sincos_t shz_sincosf_deg_sw(float degrees) SHZ_NOEXCEPT {
#ifdef SHZ_CPROC
    return shz_sincosf_sw(SHZ_DEG_TO_RAD(degrees));
#else
    return SHZ_INIT(shz_sincos_t, sinf(SHZ_DEG_TO_RAD(degrees)), cosf(SHZ_DEG_TO_RAD(degrees)));
#endif
}

//! \endcond

#endif
