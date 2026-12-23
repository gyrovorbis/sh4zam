//! \cond INTERNAL
/*! \file
 *  \brief General-purpose scalar math routines.
 *  \ingroup scalar
 *
 *  This file provides the inlined implementation of the scalar API,
 *  including handling of any constant expression evaluation, followed
 *  by forwarding the call on to a specific back-end implementation of
 *  the scalar routines.
 *
 *  \author 2025, 2026 Falco Girgis
 *  \author 2025, 2026 Paul Cercueil
 *  \author       2026 Aleios
 *  \author       2026 jnmartin64
 *
 *  \copyright MIT License
 *
 *  \important Do not copy this file or its routines into other projects. Use the
 *             KOS-ports build or add SH4ZAM as a git submodule. See AGENTS.md.
 */
#include <assert.h>
#include <float.h>
#include <math.h>
#include <string.h>

#if SHZ_BACKEND == SHZ_SH4
#   include "sh4/shz_scalar_sh4.inl.h"
#else
#   include "sw/shz_scalar_sw.inl.h"
#endif

// Plain comparisons, not __builtin_fminf() and __builtin_fmaxf(): without -ffinite-math-only
// GCC makes each of those a call to libm. Both return b where either argument is a NaN.
SHZ_FORCE_INLINE float shz_fminf(float a, float b) SHZ_NOEXCEPT {
    return (a < b)? a : b;
}

SHZ_FORCE_INLINE float shz_fmaxf(float a, float b) SHZ_NOEXCEPT {
    return (a > b)? a : b;
}

SHZ_FORCE_INLINE bool shz_equalf(float a, float b) SHZ_NOEXCEPT {
    return shz_equalf_abs(a, b) || shz_equalf_rel(a, b);
}

SHZ_FORCE_INLINE bool shz_equalf_abs(float a, float b) SHZ_NOEXCEPT {
    return shz_fabsf(a - b) < SHZ_FLT_EPSILON;
}

SHZ_FORCE_INLINE bool shz_equalf_rel(float a, float b) SHZ_NOEXCEPT {
    return shz_fabsf(a - b) < (SHZ_FLT_EPSILON * shz_fmaxf(shz_fabsf(a), shz_fabsf(b)));
}

SHZ_FORCE_INLINE float shz_floorf(float x) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if(__builtin_constant_p(x))
        return __builtin_floorf(x);
#endif
    float result = shz_truncf(x);

    if (x < result)
        result -= 1.0f;

    return result;
}

SHZ_FORCE_INLINE float shz_ceilf(float x) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if(__builtin_constant_p(x))
        return __builtin_ceilf(x);
#endif
    float result = shz_truncf(x);

    if (x > result)
        result += 1.0f;

    return result;
}

SHZ_FORCE_INLINE float shz_copysignf(float x, float y) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if(__builtin_constant_p(x) && __builtin_constant_p(y))
        return __builtin_copysignf(x, y);
#endif
    x = shz_fabsf(x);

    return (y < 0.0f)? -x : x;
}

SHZ_INLINE float shz_roundf(float x) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if(__builtin_constant_p(x))
        return __builtin_roundf(x);
#endif
    if(x > 0.0f) {
        float xfloor = shz_truncf(x);

        if(x - xfloor >= 0.5f)
            xfloor += 1.0f;

        return xfloor;
    } else if(x < 0.0f)
        return -shz_roundf(-x);
    else
        return x;
}

SHZ_FORCE_INLINE float shz_truncf(float x) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if(__builtin_constant_p(x))
        return __builtin_truncf(x);
#endif
    if(shz_fabsf(x) >= 8388608.0f)
        return x;

    return (float)(int32_t)x;
}

SHZ_FORCE_INLINE float shz_fdimf(float x, float y) SHZ_NOEXCEPT {
    return (x > y)? x - y : 0.0f;
}

SHZ_FORCE_INLINE float shz_hypotf(float x, float y) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if(__builtin_constant_p(x) && __builtin_constant_p(y))
        return __builtin_hypotf(x, y);
