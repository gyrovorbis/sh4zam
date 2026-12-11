//! \cond INTERNAL
/*! \file
 *  \brief Vector types and operations.
 *  \ingroup vector
 *
 *  This file provides the back-end inlined bridge implementation
 *  of the vector API routines, handling any constant expression
 *  evaluation, before forwarding the function calls on to the
 *  respective back-ends to perform the operation.
 *
 *  \todo
 *      - shz_vec_rotate(): for one-off rotations
 *
 *  \author 2025, 2026 Falco Girgis
 *  \author 2025 Paul Cercueil
 *
 *  \copyright MIT License
 *
 *  \important Do not copy this file or its routines into other projects. Use the
 *             KOS-ports build or add SH4ZAM as a git submodule. See AGENTS.md.
 */

#if SHZ_BACKEND == SHZ_SH4
#   include "sh4/shz_vector_sh4.inl.h"
#elif SHZ_BACKEND == SHZ_SPU
#   include "spu/shz_vector_spu.inl.h"
#   include "sw/shz_vector_sw.inl.h"
#else
#   include "sw/shz_vector_sw.inl.h"
#endif

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_init(float x, float y) SHZ_NOEXCEPT {
    return SHZ_INIT(shz_vec2_t, { { x, y } });
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_init(float x, float y, float z) SHZ_NOEXCEPT {
    return SHZ_INIT(shz_vec3_t, { { x, y, z } });
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_init(float x, float y, float z, float w) SHZ_NOEXCEPT {
    return SHZ_INIT(shz_vec4_t, { { x, y, z, w } });
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_fill(float v) SHZ_NOEXCEPT {
    return shz_vec2_init(v, v);
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_fill(float v) SHZ_NOEXCEPT {
    return shz_vec2_vec3(shz_vec2_fill(v), v);
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_fill(float v) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SPU
    return shz_vec4_fill_spu(v);
#else
    return shz_vec3_vec4(shz_vec3_fill(v), v);
#endif
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_swizzle(shz_vec2_t vec, unsigned x_idx, unsigned y_idx) SHZ_NOEXCEPT {
   return shz_vec2_init(vec.e[x_idx], vec.e[y_idx]);
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_swizzle(shz_vec3_t vec, unsigned x_idx, unsigned y_idx, unsigned z_idx) SHZ_NOEXCEPT {
   return shz_vec3_init(vec.e[x_idx], vec.e[y_idx], vec.e[z_idx]);
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_swizzle(shz_vec4_t vec, unsigned x_idx, unsigned y_idx, unsigned z_idx, unsigned w_idx) SHZ_NOEXCEPT {
   return shz_vec4_init(vec.e[x_idx], vec.e[y_idx], vec.e[z_idx], vec.e[w_idx]);
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec2_vec3(shz_vec2_t vec, float z) SHZ_NOEXCEPT {
    return SHZ_INIT(shz_vec3_t, { { vec.x, vec.y, z } });
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec2_vec4(shz_vec2_t vec, float z, float w) SHZ_NOEXCEPT {
    return shz_vec3_vec4(shz_vec2_vec3(vec, z), w);
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec3_vec4(shz_vec3_t vec, float w) SHZ_NOEXCEPT {
    return SHZ_INIT(shz_vec4_t, { { vec.x, vec.y, vec.z, w } });
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_add(shz_vec2_t vec1, shz_vec2_t vec2) SHZ_NOEXCEPT {
    return shz_vec2_init(vec1.x + vec2.x, vec1.y + vec2.y);
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_add(shz_vec3_t vec1, shz_vec3_t vec2) SHZ_NOEXCEPT {
    return shz_vec2_vec3(shz_vec2_add(vec1.xy, vec2.xy), vec1.z + vec2.z);
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_add(shz_vec4_t vec1, shz_vec4_t vec2) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SPU
    return shz_vec4_add_spu(vec1, vec2);
#else
    return shz_vec3_vec4(shz_vec3_add(vec1.xyz, vec2.xyz), vec1.w + vec2.w);
#endif
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_sub(shz_vec2_t vec1, shz_vec2_t vec2) SHZ_NOEXCEPT {
    return shz_vec2_init(vec1.x - vec2.x, vec1.y - vec2.y);
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_sub(shz_vec3_t vec1, shz_vec3_t vec2) SHZ_NOEXCEPT {
    return shz_vec2_vec3(shz_vec2_sub(vec1.xy, vec2.xy), vec1.z - vec2.z);
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_sub(shz_vec4_t vec1, shz_vec4_t vec2) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SPU
    return shz_vec4_sub_spu(vec1, vec2);
#else
    return shz_vec3_vec4(shz_vec3_sub(vec1.xyz, vec2.xyz), vec1.w - vec2.w);
#endif
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_mul(shz_vec2_t vec1, shz_vec2_t vec2) SHZ_NOEXCEPT {
    return shz_vec2_init(vec1.x * vec2.x, vec1.y * vec2.y);
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_mul(shz_vec3_t vec1, shz_vec3_t vec2) SHZ_NOEXCEPT {
    return shz_vec2_vec3(shz_vec2_mul(vec1.xy, vec2.xy), vec1.z * vec2.z);
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_mul(shz_vec4_t vec1, shz_vec4_t vec2) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SPU
    return shz_vec4_mul_spu(vec1, vec2);
#else
    return shz_vec3_vec4(shz_vec3_mul(vec1.xyz, vec2.xyz), vec1.w * vec2.w);
#endif
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_div(shz_vec2_t vec1, shz_vec2_t vec2) SHZ_NOEXCEPT {
    return shz_vec2_init(vec1.x / vec2.x, shz_divf(vec1.y, vec2.y));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_div(shz_vec3_t vec1, shz_vec3_t vec2) SHZ_NOEXCEPT {
    shz_vec3_t out;

    out.x = vec1.x / vec2.x;
    SHZ_INSTR_BARRIER();
    out.y = shz_divf(vec1.y, vec2.y);
    SHZ_INSTR_BARRIER();
    out.z = vec1.z / vec2.z;

    return out;
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_div(shz_vec4_t vec1, shz_vec4_t vec2) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SPU
    return shz_vec4_div_spu(vec1, vec2);
#else
    shz_vec4_t out;

    out.x = vec1.x / vec2.x;
    SHZ_INSTR_BARRIER();
    out.y = shz_divf(vec1.y, vec2.y);
    SHZ_INSTR_BARRIER();
    out.z = vec1.z / vec2.z;
    SHZ_INSTR_BARRIER();
    out.w = shz_divf(vec1.w, vec2.w);

    return out;
#endif
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_div_fsrra(shz_vec2_t vec1, shz_vec2_t vec2) SHZ_NOEXCEPT {
    return shz_vec2_init(vec1.x / vec2.x, shz_divf_fsrra(vec1.y, vec2.y));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_div_fsrra(shz_vec3_t vec1, shz_vec3_t vec2) SHZ_NOEXCEPT {
    return shz_vec2_vec3(shz_vec2_div_fsrra(vec1.xy, vec2.xy), shz_divf_fsrra(vec1.z, vec2.z));
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_div_fsrra(shz_vec4_t vec1, shz_vec4_t vec2) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SPU
    return shz_vec4_div_spu(vec1, vec2);
#else
    return shz_vec4_init(vec1.x / vec2.x, shz_divf_fsrra(vec1.y, vec2.y),
                         vec1.z / vec2.z, shz_divf_fsrra(vec1.w, vec2.w));
#endif
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_divf(shz_vec2_t num, float denom) SHZ_NOEXCEPT {
    return shz_vec2_scale(num, 1.0f / denom);
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_divf(shz_vec3_t num, float denom) SHZ_NOEXCEPT {
    return shz_vec3_scale(num, 1.0f / denom);
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_divf(shz_vec4_t num, float denom) SHZ_NOEXCEPT {
    return shz_vec4_scale(num, 1.0f / denom);
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_divf_fsrra(shz_vec2_t num, float denom) SHZ_NOEXCEPT {
    return shz_vec2_init(num.x / denom, shz_divf_fsrra(num.y, denom));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_divf_fsrra(shz_vec3_t num, float denom) SHZ_NOEXCEPT {
    const float inv_fdiv  = 1.0f / denom;
    const float inv_fsrra = shz_invf_fsrra(denom);

    return shz_vec3_init(num.x * inv_fdiv, num.y * inv_fsrra, num.z * inv_fdiv);
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_divf_fsrra(shz_vec4_t num, float denom) SHZ_NOEXCEPT {
    const float inv_fdiv  = 1.0f / denom;
    const float inv_fsrra = shz_invf_fsrra(denom);

    return shz_vec4_init(num.x * inv_fdiv, num.y * inv_fsrra,
                         num.z * inv_fdiv, num.w * inv_fsrra);
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_scale(shz_vec2_t vec, float factor) SHZ_NOEXCEPT {
    return shz_vec2_init(vec.x * factor, vec.y * factor);
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_scale(shz_vec3_t vec, float factor) SHZ_NOEXCEPT {
    return shz_vec2_vec3(shz_vec2_scale(vec.xy, factor), vec.z * factor);
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_scale(shz_vec4_t vec, float factor) SHZ_NOEXCEPT {
    // SPUs don't like non quadwords
#if SHZ_BACKEND == SHZ_SPU
    return shz_vec4_mul(vec, shz_vec4_fill(factor));
#else
    return shz_vec3_vec4(shz_vec3_scale(vec.xyz, factor), vec.w * factor);
#endif
}

SHZ_FORCE_INLINE float shz_vec2_magnitude_sqr(shz_vec2_t vec) SHZ_NOEXCEPT {
    return vec.x * vec.x + vec.y * vec.y;
}

SHZ_FORCE_INLINE float shz_vec3_magnitude_sqr(shz_vec3_t vec) SHZ_NOEXCEPT {
    return shz_mag_sqr3f(vec.x, vec.y, vec.z);
}

SHZ_FORCE_INLINE float shz_vec4_magnitude_sqr(shz_vec4_t vec) SHZ_NOEXCEPT {
#if defined(SHZ_CPROC) && defined(__IE64_FPVEC__)
    /* FIPR of the vector with itself sums the squares in order, as shz_mag_sqr4f does. */
    return __builtin_ie64_fipr(vec.e, vec.e);
#else
    return shz_mag_sqr4f(vec.x, vec.y, vec.z, vec.w);
#endif
}

SHZ_FORCE_INLINE float shz_vec2_magnitude(shz_vec2_t vec) SHZ_NOEXCEPT {
    return shz_sqrtf(shz_vec2_magnitude_sqr(vec));
}

SHZ_FORCE_INLINE float shz_vec3_magnitude(shz_vec3_t vec) SHZ_NOEXCEPT {
    return shz_sqrtf(shz_vec3_magnitude_sqr(vec));
}

SHZ_FORCE_INLINE float shz_vec4_magnitude(shz_vec4_t vec) SHZ_NOEXCEPT {
    return shz_sqrtf(shz_vec4_magnitude_sqr(vec));
}

SHZ_FORCE_INLINE float shz_vec2_magnitude_fsrra(shz_vec2_t vec) SHZ_NOEXCEPT {
    return shz_sqrtf_fsrra(shz_vec2_magnitude_sqr(vec));
}

SHZ_FORCE_INLINE float shz_vec3_magnitude_fsrra(shz_vec3_t vec) SHZ_NOEXCEPT {
    return shz_sqrtf_fsrra(shz_vec3_magnitude_sqr(vec));
}

SHZ_FORCE_INLINE float shz_vec4_magnitude_fsrra(shz_vec4_t vec) SHZ_NOEXCEPT {
    return shz_sqrtf_fsrra(shz_vec4_magnitude_sqr(vec));
}

SHZ_FORCE_INLINE float shz_vec2_magnitude_inv(shz_vec2_t vec) SHZ_NOEXCEPT {
    return shz_inv_sqrtf(shz_vec2_magnitude_sqr(vec));
}

SHZ_FORCE_INLINE float shz_vec3_magnitude_inv(shz_vec3_t vec) SHZ_NOEXCEPT {
    return shz_inv_sqrtf(shz_vec3_magnitude_sqr(vec));
}

SHZ_FORCE_INLINE float shz_vec4_magnitude_inv(shz_vec4_t vec) SHZ_NOEXCEPT {
    return shz_inv_sqrtf(shz_vec4_magnitude_sqr(vec));
}

SHZ_FORCE_INLINE float shz_vec2_magnitude_inv_fsrra(shz_vec2_t vec) SHZ_NOEXCEPT {
    return shz_inv_sqrtf_fsrra(shz_vec2_magnitude_sqr(vec));
}

SHZ_FORCE_INLINE float shz_vec3_magnitude_inv_fsrra(shz_vec3_t vec) SHZ_NOEXCEPT {
    return shz_inv_sqrtf_fsrra(shz_vec3_magnitude_sqr(vec));
}

SHZ_FORCE_INLINE float shz_vec4_magnitude_inv_fsrra(shz_vec4_t vec) SHZ_NOEXCEPT {
    return shz_inv_sqrtf_fsrra(shz_vec4_magnitude_sqr(vec));
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_normalize(shz_vec2_t vec) SHZ_NOEXCEPT {
    return shz_vec2_scale(vec, shz_vec2_magnitude_inv_fsrra(vec));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_normalize(shz_vec3_t vec) SHZ_NOEXCEPT {
    return shz_vec3_scale(vec, shz_vec3_magnitude_inv_fsrra(vec));
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_normalize(shz_vec4_t vec) SHZ_NOEXCEPT {
    return shz_vec4_scale(vec, shz_vec4_magnitude_inv_fsrra(vec));
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_normalize_or(shz_vec2_t vec, shz_vec2_t alt) SHZ_NOEXCEPT {
    const float      sqr_mag = shz_vec2_magnitude_sqr(vec);
    const shz_vec2_t unit    = shz_vec2_scale(vec, shz_inv_sqrtf_fsrra(sqr_mag));

    return SHZ_UNLIKELY(sqr_mag == 0.0f)? alt : unit;
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_normalize_or(shz_vec3_t vec, shz_vec3_t alt) SHZ_NOEXCEPT {
    const float sqr_mag = shz_vec3_magnitude_sqr(vec);

    return (sqr_mag == 0.0f)?
        alt : shz_vec3_scale(vec, shz_inv_sqrtf_fsrra(sqr_mag));
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_normalize_or(shz_vec4_t vec, shz_vec4_t alt) SHZ_NOEXCEPT {
    const float sqr_mag = shz_vec4_magnitude_sqr(vec);

    return (sqr_mag == 0.0f)?
        alt : shz_vec4_scale(vec, shz_inv_sqrtf_fsrra(sqr_mag));
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_normalize_safe(shz_vec2_t vec) SHZ_NOEXCEPT {
    return shz_vec2_normalize_or(vec, shz_vec2_fill(0.0f));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_normalize_safe(shz_vec3_t vec) SHZ_NOEXCEPT {
    return shz_vec3_normalize_or(vec, shz_vec3_fill(0.0f));
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_normalize_safe(shz_vec4_t vec) SHZ_NOEXCEPT {
    return shz_vec4_normalize_or(vec, shz_vec4_fill(0.0f));
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_abs(shz_vec2_t vec) SHZ_NOEXCEPT {
    return shz_vec2_init(shz_fabsf(vec.x), shz_fabsf(vec.y));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_abs(shz_vec3_t vec) SHZ_NOEXCEPT {
    return shz_vec2_vec3(shz_vec2_abs(vec.xy), shz_fabsf(vec.z));
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_abs(shz_vec4_t vec) SHZ_NOEXCEPT {
    return shz_vec3_vec4(shz_vec3_abs(vec.xyz), shz_fabsf(vec.w));
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_neg(shz_vec2_t vec) SHZ_NOEXCEPT {
    return shz_vec2_init(-vec.x, -vec.y);
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_neg(shz_vec3_t vec) SHZ_NOEXCEPT {
    return shz_vec2_vec3(shz_vec2_neg(vec.xy), -vec.z);
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_neg(shz_vec4_t vec) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SPU
    return shz_vec4_mul(vec, shz_vec4_fill(-1.0f));
#else
    return shz_vec3_vec4(shz_vec3_neg(vec.xyz), -vec.w);
#endif
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_inv(shz_vec2_t vec) SHZ_NOEXCEPT {
    return shz_vec2_init(1.0f / vec.x, 1.0f / vec.y);
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_inv(shz_vec3_t vec) SHZ_NOEXCEPT {
    return shz_vec3_init(1.0f / vec.x, 1.0f / vec.y, 1.0f / vec.z);
}   

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_inv(shz_vec4_t vec) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SPU
    return shz_vec4_div(shz_vec4_fill(1.0f), vec);
#else
    return shz_vec4_init(1.0f / vec.x, 1.0f / vec.y, 1.0f / vec.z, 1.0f / vec.w);
#endif
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_inv_fsrra(shz_vec2_t vec) SHZ_NOEXCEPT {
    return shz_vec2_init(1.0f / vec.x, shz_invf_fsrra(vec.y));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_inv_fsrra(shz_vec3_t vec) SHZ_NOEXCEPT {
    return shz_vec2_vec3(shz_vec2_inv_fsrra(vec.xy), shz_invf_fsrra(vec.z));
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_inv_fsrra(shz_vec4_t vec) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SPU
    return shz_vec4_div(shz_vec4_fill(1.0f), vec);
#else
    return shz_vec3_vec4(shz_vec3_inv_fsrra(vec.xyz), shz_invf_fsrra(vec.w));
#endif
}

SHZ_FORCE_INLINE float shz_vec2_max(shz_vec2_t vec) SHZ_NOEXCEPT {
    return shz_fmaxf(vec.x, vec.y);
}

SHZ_FORCE_INLINE float shz_vec3_max(shz_vec3_t vec) SHZ_NOEXCEPT {
    return shz_fmaxf(shz_vec2_max(vec.xy), vec.z);
}

SHZ_FORCE_INLINE float shz_vec4_max(shz_vec4_t vec) SHZ_NOEXCEPT {
    return shz_fmaxf(shz_vec3_max(vec.xyz), vec.w);
}

SHZ_FORCE_INLINE float shz_vec2_min(shz_vec2_t vec) SHZ_NOEXCEPT {
    return shz_fminf(vec.x, vec.y);
}

SHZ_FORCE_INLINE float shz_vec3_min(shz_vec3_t vec) SHZ_NOEXCEPT {
    return shz_fminf(shz_vec2_min(vec.xy), vec.z);
}

SHZ_FORCE_INLINE float shz_vec4_min(shz_vec4_t vec) SHZ_NOEXCEPT {
    return shz_fminf(shz_vec3_min(vec.xyz), vec.w);
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_clamp(shz_vec2_t vec, float min, float max) SHZ_NOEXCEPT {
    return shz_vec2_init(shz_clampf(vec.x, min, max), shz_clampf(vec.y, min, max));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_clamp(shz_vec3_t vec, float min, float max) SHZ_NOEXCEPT {
    return shz_vec2_vec3(shz_vec2_clamp(vec.xy, min, max), shz_clampf(vec.z, min, max));
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_clamp(shz_vec4_t vec, float min, float max) SHZ_NOEXCEPT {
    return shz_vec3_vec4(shz_vec3_clamp(vec.xyz, min, max), shz_clampf(vec.w, min, max));
}

SHZ_FORCE_INLINE bool shz_vec2_equal(shz_vec2_t a, shz_vec2_t b) SHZ_NOEXCEPT {
    return shz_equalf(a.x, b.x) && shz_equalf(a.y, b.y);
}

SHZ_FORCE_INLINE bool shz_vec3_equal(shz_vec3_t a, shz_vec3_t b) SHZ_NOEXCEPT {
    return shz_vec2_equal(a.xy, b.xy) && shz_equalf(a.z, b.z);
}

SHZ_FORCE_INLINE bool shz_vec4_equal(shz_vec4_t a, shz_vec4_t b) SHZ_NOEXCEPT {
    return shz_vec3_equal(a.xyz, b.xyz) && shz_equalf(a.w, b.w);
}

SHZ_FORCE_INLINE float shz_vec2_dot(shz_vec2_t vec1, shz_vec2_t vec2) SHZ_NOEXCEPT {
    return vec1.x * vec2.x + vec1.y * vec2.y;
}

SHZ_FORCE_INLINE float shz_vec3_dot(shz_vec3_t vec1, shz_vec3_t vec2) SHZ_NOEXCEPT {
    return shz_dot6f(vec1.x, vec1.y, vec1.z,
                     vec2.x, vec2.y, vec2.z);
}

SHZ_FORCE_INLINE float shz_vec4_dot(shz_vec4_t vec1, shz_vec4_t vec2) SHZ_NOEXCEPT {
#if defined(SHZ_CPROC) && defined(__IE64_FPVEC__)
    /* FIPR sums x, y, z, w in order, as shz_dot8f does. */
    return __builtin_ie64_fipr(vec1.e, vec2.e);
#else
    return shz_dot8f(vec1.x, vec1.y, vec1.z, vec1.w,
                     vec2.x, vec2.y, vec2.z, vec2.w);
#endif
}

SHZ_FORCE_INLINE float shz_vec2_distance(shz_vec2_t vec1, shz_vec2_t vec2) SHZ_NOEXCEPT {
    return shz_sqrtf(shz_vec2_magnitude_sqr(shz_vec2_sub(vec1, vec2)));
}

SHZ_FORCE_INLINE float shz_vec3_distance(shz_vec3_t vec1, shz_vec3_t vec2) SHZ_NOEXCEPT {
    return shz_sqrtf(shz_vec3_magnitude_sqr(shz_vec3_sub(vec1, vec2)));
}

SHZ_FORCE_INLINE float shz_vec4_distance(shz_vec4_t vec1, shz_vec4_t vec2) SHZ_NOEXCEPT {
    return shz_sqrtf(shz_vec4_magnitude_sqr(shz_vec4_sub(vec1, vec2)));
}

SHZ_FORCE_INLINE float shz_vec2_distance_sqr(shz_vec2_t vec1, shz_vec2_t vec2) SHZ_NOEXCEPT {
    return shz_vec2_magnitude_sqr(shz_vec2_sub(vec1, vec2));
}

SHZ_FORCE_INLINE float shz_vec3_distance_sqr(shz_vec3_t vec1, shz_vec3_t vec2) SHZ_NOEXCEPT {
    return shz_vec3_magnitude_sqr(shz_vec3_sub(vec1, vec2));
}

SHZ_FORCE_INLINE float shz_vec4_distance_sqr(shz_vec4_t vec1, shz_vec4_t vec2) SHZ_NOEXCEPT {
    return shz_vec4_magnitude_sqr(shz_vec4_sub(vec1, vec2));
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_lerp(shz_vec2_t a, shz_vec2_t b, float t) SHZ_NOEXCEPT {
    return shz_vec2_init(shz_lerpf(a.x, b.x, t), shz_lerpf(a.y, b.y, t));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_lerp(shz_vec3_t a, shz_vec3_t b, float t) SHZ_NOEXCEPT {
    return shz_vec2_vec3(shz_vec2_lerp(a.xy, b.xy, t), shz_lerpf(a.z, b.z, t));
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_lerp(shz_vec4_t a, shz_vec4_t b, float t) SHZ_NOEXCEPT {
    return shz_vec3_vec4(shz_vec3_lerp(a.xyz, b.xyz, t), shz_lerpf(a.w, b.w, t));
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_reflect(shz_vec2_t incidence, shz_vec2_t normal) SHZ_NOEXCEPT {
    return shz_vec2_add(incidence, shz_vec2_scale(normal, shz_vec2_dot(normal, shz_vec2_scale(incidence, -2.0f))));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_reflect(shz_vec3_t incidence, shz_vec3_t normal) SHZ_NOEXCEPT {
    return shz_vec3_add(incidence, shz_vec3_scale(normal, shz_vec3_dot(normal, shz_vec3_scale(incidence, -2.0f))));
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_reflect(shz_vec4_t incidence, shz_vec4_t normal) SHZ_NOEXCEPT {
    return shz_vec4_add(incidence, shz_vec4_scale(normal, shz_vec4_dot(normal, shz_vec4_scale(incidence, -2.0f))));
}

SHZ_FORCE_INLINE float shz_vec2_cross(shz_vec2_t vec1, shz_vec2_t vec2) SHZ_NOEXCEPT {
    return vec1.x * vec2.y - vec1.y * vec2.x;
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_cross(shz_vec3_t vec1, shz_vec3_t vec2) SHZ_NOEXCEPT {
    return shz_vec3_init(vec1.y * vec2.z - vec1.z * vec2.y,
                         vec1.z * vec2.x - vec1.x * vec2.z,
                         vec1.x * vec2.y - vec1.y * vec2.x);
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_project(shz_vec2_t vec, shz_vec2_t onto) SHZ_NOEXCEPT {
    return shz_vec2_scale(onto, shz_divf_fsrra(shz_vec2_dot(vec, onto), shz_vec2_magnitude_sqr(onto)));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_project(shz_vec3_t vec, shz_vec3_t onto) SHZ_NOEXCEPT {
    return shz_vec3_scale(onto, shz_divf_fsrra(shz_vec3_dot(vec, onto), shz_vec3_magnitude_sqr(onto)));
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_project(shz_vec4_t vec, shz_vec4_t onto) SHZ_NOEXCEPT {
    return shz_vec4_scale(onto, shz_divf_fsrra(shz_vec4_dot(vec, onto), shz_vec4_magnitude_sqr(onto)));
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_project_safe(shz_vec2_t vec, shz_vec2_t onto) SHZ_NOEXCEPT {
    float scale = shz_vec2_magnitude_sqr(onto);

    if(scale == 0.0f)
        return shz_vec2_fill(0.0f);
    else
        return shz_vec2_scale(onto, shz_vec2_dot(vec, onto) * shz_invf_fsrra(scale));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_project_safe(shz_vec3_t vec, shz_vec3_t onto) SHZ_NOEXCEPT {
    float scale = shz_vec3_magnitude_sqr(onto);

    if(scale == 0.0f)
        return shz_vec3_fill(0.0f);
    else
        return shz_vec3_scale(onto, shz_vec3_dot(vec, onto) * shz_invf_fsrra(scale));
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_project_safe(shz_vec4_t vec, shz_vec4_t onto) SHZ_NOEXCEPT  {
    float scale = shz_vec4_magnitude_sqr(onto);

    if(scale == 0.0f)
        return shz_vec4_fill(0.0f);
    else
        return shz_vec4_scale(onto, shz_vec4_dot(vec, onto) * shz_invf_fsrra(scale));
}

SHZ_FORCE_INLINE float shz_vec2_angle_between(shz_vec2_t vec1, shz_vec2_t vec2) SHZ_NOEXCEPT {
    return shz_atan2f(shz_vec2_cross(vec1, vec2), shz_vec2_dot(vec1, vec2));
}

SHZ_FORCE_INLINE float shz_vec3_angle_between(shz_vec3_t vec1, shz_vec3_t vec2) SHZ_NOEXCEPT {
    return shz_atan2f(shz_vec3_magnitude(shz_vec3_cross(vec1, vec2)), shz_vec3_dot(vec1, vec2));
}

SHZ_FORCE_INLINE float shz_vec2_angle(shz_vec2_t vec) SHZ_NOEXCEPT {
    return shz_atan2f(vec.y, vec.x);
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_angles(shz_vec3_t vec) SHZ_NOEXCEPT {
    return shz_vec3_init(shz_atan2f(shz_vec2_magnitude(shz_vec2_init(vec.y, vec.z)), vec.x),
                         shz_atan2f(shz_vec2_magnitude(shz_vec2_init(vec.z, vec.x)), vec.y),
                         shz_atan2f(shz_vec2_magnitude(shz_vec2_init(vec.x, vec.y)), vec.z));
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_from_sincos(shz_sincos_t sincos) SHZ_NOEXCEPT {
    return shz_vec2_init(sincos.cos, sincos.sin);
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_from_sincos(shz_sincos_t azimuth, shz_sincos_t elevation) SHZ_NOEXCEPT {
    return shz_vec3_init(azimuth.cos * elevation.cos, azimuth.sin * elevation.cos, elevation.sin);
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_from_angle(float radians) SHZ_NOEXCEPT {
    shz_sincos_t sc = shz_sincosf(radians);
    return shz_vec2_init(sc.cos, sc.sin);
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_from_angles(float azimuth, float elevation) SHZ_NOEXCEPT {
    return shz_vec3_from_sincos(shz_sincosf(azimuth), shz_sincosf(elevation));
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_from_angle_deg(float degrees) SHZ_NOEXCEPT {
    shz_sincos_t sc = shz_sincosf_deg(degrees);
    return shz_vec2_init(sc.cos, sc.sin);
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_from_angles_deg(float azimuth, float elevation) SHZ_NOEXCEPT {
    return shz_vec3_from_sincos(shz_sincosf_deg(azimuth), shz_sincosf_deg(elevation));
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_rotate_(shz_vec2_t vec, shz_sincos_t sc) SHZ_NOEXCEPT {
    return shz_vec2_init(vec.x * sc.cos - vec.y * sc.sin,
                         vec.x * sc.sin + vec.y * sc.cos);
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_rotate_x_(shz_vec3_t vec, shz_sincos_t sc) SHZ_NOEXCEPT {
    return shz_vec3_init(vec.x,
                         vec.y * sc.cos - vec.z * sc.sin,
                         vec.y * sc.sin + vec.z * sc.cos);
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_rotate_y_(shz_vec3_t vec, shz_sincos_t sc) SHZ_NOEXCEPT {
    return shz_vec3_init(vec.x * sc.cos + vec.z * sc.sin,
                         vec.y,
                         vec.z * sc.cos - vec.x * sc.sin);
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_rotate_z_(shz_vec3_t vec, shz_sincos_t sc) SHZ_NOEXCEPT {
    return shz_vec3_init(vec.x * sc.cos - vec.y * sc.sin,
                         vec.x * sc.sin + vec.y * sc.cos,
                         vec.z);
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_rotate(shz_vec2_t vec, float radians) SHZ_NOEXCEPT {
    return shz_vec2_rotate_(vec, shz_sincosf(radians));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_rotate_x(shz_vec3_t vec, float radians) SHZ_NOEXCEPT {
    return shz_vec3_rotate_x_(vec, shz_sincosf(radians));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_rotate_y(shz_vec3_t vec, float radians) SHZ_NOEXCEPT {
    return shz_vec3_rotate_y_(vec, shz_sincosf(radians));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_rotate_z(shz_vec3_t vec, float radians) SHZ_NOEXCEPT {
    return shz_vec3_rotate_z_(vec, shz_sincosf(radians));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_rotate_xyz(shz_vec3_t vec, float xRadians, float yRadians, float zRadians) SHZ_NOEXCEPT {
    return shz_vec3_rotate_x(shz_vec3_rotate_y(shz_vec3_rotate_z(vec, zRadians), yRadians), xRadians);
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_rotate_zyx(shz_vec3_t vec, float zRadians, float yRadians, float xRadians) SHZ_NOEXCEPT {
    return shz_vec3_rotate_z(shz_vec3_rotate_y(shz_vec3_rotate_x(vec, xRadians), yRadians), zRadians);
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_rotate_zxy(shz_vec3_t vec, float zRadians, float xRadians, float yRadians) SHZ_NOEXCEPT {
    return shz_vec3_rotate_z(shz_vec3_rotate_x(shz_vec3_rotate_y(vec, yRadians), xRadians), zRadians);
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_rotate_yxz(shz_vec3_t vec, float yRadians, float xRadians, float zRadians) SHZ_NOEXCEPT {
    return shz_vec3_rotate_y(shz_vec3_rotate_x(shz_vec3_rotate_z(vec, zRadians), xRadians), yRadians);
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_rotate_yzx(shz_vec3_t vec, float yRadians, float zRadians, float xRadians) SHZ_NOEXCEPT {
    return shz_vec3_rotate_y(shz_vec3_rotate_z(shz_vec3_rotate_x(vec, xRadians), zRadians), yRadians);
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_rotate_dir(shz_vec3_t vec, float angle, shz_vec3_t axis) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    return shz_vec3_rotate_dir_sh4(vec, shz_sincosf(angle), axis);
#else
    return shz_vec3_rotate_dir_sw(vec, shz_sincosf(angle), axis);
#endif
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_rotate(shz_vec3_t vec, float angle, shz_vec3_t axis) SHZ_NOEXCEPT {
    return shz_vec3_rotate_dir(vec, angle, shz_vec3_normalize(axis));
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_rotate_u16(shz_vec2_t vec, uint16_t radians16) SHZ_NOEXCEPT {
    return shz_vec2_rotate_(vec, shz_sincosu16(radians16));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_rotate_x_u16(shz_vec3_t vec, uint16_t radians16) SHZ_NOEXCEPT {
    return shz_vec3_rotate_x_(vec, shz_sincosu16(radians16));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_rotate_y_u16(shz_vec3_t vec, uint16_t radians16) SHZ_NOEXCEPT {
    return shz_vec3_rotate_y_(vec, shz_sincosu16(radians16));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_rotate_z_u16(shz_vec3_t vec, uint16_t radians16) SHZ_NOEXCEPT {
    return shz_vec3_rotate_z_(vec, shz_sincosu16(radians16));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_rotate_xyz_u16(shz_vec3_t vec, uint16_t xAngle, uint16_t yAngle, uint16_t zAngle) SHZ_NOEXCEPT {
    return shz_vec3_rotate_x_u16(shz_vec3_rotate_y_u16(shz_vec3_rotate_z_u16(vec, zAngle), yAngle), xAngle);
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_rotate_zyx_u16(shz_vec3_t vec, uint16_t zAngle, uint16_t yAngle, uint16_t xAngle) SHZ_NOEXCEPT {
    return shz_vec3_rotate_z_u16(shz_vec3_rotate_y_u16(shz_vec3_rotate_x_u16(vec, xAngle), yAngle), zAngle);
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_rotate_zxy_u16(shz_vec3_t vec, uint16_t zAngle, uint16_t xAngle, uint16_t yAngle) SHZ_NOEXCEPT {
    return shz_vec3_rotate_z_u16(shz_vec3_rotate_x_u16(shz_vec3_rotate_y_u16(vec, yAngle), xAngle), zAngle);
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_rotate_yxz_u16(shz_vec3_t vec, uint16_t yAngle, uint16_t xAngle, uint16_t zAngle) SHZ_NOEXCEPT {
    return shz_vec3_rotate_y_u16(shz_vec3_rotate_x_u16(shz_vec3_rotate_z_u16(vec, zAngle), xAngle), yAngle);
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_rotate_yzx_u16(shz_vec3_t vec, uint16_t yAngle, uint16_t zAngle, uint16_t xAngle) SHZ_NOEXCEPT {
    return shz_vec3_rotate_y_u16(shz_vec3_rotate_z_u16(shz_vec3_rotate_x_u16(vec, xAngle), zAngle), yAngle);
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_rotate_dir_u16(shz_vec3_t vec, uint16_t radians16, shz_vec3_t axis) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    return shz_vec3_rotate_dir_sh4(vec, shz_sincosu16(radians16), axis);
#else
    return shz_vec3_rotate_dir_sw(vec, shz_sincosu16(radians16), axis);
#endif
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_rotate_u16(shz_vec3_t vec, uint16_t radians16, shz_vec3_t axis) SHZ_NOEXCEPT {
    return shz_vec3_rotate_dir_u16(vec, radians16, shz_vec3_normalize(axis));
}

SHZ_INLINE shz_vec2_t shz_vec2_refract(shz_vec2_t incidence, shz_vec2_t normal, float eta) SHZ_NOEXCEPT {
    const float dot = shz_vec2_dot(incidence, normal);
    const float k   = 1.0f - eta * eta * (1.0f - dot * dot);

    if(k <= 0.0f)
        return (k == 0.0f)? shz_vec2_scale(incidence, eta) :
                            shz_vec2_fill(0.0f);
    else
        return shz_vec2_sub(shz_vec2_scale(incidence, eta),
                            shz_vec2_scale(normal, eta * dot + shz_sqrtf_fsrra(k)));
}

SHZ_INLINE shz_vec3_t shz_vec3_refract(shz_vec3_t incidence, shz_vec3_t normal, float eta) SHZ_NOEXCEPT {
    const float dot = shz_vec3_dot(incidence, normal);
    const float k   = 1.0f - eta * eta * (1.0f - dot * dot);

    if(k <= 0.0f)
        return (k == 0.0f)? shz_vec3_scale(incidence, eta) :
                            shz_vec3_fill(0.0f);
    else
        return shz_vec3_sub(shz_vec3_scale(incidence, eta),
                            shz_vec3_scale(normal, eta * dot + shz_sqrtf_fsrra(k)));
}

SHZ_INLINE shz_vec4_t shz_vec4_refract(shz_vec4_t incidence, shz_vec4_t normal, float eta) SHZ_NOEXCEPT {
    const float dot = shz_vec4_dot(incidence, normal);
    const float k   = 1.0f - eta * eta * (1.0f - dot * dot);

    if(k <= 0.0f)
        return (k == 0.0f)? shz_vec4_scale(incidence, eta) :
                            shz_vec4_fill(0.0f);
    else
        return shz_vec4_sub(shz_vec4_scale(incidence, eta),
                            shz_vec4_scale(normal, eta * dot + shz_sqrtf_fsrra(k)));
}

SHZ_INLINE float shz_vec3_triple(shz_vec3_t a, shz_vec3_t b, shz_vec3_t c) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    return shz_vec3_triple_sh4(a, b, c);
#else
    return shz_vec3_triple_sw(a, b, c);
#endif
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_move(shz_vec2_t vec, shz_vec2_t target, float max_distance) SHZ_NOEXCEPT {
    shz_vec2_t delta   = shz_vec2_sub(target, vec);
    float      sqrdist = shz_vec2_magnitude_sqr(delta);

    if((max_distance >= 0.0f) && (sqrdist <= max_distance * max_distance))
        return target;

    float scaled_dist = shz_inv_sqrtf(sqrdist) * max_distance;

    return shz_vec2_add(vec, shz_vec2_scale(delta, scaled_dist));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_move(shz_vec3_t vec, shz_vec3_t target, float max_distance) SHZ_NOEXCEPT {
    shz_vec3_t delta   = shz_vec3_sub(target, vec);
    float      sqrdist = shz_vec3_magnitude_sqr(delta);

    if((max_distance >= 0.0f) && (sqrdist <= max_distance * max_distance))
        return target;

    float scaled_dist = shz_inv_sqrtf(sqrdist) * max_distance;

    return shz_vec3_add(vec, shz_vec3_scale(delta, scaled_dist));
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_move(shz_vec4_t vec, shz_vec4_t target, float max_distance) SHZ_NOEXCEPT {
    shz_vec4_t delta   = shz_vec4_sub(target, vec);
    float      sqrdist = shz_vec4_magnitude_sqr(delta);

    if((max_distance >= 0.0f) && (sqrdist <= max_distance * max_distance))
        return target;

    float scaled_dist = shz_inv_sqrtf(sqrdist) * max_distance;

    return shz_vec4_add(vec, shz_vec4_scale(delta, scaled_dist));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_barycenter(shz_vec3_t p,
                                                shz_vec3_t a,
                                                shz_vec3_t b,
                                                shz_vec3_t c) SHZ_NOEXCEPT {
    shz_vec3_t r;

    shz_vec3_t v0 = shz_vec3_sub(b, a);
    shz_vec3_t v1 = shz_vec3_sub(c, a);
    shz_vec3_t v2 = shz_vec3_sub(p, a);

    float d00 = shz_vec3_magnitude_sqr(v0);
    float d01 = shz_vec3_dot(v0, v1);
    float d11 = shz_vec3_magnitude_sqr(v1);
    shz_vec2_t d2 = shz_vec3_dot2(v2, v0, v1);
    float d20 = d2.x;
    float d21 = d2.y;
    float inv_denom = shz_invf(d00 * d11 - d01 * d01);

    r.y = (d11 * d20 - d01 * d21) * inv_denom;
    r.z = (d00 * d21 - d01 * d20) * inv_denom;
    r.x = 1.0f - (r.z + r.y);

    return r;
}

SHZ_INLINE shz_vec3_t shz_vec3_perp(shz_vec3_t vec) SHZ_NOEXCEPT {
    shz_vec3_t cardinal_axis = shz_vec3_init(1.0f, 0.0f, 0.0f);
    float      min           = shz_fabsf(vec.x);
    float      maybe_min;

    if ((maybe_min = shz_fabsf(vec.y)) < min) {
        min = maybe_min;
        cardinal_axis = shz_vec3_init(0.0f, 1.0f, 0.0f);
    }

    if((maybe_min = shz_fabsf(vec.z)) < min)
        cardinal_axis = shz_vec3_init(0.0f, 0.0f, 1.0f);

    return shz_vec3_cross(vec, cardinal_axis);
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_perp(shz_vec2_t vec) SHZ_NOEXCEPT {
    return shz_vec2_init(-vec.y, vec.x);
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_perp_neg(shz_vec2_t vec) SHZ_NOEXCEPT {
    return shz_vec2_init(vec.y, -vec.x);
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_reject(shz_vec2_t v1, shz_vec2_t v2) SHZ_NOEXCEPT {
    float mag = shz_divf_fsrra(shz_vec2_dot(v1, v2), shz_vec2_magnitude_sqr(v2));

    return shz_vec2_sub(v1, shz_vec2_scale(v2, mag));
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_reject_safe(shz_vec2_t v1, shz_vec2_t v2) SHZ_NOEXCEPT {
    float v1dv2 = shz_vec2_dot(v1, v2);
    float v2dv2 = shz_vec2_magnitude_sqr(v2);

    if(SHZ_UNLIKELY(v2dv2 == 0.0f))
        return v1;

    float mag = shz_divf_fsrra(v1dv2, v2dv2);

    return shz_vec2_sub(v1, shz_vec2_scale(v2, mag));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_reject(shz_vec3_t v1, shz_vec3_t v2) SHZ_NOEXCEPT {
    float mag = shz_divf_fsrra(shz_vec3_dot(v1, v2), shz_vec3_magnitude_sqr(v2));

    return shz_vec3_sub(v1, shz_vec3_scale(v2, mag));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_reject_safe(shz_vec3_t v1, shz_vec3_t v2) SHZ_NOEXCEPT {
    float v1dv2 = shz_vec3_dot(v1, v2);
    float v2dv2 = shz_vec3_magnitude_sqr(v2);

    if(SHZ_UNLIKELY(v2dv2 == 0.0f))
        return v1;

    float mag = shz_divf_fsrra(v1dv2, v2dv2);

    return shz_vec3_sub(v1, shz_vec3_scale(v2, mag));
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_reject(shz_vec4_t v1, shz_vec4_t v2) SHZ_NOEXCEPT {
    float mag = shz_divf_fsrra(shz_vec4_dot(v1, v2), shz_vec4_magnitude_sqr(v2));

    return shz_vec4_sub(v1, shz_vec4_scale(v2, mag));
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_reject_safe(shz_vec4_t v1, shz_vec4_t v2) SHZ_NOEXCEPT {
    float v1dv2 = shz_vec4_dot(v1, v2);
    float v2dv2 = shz_vec4_magnitude_sqr(v2);

    if(SHZ_UNLIKELY(v2dv2 == 0.0f))
        return v1;

    float mag = shz_divf_fsrra(v1dv2, v2dv2);

    return shz_vec4_sub(v1, shz_vec4_scale(v2, mag));
}

SHZ_INLINE void shz_vec3_orthonormalize(shz_vec3_t   in1, shz_vec3_t   in2,
                                        shz_vec3_t* out1, shz_vec3_t* out2) SHZ_NOEXCEPT {
    shz_vec3_t tmp;

    *out1 = shz_vec3_normalize_safe(in1);
      tmp = shz_vec3_normalize_safe(shz_vec3_cross(*out1, in2));
    *out2 = shz_vec3_cross(tmp, *out1);
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_cubic_hermite(shz_vec3_t vec1, shz_vec3_t tangent1, shz_vec3_t vec2, shz_vec3_t tangent2, float t) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    return shz_vec3_cubic_hermite_sh4(vec1, tangent1, vec2, tangent2, t);
#else
    return shz_vec3_cubic_hermite_sw(vec1, tangent1, vec2, tangent2, t);
#endif
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_dot2(shz_vec2_t l, shz_vec2_t r1, shz_vec2_t r2) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    return shz_vec2_dot2_sh4(l, r1, r2);
#else
    return shz_vec2_dot2_sw(l, r1, r2);
#endif
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec2_dot3(shz_vec2_t l, shz_vec2_t r1, shz_vec2_t r2, shz_vec2_t r3) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    return shz_vec2_dot3_sh4(l, r1, r2, r3);
#else
    return shz_vec2_dot3_sw(l, r1, r2, r3);
#endif
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec3_dot2(shz_vec3_t l, shz_vec3_t r1, shz_vec3_t r2) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    return shz_vec3_dot2_sh4(l, r1, r2);
#else
    return shz_vec3_dot2_sw(l, r1, r2);
#endif
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_dot3(shz_vec3_t l, shz_vec3_t r1, shz_vec3_t r2, shz_vec3_t r3) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    return shz_vec3_dot3_sh4(l, r1, r2, r3);
#else
    return shz_vec3_dot3_sw(l, r1, r2, r3);
#endif
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec4_dot2(shz_vec4_t l, shz_vec4_t r1, shz_vec4_t r2) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    return shz_vec4_dot2_sh4(l, r1, r2);
#else
    return shz_vec4_dot2_sw(l, r1, r2);
#endif
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec4_dot3(shz_vec4_t l, shz_vec4_t r1, shz_vec4_t r2, shz_vec4_t r3) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    return shz_vec4_dot3_sh4(l, r1, r2, r3);
#else
    return shz_vec4_dot3_sw(l, r1, r2, r3);
#endif
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_stepv(shz_vec2_t vec, shz_vec2_t edge) SHZ_NOEXCEPT {
    return shz_vec2_init(shz_stepf(vec.x, edge.x),
                         shz_stepf(vec.y, edge.y));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_stepv(shz_vec3_t vec, shz_vec3_t edge) SHZ_NOEXCEPT {
    return shz_vec3_init(shz_stepf(vec.x, edge.x),
                         shz_stepf(vec.y, edge.y),
                         shz_stepf(vec.z, edge.z));
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_stepv(shz_vec4_t vec, shz_vec4_t edge) SHZ_NOEXCEPT {
    return shz_vec4_init(shz_stepf(vec.x, edge.x),
                         shz_stepf(vec.y, edge.y),
                         shz_stepf(vec.z, edge.z),
                         shz_stepf(vec.w, edge.w));
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_step(shz_vec2_t vec, float edge) SHZ_NOEXCEPT {
    return shz_vec2_init(shz_stepf(vec.x, edge),
                         shz_stepf(vec.y, edge));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_step(shz_vec3_t vec, float edge) SHZ_NOEXCEPT {
    return shz_vec3_init(shz_stepf(vec.x, edge),
                         shz_stepf(vec.y, edge),
                         shz_stepf(vec.z, edge));
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_step(shz_vec4_t vec, float edge) SHZ_NOEXCEPT {
    return shz_vec4_init(shz_stepf(vec.x, edge),
                         shz_stepf(vec.y, edge),
                         shz_stepf(vec.z, edge),
                         shz_stepf(vec.w, edge));
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_smoothstepv(shz_vec2_t vec, shz_vec2_t edge0, shz_vec2_t edge1) SHZ_NOEXCEPT {
    return shz_vec2_init(shz_smoothstepf(vec.x, edge0.x, edge1.x),
                         shz_smoothstepf(vec.y, edge0.y, edge1.y));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_smoothstepv(shz_vec3_t vec, shz_vec3_t edge0, shz_vec3_t edge1) SHZ_NOEXCEPT {
    return shz_vec3_init(shz_smoothstepf(vec.x, edge0.x, edge1.x),
                         shz_smoothstepf(vec.y, edge0.y, edge1.y),
                         shz_smoothstepf(vec.z, edge0.z, edge1.z));
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_smoothstepv(shz_vec4_t vec, shz_vec4_t edge0, shz_vec4_t edge1) SHZ_NOEXCEPT {
    return shz_vec4_init(shz_smoothstepf(vec.x, edge0.x, edge1.x),
                         shz_smoothstepf(vec.y, edge0.y, edge1.y),
                         shz_smoothstepf(vec.z, edge0.z, edge1.z),
                         shz_smoothstepf(vec.w, edge0.w, edge1.w));
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_smoothstep(shz_vec2_t vec, float edge0, float edge1) SHZ_NOEXCEPT {
    return shz_vec2_init(shz_smoothstepf(vec.x, edge0, edge1),
                         shz_smoothstepf(vec.y, edge0, edge1));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_smoothstep(shz_vec3_t vec, float edge0, float edge1) SHZ_NOEXCEPT {
    return shz_vec3_init(shz_smoothstepf(vec.x, edge0, edge1),
                         shz_smoothstepf(vec.y, edge0, edge1),
                         shz_smoothstepf(vec.z, edge0, edge1));
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_smoothstep(shz_vec4_t vec, float edge0, float edge1) SHZ_NOEXCEPT {
    return shz_vec4_init(shz_smoothstepf(vec.x, edge0, edge1),
                         shz_smoothstepf(vec.y, edge0, edge1),
                         shz_smoothstepf(vec.z, edge0, edge1),
                         shz_smoothstepf(vec.w, edge0, edge1));
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_smoothstepv_safe(shz_vec2_t vec, shz_vec2_t edge0, shz_vec2_t edge1) SHZ_NOEXCEPT {
    return shz_vec2_init(shz_smoothstepf_safe(vec.x, edge0.x, edge1.x),
                         shz_smoothstepf_safe(vec.y, edge0.y, edge1.y));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_smoothstepv_safe(shz_vec3_t vec, shz_vec3_t edge0, shz_vec3_t edge1) SHZ_NOEXCEPT {
    return shz_vec3_init(shz_smoothstepf_safe(vec.x, edge0.x, edge1.x),
                         shz_smoothstepf_safe(vec.y, edge0.y, edge1.y),
                         shz_smoothstepf_safe(vec.z, edge0.z, edge1.z));
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_smoothstepv_safe(shz_vec4_t vec, shz_vec4_t edge0, shz_vec4_t edge1) SHZ_NOEXCEPT {
    return shz_vec4_init(shz_smoothstepf_safe(vec.x, edge0.x, edge1.x),
                         shz_smoothstepf_safe(vec.y, edge0.y, edge1.y),
                         shz_smoothstepf_safe(vec.z, edge0.z, edge1.z),
                         shz_smoothstepf_safe(vec.w, edge0.w, edge1.w));
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_smoothstep_safe(shz_vec2_t vec, float edge0, float edge1) SHZ_NOEXCEPT {
    return shz_vec2_init(shz_smoothstepf_safe(vec.x, edge0, edge1),
                         shz_smoothstepf_safe(vec.y, edge0, edge1));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_smoothstep_safe(shz_vec3_t vec, float edge0, float edge1) SHZ_NOEXCEPT {
    return shz_vec3_init(shz_smoothstepf_safe(vec.x, edge0, edge1),
                         shz_smoothstepf_safe(vec.y, edge0, edge1),
                         shz_smoothstepf_safe(vec.z, edge0, edge1));
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_smoothstep_safe(shz_vec4_t vec, float edge0, float edge1) SHZ_NOEXCEPT {
    return shz_vec4_init(shz_smoothstepf_safe(vec.x, edge0, edge1),
                         shz_smoothstepf_safe(vec.y, edge0, edge1),
                         shz_smoothstepf_safe(vec.z, edge0, edge1),
                         shz_smoothstepf_safe(vec.w, edge0, edge1));
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_floor(shz_vec2_t vec) SHZ_NOEXCEPT {
    return shz_vec2_init(shz_floorf(vec.x), shz_floorf(vec.y));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_floor(shz_vec3_t vec) SHZ_NOEXCEPT {
    return shz_vec2_vec3(shz_vec2_floor(vec.xy), shz_floorf(vec.z));
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_floor(shz_vec4_t vec) SHZ_NOEXCEPT {
    return shz_vec3_vec4(shz_vec3_floor(vec.xyz), shz_floorf(vec.w));
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_ceil(shz_vec2_t vec) SHZ_NOEXCEPT {
    return shz_vec2_init(shz_ceilf(vec.x), shz_ceilf(vec.y));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_ceil(shz_vec3_t vec) SHZ_NOEXCEPT {
    return shz_vec2_vec3(shz_vec2_ceil(vec.xy), shz_ceilf(vec.z));
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_ceil(shz_vec4_t vec) SHZ_NOEXCEPT {
    return shz_vec3_vec4(shz_vec3_ceil(vec.xyz), shz_ceilf(vec.w));
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_round(shz_vec2_t vec) SHZ_NOEXCEPT {
    return shz_vec2_init(shz_roundf(vec.x), shz_roundf(vec.y));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_round(shz_vec3_t vec) SHZ_NOEXCEPT {
    return shz_vec2_vec3(shz_vec2_round(vec.xy), shz_roundf(vec.z));
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_round(shz_vec4_t vec) SHZ_NOEXCEPT {
    return shz_vec3_vec4(shz_vec3_round(vec.xyz), shz_roundf(vec.w));
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_fract(shz_vec2_t vec) SHZ_NOEXCEPT {
    return shz_vec2_init(shz_fractf(vec.x), shz_fractf(vec.y));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_fract(shz_vec3_t vec) SHZ_NOEXCEPT {
    return shz_vec2_vec3(shz_vec2_fract(vec.xy), shz_fractf(vec.z));
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_fract(shz_vec4_t vec) SHZ_NOEXCEPT {
    return shz_vec3_vec4(shz_vec3_fract(vec.xyz), shz_fractf(vec.w));
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_sign(shz_vec2_t vec) SHZ_NOEXCEPT {
    return shz_vec2_init(shz_signf(vec.x), shz_signf(vec.y));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_sign(shz_vec3_t vec) SHZ_NOEXCEPT {
    return shz_vec2_vec3(shz_vec2_sign(vec.xy), shz_signf(vec.z));
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_sign(shz_vec4_t vec) SHZ_NOEXCEPT {
    return shz_vec3_vec4(shz_vec3_sign(vec.xyz), shz_signf(vec.w));
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_saturate(shz_vec2_t vec) SHZ_NOEXCEPT {
    return shz_vec2_init(shz_saturatef(vec.x), shz_saturatef(vec.y));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_saturate(shz_vec3_t vec) SHZ_NOEXCEPT {
    return shz_vec2_vec3(shz_vec2_saturate(vec.xy), shz_saturatef(vec.z));
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_saturate(shz_vec4_t vec) SHZ_NOEXCEPT {
    return shz_vec3_vec4(shz_vec3_saturate(vec.xyz), shz_saturatef(vec.w));
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_minv(shz_vec2_t a, shz_vec2_t b) SHZ_NOEXCEPT {
    return shz_vec2_init(shz_fminf(a.x, b.x), shz_fminf(a.y, b.y));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_minv(shz_vec3_t a, shz_vec3_t b) SHZ_NOEXCEPT {
    return shz_vec2_vec3(shz_vec2_minv(a.xy, b.xy), shz_fminf(a.z, b.z));
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_minv(shz_vec4_t a, shz_vec4_t b) SHZ_NOEXCEPT {
    return shz_vec3_vec4(shz_vec3_minv(a.xyz, b.xyz), shz_fminf(a.w, b.w));
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_maxv(shz_vec2_t a, shz_vec2_t b) SHZ_NOEXCEPT {
    return shz_vec2_init(shz_fmaxf(a.x, b.x), shz_fmaxf(a.y, b.y));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_maxv(shz_vec3_t a, shz_vec3_t b) SHZ_NOEXCEPT {
    return shz_vec2_vec3(shz_vec2_maxv(a.xy, b.xy), shz_fmaxf(a.z, b.z));
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_maxv(shz_vec4_t a, shz_vec4_t b) SHZ_NOEXCEPT {
    return shz_vec3_vec4(shz_vec3_maxv(a.xyz, b.xyz), shz_fmaxf(a.w, b.w));
}

SHZ_INLINE shz_vec2_t shz_vec2_inv_sqrtf(shz_vec2_t vec) SHZ_NOEXCEPT {
    return shz_vec2_init(shz_inv_sqrtf(vec.x), shz_inv_sqrtf(vec.y));
}

SHZ_INLINE shz_vec3_t shz_vec3_inv_sqrtf(shz_vec3_t vec) SHZ_NOEXCEPT {
    return shz_vec2_vec3(shz_vec2_inv_sqrtf(vec.xy), shz_inv_sqrtf(vec.z));
}

SHZ_INLINE shz_vec4_t shz_vec4_inv_sqrtf(shz_vec4_t vec) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SPU
    return shz_vec4_inv_sqrtf_spu(vec);
#else
    return shz_vec3_vec4(shz_vec3_inv_sqrtf(vec.xyz), shz_inv_sqrtf(vec.w));
#endif
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_sqrtf(shz_vec2_t vec) SHZ_NOEXCEPT {
    float x = shz_sqrtf(vec.x);
    SHZ_INSTR_BARRIER();
    float y = shz_sqrtf_fsrra_safe(vec.y);

    return shz_vec2_init(x, y);
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_sqrtf(shz_vec3_t vec) SHZ_NOEXCEPT {
    shz_vec3_t result;

    result.xy = shz_vec2_sqrtf(vec.xy);
    SHZ_INSTR_BARRIER();
    result.z = shz_sqrtf(vec.z);

    return result;
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_sqrtf(shz_vec4_t vec) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SPU
    return shz_vec4_mul(vec, shz_vec4_inv_sqrtf(vec));
#else
    shz_vec4_t result;

    result.xy = shz_vec2_sqrtf(vec.xy);
    SHZ_INSTR_BARRIER();
    result.z = shz_sqrtf(vec.z);
    SHZ_INSTR_BARRIER();
    result.w = shz_sqrtf_fsrra_safe(vec.w);

    return result;
#endif
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_sqrtf_fsrra(shz_vec2_t vec) SHZ_NOEXCEPT {
    float x = shz_sqrtf(vec.x);
    SHZ_INSTR_BARRIER();
    float y = shz_sqrtf_fsrra(vec.y);

    return shz_vec2_init(x, y);
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_sqrtf_fsrra(shz_vec3_t vec) SHZ_NOEXCEPT {
    shz_vec3_t result;

    result.xy = shz_vec2_sqrtf_fsrra(vec.xy);
    SHZ_INSTR_BARRIER();
    result.z = shz_sqrtf_fsrra(vec.z);

    return result;
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_sqrtf_fsrra(shz_vec4_t vec) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SPU
    return shz_vec4_mul(vec, shz_vec4_inv_sqrtf(vec));
#else
    shz_vec4_t result;

    result.xy = shz_vec2_sqrtf_fsrra(vec.xy);
    SHZ_INSTR_BARRIER();
    result.z = shz_sqrtf(vec.z);
    SHZ_INSTR_BARRIER();
    result.w = shz_sqrtf_fsrra(vec.w);

    return result;
#endif
}

SHZ_INLINE shz_vec2_t shz_vec2_bisector(shz_vec2_t a, shz_vec2_t b) SHZ_NOEXCEPT {
    float aa = shz_vec2_magnitude_sqr(a);
    float bb = shz_vec2_magnitude_sqr(b);

    float b_scale = aa * shz_inv_sqrtf_fsrra(aa * bb);

    return shz_vec2_add(a, shz_vec2_scale(b, b_scale));
}

SHZ_FORCE_INLINE shz_vec2_t shz_vec2_half_angle(shz_vec2_t a, shz_vec2_t b) SHZ_NOEXCEPT {
    return shz_vec2_normalize(shz_vec2_bisector(a, b));
}

SHZ_INLINE shz_vec3_t shz_vec3_bisector(shz_vec3_t a, shz_vec3_t b) SHZ_NOEXCEPT {
    float aa = shz_vec3_magnitude_sqr(a);
    float bb = shz_vec3_magnitude_sqr(b);

    float b_scale = aa * shz_inv_sqrtf_fsrra(aa * bb);

    return shz_vec3_add(a, shz_vec3_scale(b, b_scale));
}

SHZ_FORCE_INLINE shz_vec3_t shz_vec3_half_angle(shz_vec3_t a, shz_vec3_t b) SHZ_NOEXCEPT {
    return shz_vec3_normalize(shz_vec3_bisector(a, b));
}

SHZ_INLINE shz_vec4_t shz_vec4_bisector(shz_vec4_t a, shz_vec4_t b) SHZ_NOEXCEPT {
    float aa = shz_vec4_magnitude_sqr(a);
    float bb = shz_vec4_magnitude_sqr(b);

    float b_scale = aa * shz_inv_sqrtf_fsrra(aa * bb);

    return shz_vec4_add(a, shz_vec4_scale(b, b_scale));
}

SHZ_FORCE_INLINE shz_vec4_t shz_vec4_half_angle(shz_vec4_t a, shz_vec4_t b) SHZ_NOEXCEPT {
    return shz_vec4_normalize(shz_vec4_bisector(a, b));
}

 //! \endcond
 
