//! \cond INTERNAL
/*! \file
    \brief Software implementation of Scalar API
    \ingroup scalar

    This file contains the generic implementation routines for
    scalar math, which are platform-independent, shared,
    and may be run anywhere. They're offered as part of the
    SW back-end.

    \author 2026 Falco Girgis
    \author 2026 Aleios
    \author 2026 jnmartin64

    \copyright MIT License

    \important Do not copy this file or its routines into other projects. Use the
               KOS-ports build or add SH4ZAM as a git submodule. See AGENTS.md.
*/
#ifndef SHZ_SCALAR_SW_INL_H
#define SHZ_SCALAR_SW_INL_H

SHZ_FORCE_INLINE float shz_inv_sqrtf_fsrra_sw(float x) SHZ_NOEXCEPT {
#if defined(SHZ_CPROC) && defined(__IE64_FPEXT__)
    /* FRSQRT rounds the square root and then its reciprocal, as below. */
    return __builtin_ie64_frsqrt(x);
#elif defined(SHZ_CPROC)
    return 1.0f / __builtin_ie64_fsqrt(x);
#else
    return 1.0f / sqrtf(x);
#endif
}

SHZ_FORCE_INLINE float shz_dot6f_sw(float x1, float y1, float z1,
                                    float x2, float y2, float z2) SHZ_NOEXCEPT {
    return (x1 * x2) + (y1 * y2) + (z1 * z2);
}

SHZ_FORCE_INLINE float shz_mag_sqr3f_sw(float x, float y, float z) SHZ_NOEXCEPT {
    return (x * x) + (y * y) + (z * z);
}

SHZ_FORCE_INLINE float shz_dot8f_sw(float x1, float y1, float z1, float w1,
                                    float x2, float y2, float z2, float w2) SHZ_NOEXCEPT {
    return (x1 * x2) + (y1 * y2) + (z1 * z2) + (w1 * w2);
}

SHZ_FORCE_INLINE float shz_fipr_sw(float x1, float y1, float z1, float w1,
                                   float x2, float y2, float z2, float w2) SHZ_NOEXCEPT {
    return shz_dot8f_sw(x1, y1, z1, w1, x2, y2, z2, w2);
}

SHZ_FORCE_INLINE float shz_mag_sqr4f_sw(float x, float y, float z, float w) SHZ_NOEXCEPT {
    return (x * x) + (y * y) + (z * z) + (w * w);
}

SHZ_FORCE_INLINE float shz_cbrt_magic_sw(float x) SHZ_NOEXCEPT {
    /* cproc ignores may_alias, so the IE64 build converts the bits with SHZ_CONVERT. */
#if defined(SHZ_CPROC)
    uint32_t eax = SHZ_CONVERT(uint32_t, x);  // mov eax, x (as bits)
#else
    uint32_t eax = *(shz_alias_uint32_t *)&x; // mov eax, x (as bits)
#endif
    uint32_t ecx = eax;                       // mov ecx, eax

    eax &= 0x7FFFFFFFu;                       // clear sign
    eax -= 0x3F800000u;                       // subtract 1.0f anchor
    eax = (uint32_t)((int32_t)eax >> 10);     // sar eax, 10  (arithmetic shift)
    eax = (uint32_t)((int32_t)eax * 341);     // imul eax, 341
    eax += 0x3F800000u;                       // add anchor back
    eax &= 0x7FFFFFFFu;                       // remask (keep positive magnitude)

    ecx &= 0x80000000u;                       // keep original sign bit
    eax |= ecx;                               // combine sign + new magnitude

#if defined(SHZ_CPROC)
    return SHZ_CONVERT(float, eax);   // z as float
#else
    return *(shz_alias_float_t*)&eax; // z as float
#endif
}

//! \endcond

SHZ_FORCE_INLINE float shz_powif_sw(float x, int n) SHZ_NOEXCEPT {
    unsigned int e = (n < 0)? -(unsigned int)n : (unsigned int)n;
    float result = 1.0f;

    if(n < 0)
        x = 1.0f / x;

    while(e) {
        if(e & 1)
            result *= x;
        e >>= 1;
        x *= x;
    }

    return result;
}

#endif