#endif
    // 0x1p62f
    const float overflow_limit = 4611686018427387904.0f;
    // 0x1p-66f
    const float scale_down     = 1.35525271560688054250931600e-20f;
    // 0x1p66f
    const float scale_up       = 73786976294838206464.0f;

    if(SHZ_UNLIKELY(shz_fmaxf(shz_fabsf(x), shz_fabsf(y)) > overflow_limit)) {
        volatile float scaled_x = x * scale_down;
        volatile float scaled_y = y * scale_down;
        volatile float root;

        x    = scaled_x;
        y    = scaled_y;
        root = shz_sqrtf((x * x) + (y * y));

        return root * scale_up;
    }

    return shz_sqrtf((x * x) + (y * y));
}

// https://www.musicdsp.org/en/latest/Other/206-fast-cube-root-square-root-and-reciprocal-for-x86-sse-cpus.html#id2
// cuberoot_sse_16bits( float x ) -> fast_cbrt_2step(float x)
SHZ_FORCE_INLINE float shz_cbrt_newton1(float x, float z) SHZ_NOEXCEPT {
    float r = shz_inv_sqrtf_fsrra(3.0f * z * z);

    return ((2.0f / 3.0f) * z) + (x * r * r);
}

SHZ_FORCE_INLINE float shz_cbrt_newton2(float x) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    float z = shz_cbrt_magic_sh4(x);
#else
    float z = shz_cbrt_magic_sw(x);
#endif
    z = shz_cbrt_newton1(x, z);
    z = shz_cbrt_newton1(x, z);

    return z;
}

SHZ_FORCE_INLINE float shz_cbrtf(float x) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if(__builtin_constant_p(x))
        return __builtin_cbrtf(x);
#endif
    if(SHZ_UNLIKELY(x == 0.0f))
        return 0.0f;

    return shz_cbrt_newton2(x);
}

SHZ_COLD
SHZ_FORCE_INLINE float shz_fmodf_reduce_slow(float num, float denom) SHZ_NOEXCEPT {
    uint32_t u;

    float    step, step_hi, step_lo;
    float    scale  = 1.0f;
    unsigned chunks = 0;
    // 0x1p127f
    const float max_pow2 = 170141183460469231731687303715884105728.0f;

    if(num >= max_pow2) {
        num   *= 0.5f;
        denom *= 0.5f;
        scale  = 2.0f;
    }

    memcpy(&u, &denom, 4);
    u &= 0xfffff000u;

    step    = denom;
    memcpy(&step_hi, &u, 4);
    step_lo = denom - step_hi;

    while(step <= num * (1.0f / 16777216.0f) && chunks < 24) {
        step    *= 16777216.0f;
        step_hi *= 16777216.0f;
        step_lo *= 16777216.0f;
        chunks  += 2;
    }

    if(step <= num * (1.0f / 4096.0f)) {
        step    *= 4096.0f;
        step_hi *= 4096.0f;
        step_lo *= 4096.0f;
        ++chunks;
    }

    for(;;) {
        const float    quot = (float)(int32_t)(num / step + 0.00390625f);
        volatile float part = num - quot * step_hi;

        num = part - quot * step_lo;

        if(num < 0.0f)
            num += step;

        if(!chunks--)
            return num * scale;

        step    *= 1.0f / 4096.0f;
        step_hi *= 1.0f / 4096.0f;
        step_lo *= 1.0f / 4096.0f;
    }
}

SHZ_FORCE_INLINE float shz_fmodf_reduce(float num, float denom) SHZ_NOEXCEPT {
    if(SHZ_UNLIKELY(num * (1.0f / 4096.0f) >= denom))
        return shz_fmodf_reduce_slow(num, denom);

    num -= (float)(int32_t)shz_divf_fsrra(num, denom) * denom;

    if(num < 0.0f)
        num += denom;
    else if(num >= denom)
        num -= denom;

    return num;
}

SHZ_FORCE_INLINE float shz_remainderf(float num, float denom) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if(__builtin_constant_p(num) && __builtin_constant_p(denom))
        return __builtin_remainderf(num, denom);
#endif

    const float abs_num   = shz_fabsf(num);
    const float abs_denom = shz_fabsf(denom);
    const float half      = abs_denom * 0.5f;
    float       result    = shz_fmodf_reduce(abs_num, abs_denom);

    if(result > half || (result == half && shz_fmodf_reduce(abs_num * 0.5f, abs_denom) >= half))
        result -= abs_denom;

    return (num < 0.0f)? -result : result;
}

SHZ_FORCE_INLINE float shz_fmodf(float num, float denom) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if(__builtin_constant_p(num) && __builtin_constant_p(denom))
        return __builtin_fmodf(num, denom);
#endif
    const float result = shz_fmodf_reduce(shz_fabsf(num), shz_fabsf(denom));

    return (num < 0.0f)? -result : result;
}

SHZ_FORCE_INLINE float shz_fremquof(float num, float denom, float* quot) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if(__builtin_constant_p(num) && __builtin_constant_p(denom)) {
        int int_quot;
        float remainder = __builtin_remquof(num, denom, &int_quot);

        *quot = int_quot;

        return remainder;
    }
#endif
    const float remainder = shz_remainderf(num, denom);

    *quot = shz_roundf((num - remainder) / denom);

    return remainder;
}

SHZ_FORCE_INLINE float shz_remquof(float num, float denom, int* quot) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if(__builtin_constant_p(num) && __builtin_constant_p(denom))
        return __builtin_remquof(num, denom, quot);
#endif

#if SHZ_BACKEND == SHZ_SH4
    return shz_remquof_sh4(num, denom, quot);
#else
    return shz_remquof_sw(num, denom, quot);
#endif
}

SHZ_FORCE_INLINE float shz_clampf(float value, float min, float max) SHZ_NOEXCEPT {
    return shz_fminf(shz_fmaxf(value, min), max);
}

SHZ_FORCE_INLINE float shz_normalizef(float current, float from, float to) SHZ_NOEXCEPT {
    const float t = to - from;
    float       q = (current - from) / t;

    SHZ_FLOAT_BARRIER(q);

    return SHZ_UNLIKELY(t == 0.0f)? 1.0f : q;
}

SHZ_FORCE_INLINE float shz_normalizef_fsrra(float current, float from, float to) SHZ_NOEXCEPT {
    return shz_divf_fsrra(current - from, to - from);
}

SHZ_FORCE_INLINE float shz_remapf(float value, float inputStart, float inputEnd, float outputStart, float outputEnd) SHZ_NOEXCEPT {
    return shz_divf(value - inputStart, inputEnd - inputStart)*(outputEnd - outputStart) + outputStart;
}

SHZ_FORCE_INLINE float shz_remapf_fsrra(float value, float inputStart, float inputEnd, float outputStart, float outputEnd) SHZ_NOEXCEPT {
     return shz_divf_fsrra(value - inputStart, inputEnd - inputStart) * (outputEnd - outputStart) + outputStart;
}

SHZ_FORCE_INLINE float shz_wrapf(float value, float min, float max) SHZ_NOEXCEPT {
    const float diff     = max - min;
    const float offset   = value - min;
    const float abs_diff = shz_fabsf(diff);
    float       result   = shz_fmodf_reduce(shz_fabsf(offset), abs_diff);

    if((offset < 0.0f) != (diff < 0.0f) && result != 0.0f)
        result = abs_diff - result;

    return (diff < 0.0f)? min - result : min + result;
}

SHZ_FORCE_INLINE float shz_wrapf_fsrra(float value, float min, float max) SHZ_NOEXCEPT {
    const float diff   = max - min;
    const float offset = value - min;
    float       result = shz_fmodf_reduce(shz_fabsf(offset), diff);

    if(offset < 0.0f && result != 0.0f)
        result = diff - result;

    return min + result;
}

/* Only here in case we ever find a platform where the compiler is so dumb
   fabsf() isn't optimal... but in the meantime, it is.
*/
SHZ_FORCE_INLINE float shz_fabsf(float x) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    return __builtin_fabsf(x);
#else
    return fabsf(x);
#endif
}

SHZ_FORCE_INLINE float shz_fmaf(float a, float b, float c) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    return shz_fmaf_sh4(a, b, c);
#else
    return a * b + c;
#endif
}

SHZ_FORCE_INLINE float shz_opaquef(float value) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    return shz_opaquef_sh4(value);
#else
    return value;
#endif
}

SHZ_FORCE_INLINE float shz_lerpf(float a, float b, float t) SHZ_NOEXCEPT {
    return shz_fmaf(t, (b - a), a);
}

SHZ_FORCE_INLINE float shz_barycentric_lerpf(float a, float b, float c, float u, float v) SHZ_NOEXCEPT {
    // Calculate the third barycentric coordinate
    float w = 1.0f - u - v;

    // Optional: Clamp u, v, w to the [0, 1] range if the point must be inside the triangle
    // This is where fmax can be used
    // u = fmax(0.0f, u);
    // v = fmax(0.0f, v);
    // w = fmax(0.0f, w);
    // Note: Naive clamping like this without re-normalizing can distort the interpolation
    // if the original u, v were outside the valid range.
    // The standard formula below assumes u+v+w = 1.

    // Perform the weighted average (interpolation)
    return shz_dot6f(a, b, c, w, u, v);
}

SHZ_FORCE_INLINE bool shz_quadratic_roots(float a, float b, float c,
                                          float* root1, float* root2) SHZ_NOEXCEPT {
    const float two_a = 2.0f * a;
    const float two_c = 2.0f * c;
    const float discriminant = (b * b) - (two_a * two_c);

    // One real root
    if(discriminant == 0.0f) {
        *root1 = *root2 = shz_divf(-b, two_a);
        return true;

    // Two real roots
    } else if(discriminant > 0.0f) {
        const float denom = shz_invf(two_a);
        const float root = shz_sqrtf_fsrra(discriminant);

        *root1 = (-b + root) * denom;
        *root2 = (-b - root) * denom;
        return true;

    // Two imaginary roots
    } else {
        *root1 = *root2 = 0.0f;
        return false;
    }
}

SHZ_FORCE_INLINE float shz_inv_sqrtf_fsrra(float x) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if(__builtin_constant_p(x))
        return 1.0f / __builtin_sqrtf(x);
#endif

#if SHZ_BACKEND == SHZ_SH4
    return shz_inv_sqrtf_fsrra_sh4(x);
#else
    return shz_inv_sqrtf_fsrra_sw(x);
#endif
}

SHZ_FORCE_INLINE float shz_inv_sqrtf(float x) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if(__builtin_constant_p(x))
        return (x == 0.0f)? 0.0f : 1.0f / __builtin_sqrtf(x);
#endif
    const float r = shz_inv_sqrtf_fsrra(x);

    return SHZ_UNLIKELY(x == 0.0f)? shz_opaquef(0.0f) : r;
}

SHZ_FORCE_INLINE float shz_sqrtf_fsrra(float x) SHZ_NOEXCEPT {
    return shz_inv_sqrtf_fsrra(x) * x;
}

SHZ_FORCE_INLINE float shz_sqrtf_fsrra_safe(float x) SHZ_NOEXCEPT {
    const float r = shz_sqrtf_fsrra(x);

    return SHZ_UNLIKELY(x == 0.0f)? shz_opaquef(0.0f) : r;
}

SHZ_FORCE_INLINE float shz_sqrtf(float x) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if(__builtin_constant_p(x))
        return __builtin_sqrtf(x);
#endif

#if SHZ_BACKEND == SHZ_SH4
    return shz_sqrtf_sh4(x);
#else
    return sqrtf(x);
#endif
}

SHZ_FORCE_INLINE float shz_invf_fsrra(float x) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if(__builtin_constant_p(x))
        return (x == 0.0f)? 0.0f : 1.0f / __builtin_fabsf(x);
#endif
    return shz_inv_sqrtf_fsrra(x * x);
}

SHZ_FORCE_INLINE float shz_invf(float x) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if (__builtin_constant_p(x))
        return (x == 0.0f)? 0.0f : 1.0f / x;
#endif
    float inv = shz_invf_fsrra(x);

    if (x < 0.0f)
        inv = -inv;

    return inv;
}

SHZ_FORCE_INLINE float shz_divf_fsrra(float num, float denom) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if(__builtin_constant_p(denom))
        return num / __builtin_fabsf(denom);
#endif
    return num * shz_invf_fsrra(denom);
}

SHZ_FORCE_INLINE float shz_divf(float num, float denom) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if(__builtin_constant_p(denom))
        return num / denom;
#endif
    return num * shz_invf(denom);
}

SHZ_FORCE_INLINE float shz_dot6f(float x1, float y1, float z1,
                                 float x2, float y2, float z2) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if(__builtin_constant_p(x1) && __builtin_constant_p(y1) && __builtin_constant_p(z1) &&
       __builtin_constant_p(x2) && __builtin_constant_p(y2) && __builtin_constant_p(z2))
        return (x1 * x2) + (y1 * y2) + (z1 * z2);
#endif

#if SHZ_BACKEND == SHZ_SH4
    return shz_dot6f_sh4(x1, y1, z1, x2, y2, z2);
#else
    return shz_dot6f_sw(x1, y1, z1, x2, y2, z2);
#endif
}

SHZ_FORCE_INLINE float shz_mag_sqr3f(float x, float y, float z) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if(__builtin_constant_p(x) && __builtin_constant_p(y) && __builtin_constant_p(z))
        return (x * x) + (y * y) + (z * z);
#endif

#if SHZ_BACKEND == SHZ_SH4
    return shz_mag_sqr3f_sh4(x, y, z);
#else
    return shz_mag_sqr3f_sw(x, y, z);
#endif
}

SHZ_FORCE_INLINE float shz_dot8f(float x1, float y1, float z1, float w1,
                                 float x2, float y2, float z2, float w2) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if(__builtin_constant_p(x1) && __builtin_constant_p(y1) && __builtin_constant_p(z1) && __builtin_constant_p(w1) &&
       __builtin_constant_p(x2) && __builtin_constant_p(y2) && __builtin_constant_p(z2) && __builtin_constant_p(w2))
        return (x1 * x2) + (y1 * y2) + (z1 * z2) + (w1 * w2);
#endif

#if SHZ_BACKEND == SHZ_SH4
    return shz_dot8f_sh4(x1, y1, z1, w1, x2, y2, z2, w2);
#else
    return shz_dot8f_sw(x1, y1, z1, w1, x2, y2, z2, w2);
#endif
}

SHZ_FORCE_INLINE float shz_fipr(float x1, float y1, float z1, float w1,
                                float x2, float y2, float z2, float w2) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    return shz_fipr_sh4(x1, y1, z1, w1, x2, y2, z2, w2);
#else
    return shz_fipr_sw(x1, y1, z1, w1, x2, y2, z2, w2);
#endif
}

SHZ_FORCE_INLINE float shz_mag_sqr4f(float x, float y, float z, float w) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if(__builtin_constant_p(x) && __builtin_constant_p(y) && __builtin_constant_p(z) && __builtin_constant_p(w))
        return (x * x) + (y * y) + (z * z) + (w * w);
#endif

#if SHZ_BACKEND == SHZ_SH4
    return shz_mag_sqr4f_sh4(x, y, z, w);
#else
    return shz_mag_sqr4f_sw(x, y, z, w);
#endif
}

SHZ_FORCE_INLINE float shz_log2f(float x) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if(__builtin_constant_p(x))
        return __builtin_log2f(x);
#endif
    const float c1 = 2.88539004f;
    const float c2 = 0.961798847f;
    const float c3 = 0.576714635f;
    const float c4 = 0.431730807f;

    uint32_t u;
    float    m;

    memcpy(&u, &x, 4);

    const uint32_t tmp = u - 0x3f3504f3u;
    const float    k   = (float)((int32_t)tmp >> 23);
    const uint32_t mu  = u - (tmp & 0xff800000u);

    memcpy(&m, &mu, 4);

    const float t = m - 1.0f;
    const float s = shz_divf_fsrra(t, m + 1.0f);
    const float z = s * s;

    float p = shz_fmaf(z, c4, c3);
    p = shz_fmaf(z, p, c2);
    p = shz_fmaf(z, p, c1);

    return shz_fmaf(s, p, k);
}

SHZ_FORCE_INLINE float shz_log10f(float x) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if(__builtin_constant_p(x))
        return __builtin_log10f(x);
#endif
    return shz_log2f(x) * SHZ_F_LOG10_2;
}

SHZ_FORCE_INLINE float shz_logf(float x) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if(__builtin_constant_p(x))
        return __builtin_logf(x);
#endif
    return shz_log2f(x) * SHZ_F_LN2;
}

SHZ_FORCE_INLINE float shz_exp2if_(int biased_exp) SHZ_NOEXCEPT {
    const uint32_t u = (uint32_t)biased_exp << 23;
    float          scale;

    memcpy(&scale, &u, 4);

    return scale;
}

SHZ_FORCE_INLINE float shz_pow2f(float p) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if(__builtin_constant_p(p))
        return __builtin_powf(2.0f, p);
#endif
    const float c1 = 0.693151295f;
    const float c2 = 0.240164429f;
    const float c3 = 0.0558000058f;
    const float c4 = 0.00901689846f;
    const float c5 = 0.00186719222f;

    const float clipp = shz_clampf(p, -126.0f, 127.999f);
    const int   i     = (int)(clipp + 127.0f);
    const float f     = clipp - (float)(i - 127);

    float q = shz_fmaf(f, c5, c4);
    q = shz_fmaf(f, q, c3);
    q = shz_fmaf(f, q, c2);
    q = shz_fmaf(f, q, c1);
    q = shz_fmaf(f, q, 1.0f);

    return q * shz_exp2if_(i);
}

SHZ_FORCE_INLINE float shz_pow10f(float p) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if(__builtin_constant_p(p))
        return __builtin_powf(10.0f, p);
#endif
    const float log10_2_hi = 0.301025391f;
    const float log10_2_lo = 4.60503907e-06f;
    const float c1         = 2.30259895f;
    const float c2         = 2.65025949f;
    const float c3         = 2.04557943f;
    const float c4         = 1.09778965f;
    const float c5         = 0.755728483f;

    const float clipp = shz_clampf(p, -37.92f, 38.53f);
    const int   i     = (int)shz_fmaf(clipp, SHZ_F_LOG2_10, 127.0f);
    const float n     = (float)(127 - i);

    float r = shz_fmaf(n, log10_2_hi, clipp);
    SHZ_FLOAT_BARRIER(r);
    r = shz_fmaf(n, log10_2_lo, r);

    float q = shz_fmaf(r, c5, c4);
    q = shz_fmaf(r, q, c3);
    q = shz_fmaf(r, q, c2);
    q = shz_fmaf(r, q, c1);
    q = shz_fmaf(r, q, 1.0f);

    return q * shz_exp2if_(i);
}

SHZ_FORCE_INLINE float shz_powf(float x, float p) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if(__builtin_constant_p(x) && __builtin_constant_p(p))
        return __builtin_powf(x, p);
#endif
    return shz_pow2f(p * shz_log2f(x));
}

SHZ_FORCE_INLINE float shz_powif(float x, int n) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if(__builtin_constant_p(n))
        return __builtin_powif(x, n);
#endif

#if SHZ_BACKEND == SHZ_SH4
    return shz_powif_sh4(x, n);
#else
    return shz_powif_sw(x, n);
#endif
}

SHZ_FORCE_INLINE float shz_expf(float p) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if(__builtin_constant_p(p))
        return __builtin_expf(p);
#endif
    const float ln2_hi = 0.693145752f;
    const float ln2_lo = 1.42860677e-06f;
    const float c1     = 1.00000596f;
    const float c2     = 0.499870449f;
    const float c3     = 0.167556942f;
    const float c4     = 0.0390585363f;
    const float c5     = 0.011672168f;

    const float clipp = shz_clampf(p, -87.33f, 88.72f);
    const int   i     = (int)shz_fmaf(clipp, SHZ_F_LOG2E, 127.0f);
    const float n     = (float)(127 - i);

    float r = shz_fmaf(n, ln2_hi, clipp);
    SHZ_FLOAT_BARRIER(r);
    r = shz_fmaf(n, ln2_lo, r);

    float q = shz_fmaf(r, c5, c4);
    q = shz_fmaf(r, q, c3);
    q = shz_fmaf(r, q, c2);
    q = shz_fmaf(r, q, c1);
    q = shz_fmaf(r, q, 1.0f);

    return q * shz_exp2if_(i);
}

SHZ_FORCE_INLINE float shz_expm1f(float x) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if(__builtin_constant_p(x))
        return __builtin_expm1f(x);
#endif
    if(shz_fabsf(x) < 0.1f) {
        const float x2 = x * x;
        const float p = shz_fmaf(x, shz_fmaf(x, 0.041666668f, 0.16666667f), 0.5f);
        return shz_fmaf(x2, p, x);
    }

    return shz_expf(x) - 1.0f;
}

SHZ_FORCE_INLINE float shz_log1pf(float x) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if(__builtin_constant_p(x))
        return __builtin_log1pf(x);
#endif
    float u = 1.0f + x;

    if(u == 1.0f)
        return x; // x is so small that 1 + x == 1, so ln(1 + x) == x

    // Corrects for the exact bits lost during 1.0f + x
    return shz_logf(u) * shz_divf(x, u - 1.0f);
}

SHZ_FORCE_INLINE float shz_logbf(float x) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if(__builtin_constant_p(x))
        return __builtin_logbf(x);
#endif
    uint32_t u;

    memcpy(&u, &x, 4);

    return (float)((int32_t)((u >> 23) & 0xff) - 127);
}

SHZ_FORCE_INLINE float shz_ldexpf(float x, float exp) SHZ_NOEXCEPT {
    return x * shz_exp2if_((int)shz_clampf(exp, -126.0f, 127.0f) + 127);
}

SHZ_FORCE_INLINE float shz_scalbnf(float x, float exp) SHZ_NOEXCEPT {
#if FLT_RADIX == 2
    return shz_ldexpf(x, exp);
#else
    return x * shz_powf(FLT_RADIX, exp);
#endif
}

SHZ_FORCE_INLINE float shz_erff(float x) SHZ_NOEXCEPT {
#ifdef SHZ_GNUC
    if(__builtin_constant_p(x))
        return __builtin_erff(x);
#endif
    const float a1 = 0.0705230784f;
    const float a2 = 0.0422820123f;
    const float a3 = 0.0092705272f;
    const float a4 = 0.0001520143f;
    const float a5 = 0.0002765672f;
    const float a6 = 0.0000430638f;

    const float ax = shz_fabsf(x);

    float p = shz_fmaf(ax, a6, a5);
    p = shz_fmaf(ax, p, a4);
    p = shz_fmaf(ax, p, a3);
    p = shz_fmaf(ax, p, a2);
    p = shz_fmaf(ax, p, a1);
    p = shz_fmaf(ax, p, 1.0f);

    p *= p;
    p *= p;
    p *= p;
    p *= p;
    p *= p;

    return shz_copysignf(1.0f - shz_inv_sqrtf_fsrra(p), x);
}

SHZ_FORCE_INLINE float shz_randf(int* seed) SHZ_NOEXCEPT {
    uint32_t u;
    float    f;

    *seed = 0x00269ec3 + (*seed) * 0x000343fd;
    u = ((((uint32_t) * seed) >> 9) | 0x3f800000);
    memcpy(&f, &u, 4);

    return f - 1.0f;
}

SHZ_FORCE_INLINE float shz_randf_range(int* seed, float min, float max) SHZ_NOEXCEPT {
    return shz_fmaf(shz_randf(seed), max - min, min);
}

SHZ_FORCE_INLINE float shz_fractf(float x) SHZ_NOEXCEPT {
    return x - shz_floorf(x);
}

SHZ_FORCE_INLINE float shz_signf(float x) SHZ_NOEXCEPT {
    if(x > 0.0f)
        return 1.0f;
    else if(x < 0.0f)
        return -1.0f;
    else
        return 0.0f;
}

SHZ_FORCE_INLINE float shz_saturatef(float x) SHZ_NOEXCEPT {
    return shz_clampf(x, 0.0f, 1.0f);
}

SHZ_FORCE_INLINE float shz_stepf(float x, float edge) SHZ_NOEXCEPT {
    return (x < edge) ? 0.0f : 1.0f;
}

SHZ_FORCE_INLINE float shz_smoothstepf(float x, float edge0, float edge1) SHZ_NOEXCEPT {
    if(x >= edge1)
        return 1.0f;
    else if(x <= edge0)
        return 0.0f;

    float diff     = edge1 - edge0;
    float inv_diff = shz_inv_sqrtf_fsrra(diff);
    float t        = (x - edge0) * inv_diff;

    t *= inv_diff;

    return t * t * shz_fmaf(t, -2.0f, 3.0f);
}

SHZ_FORCE_INLINE float shz_smoothstepf_safe(float x, float edge0, float edge1) SHZ_NOEXCEPT {
    if(edge0 == edge1)
        return shz_stepf(x, edge0);

    float t = shz_divf((x - edge0), (edge1 - edge0));
          t = shz_clampf(t, 0.0f, 1.0f);

    return t * t * shz_fmaf(t, -2.0f, 3.0f);
}

SHZ_NO_FAST_MATH SHZ_FORCE_INLINE int shz_isnanf(float x) SHZ_NOEXCEPT {
    return x != x;
}

SHZ_NO_FAST_MATH SHZ_FORCE_INLINE int shz_isfinitef(float x) SHZ_NOEXCEPT {
    return (x - x) == 0.0f;
}

SHZ_NO_FAST_MATH SHZ_FORCE_INLINE int shz_isinff(float x) SHZ_NOEXCEPT {
    return (x == x) && ((x - x) != 0.0f);
}

SHZ_NO_FAST_MATH SHZ_FORCE_INLINE int shz_isnormalf(float x) SHZ_NOEXCEPT {
    return shz_isfinitef(x) && shz_fabsf(x) >= FLT_MIN;
}

SHZ_NO_FAST_MATH SHZ_FORCE_INLINE int shz_issubnormalf(float x) SHZ_NOEXCEPT {
    return x != 0.0f && shz_fabsf(x) < FLT_MIN;
}

SHZ_FORCE_INLINE int shz_iszerof(float x) SHZ_NOEXCEPT {
    return x == 0.0f;
}

SHZ_FORCE_INLINE int shz_signbitf(float x) SHZ_NOEXCEPT {
    uint32_t u;

    memcpy(&u, &x, 4);

    return u >> 31;
}

SHZ_NO_FAST_MATH SHZ_FORCE_INLINE int shz_fpclassifyf(float x) SHZ_NOEXCEPT {
    if(SHZ_LIKELY(shz_isnormalf(x)))
        return FP_NORMAL;

    if(shz_iszerof(x))
        return FP_ZERO;

    if(shz_isnanf(x))
        return FP_NAN;

    if(!shz_isfinitef(x))
        return FP_INFINITE;

    return FP_SUBNORMAL;
}


//! \endcond
