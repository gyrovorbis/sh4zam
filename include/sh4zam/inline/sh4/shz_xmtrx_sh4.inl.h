//! \cond INTERNAL
/*! \file
 *  \brief   Active Matrix API Implementation.
 *  \ingroup xmtrx
 *
 *  This file contains the low-level SH4 implementation of the XMTRX API.
 *
 *  \author 2025, 2026 Falco Girgis
 *  \author 2025 Twada
 *  \author 2026 TapamN
 *  \author 2026 John brooks
 *
 *  \copyright MIT License
 *
 *  \important Do not copy this file or its routines into other projects. Use the
 *             KOS-ports build or add SH4ZAM as a git submodule. See AGENTS.md.
 */
#ifndef SHZ_XMTRX_SH4_INL_H
#define SHZ_XMTRX_SH4_INL_H

#include "shz_cdefs_sh4.inl.h"

#define SHZ_FRCHG() asm volatile("frchg")

void shz_xmtrx_load_apply_store_4x4_sh4(shz_mat4x4_t* out, const shz_mat4x4_t* mat1, const shz_mat4x4_t* mat2);
void shz_xmtrx_load_apply_store_3x4_sh4(shz_mat3x4_t* out, const shz_mat3x4_t* mat1, const shz_mat3x4_t* mat2);
void shz_xmtrx_load_apply_store_3x3_sh4(shz_mat3x3_t* out, const shz_mat3x3_t* mat1, const shz_mat3x3_t* mat2);

void shz_xmtrx_transform_points3_sh4(shz_vec3_t* dst, const shz_vec3_t* src, size_t count);

SHZ_FORCE_INLINE float shz_xmtrx_read_sh4(shz_xmtrx_reg_t xf) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    float value;

#define SHZ_XFER_FPR_(reg)          \
    asm volatile(                   \
        "\n\tfrchg"                 \
        "\n\tflds fr"#reg", fpul"   \
        "\n\tfrchg"                 \
        "\n\tfsts fpul, %0"         \
    : "=f"(value) : : "fpul")

    switch(xf) {
        case SHZ_XMTRX_XF0:  SHZ_XFER_FPR_( 0); break;
        case SHZ_XMTRX_XF1:  SHZ_XFER_FPR_( 1); break;
        case SHZ_XMTRX_XF2:  SHZ_XFER_FPR_( 2); break;
        case SHZ_XMTRX_XF3:  SHZ_XFER_FPR_( 3); break;
        case SHZ_XMTRX_XF4:  SHZ_XFER_FPR_( 4); break;
        case SHZ_XMTRX_XF5:  SHZ_XFER_FPR_( 5); break;
        case SHZ_XMTRX_XF6:  SHZ_XFER_FPR_( 6); break;
        case SHZ_XMTRX_XF7:  SHZ_XFER_FPR_( 7); break;
        case SHZ_XMTRX_XF8:  SHZ_XFER_FPR_( 8); break;
        case SHZ_XMTRX_XF9:  SHZ_XFER_FPR_( 9); break;
        case SHZ_XMTRX_XF10: SHZ_XFER_FPR_(10); break;
        case SHZ_XMTRX_XF11: SHZ_XFER_FPR_(11); break;
        case SHZ_XMTRX_XF12: SHZ_XFER_FPR_(12); break;
        case SHZ_XMTRX_XF13: SHZ_XFER_FPR_(13); break;
        case SHZ_XMTRX_XF14: SHZ_XFER_FPR_(14); break;
        case SHZ_XMTRX_XF15: SHZ_XFER_FPR_(15); break;
        default: assert(false); SHZ_UNREACHABLE();
    }

#undef SHZ_XFER_FPR_

    return value;
}

SHZ_FORCE_INLINE void shz_xmtrx_write_sh4(shz_xmtrx_reg_t xf, float value) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
#define SHZ_XFER_FPR_(reg)       \
    asm volatile(                \
        "\n\tflds %0, fpul"      \
        "\n\tfrchg"              \
        "\n\tfsts fpul, fr"#reg  \
        "\n\tfrchg"              \
    : : "f" (value) : "fpul")

    switch(xf) {
        case SHZ_XMTRX_XF0:  SHZ_XFER_FPR_( 0); break;
        case SHZ_XMTRX_XF1:  SHZ_XFER_FPR_( 1); break;
        case SHZ_XMTRX_XF2:  SHZ_XFER_FPR_( 2); break;
        case SHZ_XMTRX_XF3:  SHZ_XFER_FPR_( 3); break;
        case SHZ_XMTRX_XF4:  SHZ_XFER_FPR_( 4); break;
        case SHZ_XMTRX_XF5:  SHZ_XFER_FPR_( 5); break;
        case SHZ_XMTRX_XF6:  SHZ_XFER_FPR_( 6); break;
        case SHZ_XMTRX_XF7:  SHZ_XFER_FPR_( 7); break;
        case SHZ_XMTRX_XF8:  SHZ_XFER_FPR_( 8); break;
        case SHZ_XMTRX_XF9:  SHZ_XFER_FPR_( 9); break;
        case SHZ_XMTRX_XF10: SHZ_XFER_FPR_(10); break;
        case SHZ_XMTRX_XF11: SHZ_XFER_FPR_(11); break;
        case SHZ_XMTRX_XF12: SHZ_XFER_FPR_(12); break;
        case SHZ_XMTRX_XF13: SHZ_XFER_FPR_(13); break;
        case SHZ_XMTRX_XF14: SHZ_XFER_FPR_(14); break;
        case SHZ_XMTRX_XF15: SHZ_XFER_FPR_(15); break;
        default: assert(false);
    }

#undef FP_REG_FRONT_TO_BACK_
}

SHZ_FORCE_INLINE shz_vec4_t shz_xmtrx_read_col_sh4(unsigned idx) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    register float x asm("fr4");
    register float y asm("fr5");
    register float z asm("fr6");
    register float w asm("fr7");

#define SHZ_XFER_XDR_(M, N)     \
    asm volatile(               \
        "\n\tfschg"             \
        "\n\tfmov xd"#M", dr4"  \
        "\n\tfmov xd"#N", dr6"  \
        "\n\tfschg"             \
    : "=f" (x), "=f" (y), "=f" (z), "=f" (w))

    switch(idx) {
        case 0: SHZ_XFER_XDR_( 0,  2); break;
        case 1: SHZ_XFER_XDR_( 4,  6); break;
        case 2: SHZ_XFER_XDR_( 8, 10); break;
        case 3: SHZ_XFER_XDR_(12, 14); break;
        default: assert(false);
    }

#undef SHZ_XFER_XDR_

    return shz_vec4_init(x, y, z, w);
}

SHZ_FORCE_INLINE void shz_xmtrx_write_col_sh4(unsigned idx, shz_vec4_t vals) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    register float x asm("fr4") = vals.x;
    register float y asm("fr5") = vals.y;
    register float z asm("fr6") = vals.z;
    register float w asm("fr7") = vals.w;

#define SHZ_XFER_XDR_(M, N)    \
    asm volatile(              \
        "\n\tfschg"            \
        "\n\tfmov dr4, xd"#M   \
        "\n\tfmov dr6, xd"#N   \
        "\n\tfschg"            \
    : : "f" (x), "f" (y), "f" (z), "f" (w))

    switch(idx) {
        case 0: SHZ_XFER_XDR_( 0,  2); break;
        case 1: SHZ_XFER_XDR_( 4,  6); break;
        case 2: SHZ_XFER_XDR_( 8, 10); break;
        case 3: SHZ_XFER_XDR_(12, 14); break;
        default: assert(false);
    }

#undef SHZ_XFER_XDR_
}

SHZ_FORCE_INLINE shz_vec4_t shz_xmtrx_read_row_sh4(unsigned idx) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    shz_vec4_t value;

#define SHZ_XFER_ROW_(X, Y, Z, W)    \
    asm volatile(                    \
        "\n\tadd     #16, %[r]"      \
        "\n\tfrchg"                  \
        "\n\tfmov.s  fr"#W", @-%[r]" \
        "\n\tfmov.s  fr"#Z", @-%[r]" \
        "\n\tfmov.s  fr"#Y", @-%[r]" \
        "\n\tfmov.s  fr"#X", @-%[r]" \
        "\n\tfrchg"                  \
    : "=m" (value)                   \
    : [r] "r" (&value))

    switch(idx) {
        case 0: SHZ_XFER_ROW_(0, 4,  8, 12); break;
        case 1: SHZ_XFER_ROW_(1, 5,  9, 13); break;
        case 2: SHZ_XFER_ROW_(2, 6, 10, 14); break;
        case 3: SHZ_XFER_ROW_(3, 7, 11, 15); break;
        default: assert(false);
    }

#undef SHZ_XFER_ROW_

    return value;
}

SHZ_FORCE_INLINE void shz_xmtrx_write_row_sh4(unsigned idx, shz_vec4_t vals) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    uintptr_t in = (uintptr_t)&vals;

#define SHZ_XFER_ROW_(X, Y, Z, W)   \
    asm volatile(                   \
        "\n\tfrchg"                 \
        "\n\tfmov.s  @%[r]+, fr"#X  \
        "\n\tfmov.s  @%[r]+, fr"#Y  \
        "\n\tfmov.s  @%[r]+, fr"#Z  \
        "\n\tfmov.s  @%[r]+, fr"#W  \
        "\n\tfrchg"                 \
    : [r] "+r" (in) : "m" (vals))

    switch(idx) {
        case 0: SHZ_XFER_ROW_(0, 4,  8, 12); break;
        case 1: SHZ_XFER_ROW_(1, 5,  9, 13); break;
        case 2: SHZ_XFER_ROW_(2, 6, 10, 14); break;
        case 3: SHZ_XFER_ROW_(3, 7, 11, 15); break;
        default: assert(false);
    }

#undef SHZ_XFER_ROW_
}

#define SHZ_SWAP_FPR_(M, N)  \
    "flds  fr"#M", fpul\n\t"  \
    "fmov  fr"#N", fr"#M"\n\t" \
    "fsts  fpul, fr"#N"\n\t"

#define SHZ_SWAP_FVR_(X, Y, Z, W, A, B, C, D) \
    asm volatile( \
        "frchg\n\t" \
        SHZ_SWAP_FPR_(X, A) \
        SHZ_SWAP_FPR_(Y, B) \
        SHZ_SWAP_FPR_(Z, C) \
        SHZ_SWAP_FPR_(W, D) \
        "frchg\n\t" \
    : : : "fpul")

SHZ_FORCE_INLINE void shz_xmtrx_swap_cols_sh4(unsigned idx1, unsigned idx2) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    assert(idx1 <= 3 && idx2 <= 3);

    if(idx1 == 0) {
        switch(idx2) {
            case 1: SHZ_SWAP_FVR_(0, 1, 2, 3,  4,  5,  6,  7); break;
            case 2: SHZ_SWAP_FVR_(0, 1, 2, 3,  8,  9, 10, 11); break;
            case 3: SHZ_SWAP_FVR_(0, 1, 2, 3, 12, 13, 14, 15); break;
        }
    } else if(idx1 == 1) {
        switch(idx2) {
            case 0: SHZ_SWAP_FVR_(4, 5, 6, 7,  0,  1,  2,  3); break;
            case 2: SHZ_SWAP_FVR_(4, 5, 6, 7,  8,  9, 10, 11); break;
            case 3: SHZ_SWAP_FVR_(4, 5, 6, 7, 12, 13, 14, 15); break;
        }
    } else if(idx1 == 2) {
        switch(idx2) {
            case 0: SHZ_SWAP_FVR_(8, 9, 10, 11,  0,  1,  2,  3); break;
            case 1: SHZ_SWAP_FVR_(8, 9, 10, 11,  4,  5,  6,  7); break;
            case 3: SHZ_SWAP_FVR_(8, 9, 10, 11, 12, 13, 14, 15); break;
        }
    } else /* if(idx1 == 3) */ {
        switch(idx2) {
            case 0: SHZ_SWAP_FVR_(12, 13, 14, 15, 0, 1,  2,  3); break;
            case 1: SHZ_SWAP_FVR_(12, 13, 14, 15, 4, 5,  6,  7); break;
            case 2: SHZ_SWAP_FVR_(12, 13, 14, 15, 8, 9, 10, 11); break;
        }
    }
}

SHZ_FORCE_INLINE void shz_xmtrx_swap_rows_sh4(unsigned idx1, unsigned idx2) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    assert(idx1 <= 3 && idx2 <= 3);

    if(idx1 == 0) {
        switch(idx2) {
            case 1: SHZ_SWAP_FVR_(0, 4, 8, 12, 1, 5,  9, 13); break;
            case 2: SHZ_SWAP_FVR_(0, 4, 8, 12, 2, 6, 10, 14); break;
            case 3: SHZ_SWAP_FVR_(0, 4, 8, 12, 3, 7, 11, 15); break;
        }
    } else if(idx1 == 1) {
        switch(idx2) {
            case 0: SHZ_SWAP_FVR_(1, 5, 9, 13, 0, 4,  8, 12); break;
            case 2: SHZ_SWAP_FVR_(1, 5, 9, 13, 2, 6, 10, 14); break;
            case 3: SHZ_SWAP_FVR_(1, 5, 9, 13, 3, 7, 11, 15); break;
        }
    } else if(idx1 == 2) {
        switch(idx2) {
            case 0: SHZ_SWAP_FVR_(2, 6, 10, 14, 0, 4,  8, 12); break;
            case 1: SHZ_SWAP_FVR_(2, 6, 10, 14, 1, 5,  9, 13); break;
            case 3: SHZ_SWAP_FVR_(2, 6, 10, 14, 3, 7, 11, 15); break;
        }
    } else /* if(idx1 == 3) */ {
        switch(idx2) {
            case 0: SHZ_SWAP_FVR_(3, 7, 11, 15, 0, 4,  8, 12); break;
            case 1: SHZ_SWAP_FVR_(3, 7, 11, 15, 1, 5,  9, 13); break;
            case 2: SHZ_SWAP_FVR_(3, 7, 11, 15, 2, 6, 10, 14); break;
        }
    }
}

#undef SHZ_SWAP_FVR_
#undef SHZ_SWAP_FPR_

SHZ_INLINE void shz_xmtrx_load_4x4_sh4(const shz_mat4x4_t* matrix) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    asm volatile(R"(
        fschg
        fmov.d  @%[mtx]+, xd0
        add     #24, %[mtx]
        pref    @%[mtx]
        add     #-24, %[mtx]
        fmov.d  @%[mtx]+, xd2
        fmov.d  @%[mtx]+, xd4
        fmov.d  @%[mtx]+, xd6
        fmov.d  @%[mtx]+, xd8
        fmov.d  @%[mtx]+, xd10
        fmov.d  @%[mtx]+, xd12
        fmov.d  @%[mtx]+, xd14
        fschg
    )"
    : [mtx] "+r" (matrix)
    : "m" (*matrix));
}

SHZ_FORCE_INLINE void shz_xmtrx_load_quat_sh4(const shz_quat_t* q) SHZ_NOEXCEPT {
    register float w asm("fr4") = q->w;
    register float x asm("fr5") = q->x;
    register float y asm("fr6") = q->y;
    register float z asm("fr7") = q->z;

    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);

    asm volatile(R"(
        fschg
        fmov    dr4, xd0
        frchg
        fmov    xd6, dr2
        fmov    dr0, dr10
        fmov    dr2, dr8
        fschg
        fmov    fr0, fr5
        fmov    fr1, fr4
        fmov    fr2, fr7
        fmov    fr3, fr6
        fneg    fr4
        fschg
        fmov    dr4, dr14
        fmov    dr6, dr12
        fschg
        fneg    fr7
        fneg    fr8
        fneg    fr9
        fneg    fr12
        frchg
    )"
    :
    : "f" (w), "f" (x), "f" (y), "f" (z));
}

SHZ_INLINE void shz_xmtrx_load_wxyz_4x4_sh4(const shz_mat4x4_t* matrix) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    asm volatile(R"(
        pref    @%[mtx]
        fschg

        add     #48, %[mtx]
        fmov.d  @%[mtx]+, xd0
        fmov.d  @%[mtx]+, xd2
        add     #-64, %[mtx]

        fmov.d  @%[mtx]+, xd4
        fmov.d  @%[mtx]+, xd6
        fmov.d  @%[mtx]+, xd8
        fmov.d  @%[mtx]+, xd10
        fmov.d  @%[mtx]+, xd12
        fmov.d  @%[mtx]+, xd14

        fschg
    )"
    : [mtx] "+r" (matrix)
    : "m" (*matrix));
}

SHZ_INLINE void shz_xmtrx_load_aligned4_4x4_sh4(const float matrix[16]) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    asm volatile(R"(
        frchg
        fmov.s  @%[mtx]+, fr0
        add     #28, %[mtx]
        pref    @%[mtx]
        add     #-28, %[mtx]
        fmov.s  @%[mtx]+, fr1
        fmov.s  @%[mtx]+, fr2
        fmov.s  @%[mtx]+, fr3
        fmov.s  @%[mtx]+, fr4
        fmov.s  @%[mtx]+, fr5
        fmov.s  @%[mtx]+, fr6
        fmov.s  @%[mtx]+, fr7
        fmov.s  @%[mtx]+, fr8
        fmov.s  @%[mtx]+, fr9
        fmov.s  @%[mtx]+, fr10
        fmov.s  @%[mtx]+, fr11
        fmov.s  @%[mtx]+, fr12
        fmov.s  @%[mtx]+, fr13
        fmov.s  @%[mtx]+, fr14
        fmov.s  @%[mtx]+, fr15
        frchg
    )"
    : [mtx] "+r" (matrix)
    :  "m" (*((const float (*)[16])matrix)));
}

SHZ_INLINE void shz_xmtrx_load_cols_4x4_sh4(const shz_vec4_t* c1,
                                            const shz_vec4_t* c2,
                                            const shz_vec4_t* c3,
                                            const shz_vec4_t* c4) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    asm volatile (R"(
        frchg

        fmov.s  @%0+, fr0
        pref    @%1
        fmov.s  @%0+, fr1
        fmov.s  @%0+, fr2
        fmov.s  @%0,  fr3

        pref    @%2
        fmov.s  @%1+, fr4
        fmov.s  @%1+, fr5
        fmov.s  @%1+, fr6
        fmov.s  @%1,  fr7

        pref    @%3
        fmov.s  @%2+, fr8
        fmov.s  @%2+, fr9
        fmov.s  @%2+, fr10
        fmov.s  @%2,  fr11

        fmov.s  @%3+, fr12
        fmov.s  @%3+, fr13
        fmov.s  @%3+, fr14
        fmov.s  @%3,  fr15

        frchg
    )"
    : "+&r" (c1), "+&r" (c2), "+&r" (c3), "+&r" (c4)
    : "m" (*c1), "m" (*c2), "m" (*c3), "m" (*c4));
}

SHZ_INLINE void shz_xmtrx_load_rows_4x4_sh4(const shz_vec4_t* r1,
                                            const shz_vec4_t* r2,
                                            const shz_vec4_t* r3,
                                            const shz_vec4_t* r4) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    asm volatile (R"(
        frchg

        fmov.s  @%0+, fr0
        pref    @%1
        fmov.s  @%0+, fr4
        fmov.s  @%0+, fr8
        fmov.s  @%0,  fr12

        pref    @%2
        fmov.s  @%1+, fr1
        fmov.s  @%1+, fr5
        fmov.s  @%1+, fr9
        fmov.s  @%1,  fr13

        pref    @%3
        fmov.s  @%2+, fr2
        fmov.s  @%2+, fr6
        fmov.s  @%2+, fr10
        fmov.s  @%2,  fr14

        fmov.s  @%3+, fr3
        fmov.s  @%3+, fr7
        fmov.s  @%3+, fr11
        fmov.s  @%3,  fr15

        frchg
    )"
    : "+&r" (r1), "+&r" (r2), "+&r" (r3), "+&r" (r4)
    : "m" (*r1), "m" (*r2), "m" (*r3), "m" (*r4));
}

SHZ_INLINE void shz_xmtrx_load_transpose_4x4_sh4(const shz_mat4x4_t* matrix) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    asm volatile(R"(
        frchg

        fmov.s  @%[mtx]+, fr0
        add     #28, %[mtx]
        pref    @%[mtx]
        add     #-28, %[mtx]

        fmov.s  @%[mtx]+, fr4
        fmov.s  @%[mtx]+, fr8
        fmov.s  @%[mtx]+, fr12

        fmov.s  @%[mtx]+, fr1
        fmov.s  @%[mtx]+, fr5
        fmov.s  @%[mtx]+, fr9
        fmov.s  @%[mtx]+, fr13

        fmov.s  @%[mtx]+, fr2
        fmov.s  @%[mtx]+, fr6
        fmov.s  @%[mtx]+, fr10
        fmov.s  @%[mtx]+, fr14

        fmov.s  @%[mtx]+, fr3
        fmov.s  @%[mtx]+, fr7
        fmov.s  @%[mtx]+, fr11
        fmov.s  @%[mtx]+, fr15

        frchg
    )"
    : [mtx] "+r" (matrix)
    : "m" (*matrix));
}

SHZ_INLINE void shz_xmtrx_load_apply_4x4_sh4(const shz_mat4x4_t* matrix1,
                                             const shz_mat4x4_t* matrix2) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    asm volatile (R"(
        fschg

        fmov.d  @%[m1]+, xd0
        add     #24, %[m1]
        pref    @%[m1]
        add     #-24, %[m1]
        fmov.d  @%[m1]+, xd2
        fmov.d  @%[m1]+, xd4
        fmov.d  @%[m1]+, xd6
        pref    @%[m2]
        fmov.d  @%[m1]+, xd8

        fmov.d  @%[m1]+, xd10
        fmov.d  @%[m1]+, xd12
        fmov.d  @%[m1]+, xd14
        add     #32, %[m2]
        pref    @%[m2]
        add     #-32, %[m2]
        fmov.d  @%[m2]+, dr0
        fmov.d  @%[m2]+, dr2
        fmov.d  @%[m2]+, dr4
        ftrv    xmtrx, fv0

        fmov.d  @%[m2]+, dr6
        fmov.d  @%[m2]+, dr8
        ftrv    xmtrx, fv4

        fmov.d  @%[m2]+, dr10
        fmov.d  @%[m2]+, dr12
        ftrv    xmtrx, fv8

        fmov.d  @%[m2]+, dr14
        fschg
        ftrv    xmtrx, fv12
        frchg
    )"
    : [m1] "+r" (matrix1), [m2] "+r" (matrix2)
    : "m" (*matrix1), "m" (*matrix2)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15");
}

/* The first column is summed in the caller's bank. FRCHG then brings XMTRX's bank to the front, where the other three
   are summed in place, using FV0 as scratch. The first column moves into FV0 last. */
SHZ_INLINE void shz_xmtrx_load_add_4x4_sh4(const shz_mat4x4_t* matrix1,
                                           const shz_mat4x4_t* matrix2) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    asm volatile(R"(
        fschg
        fmov.d  @%[m1]+, dr4
        add     #24, %[m1]
        fmov.d  @%[m2]+, dr8
        pref    @%[m1]
        add     #-24, %[m1]
        fadd    fr8, fr4
        fadd    fr9, fr5
        fmov.d  @%[m1]+, dr6
        fmov.d  @%[m2]+, dr8
        fadd    fr8, fr6
        fadd    fr9, fr7
        frchg

        fmov.d  @%[m1]+, dr4
        fmov.d  @%[m2]+, dr0
        fmov.d  @%[m1]+, dr6
        fadd    fr0, fr4
        fmov.d  @%[m2]+, dr2
        fadd    fr1, fr5
        fmov.d  @%[m1]+, dr8
        fadd    fr2, fr6
        fmov.d  @%[m2]+, dr0
        fadd    fr3, fr7
        fmov.d  @%[m1]+, dr10
        fadd    fr0, fr8
        fmov.d  @%[m2]+, dr2
        fadd    fr1, fr9
        fmov.d  @%[m1]+, dr12
        fadd    fr2, fr10
        fmov.d  @%[m2]+, dr0
        fadd    fr3, fr11
        fmov.d  @%[m1]+, dr14
        fadd    fr0, fr12
        fmov.d  @%[m2]+, dr2
        fadd    fr1, fr13
        fmov    xd4, dr0
        fadd    fr2, fr14
        fadd    fr3, fr15
        fmov    xd6, dr2
        fschg
        frchg
    )"
    : [m1] "+&r" (matrix1), [m2] "+&r" (matrix2)
    : "m" (*matrix1), "m" (*matrix2)
    : "fr4", "fr5", "fr6", "fr7", "fr8", "fr9");
}

SHZ_INLINE void shz_xmtrx_load_apply_3x4_sh4(const shz_mat3x4_t* matrix1,
                                             const shz_mat3x4_t* matrix2) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    uintptr_t scratch;

    asm volatile(R"(
        mov     #0, %[s]
        pref    @%[l]
        lds     %[s], fpul
        mov     %[l], %[s]
        fldi1   fr15
        add     #32, %[s]
        fldi0   fr11
        float   fpul, fr7
        fldi0   fr3

        frchg
        fldi1   fr15
        float   fpul, fr11
        fldi0   fr7
        float   fpul, fr3

        fmov.s  @%[l]+, fr0
        pref    @%[s]
        fmov.s  @%[l]+, fr1
        fmov.s  @%[l]+, fr2

        fmov.s  @%[l]+, fr4
        fmov.s  @%[l]+, fr5
        fmov.s  @%[l]+, fr6

        fmov.s  @%[l]+, fr8
        pref    @%[r]
        fmov.s  @%[l]+, fr9
        fmov.s  @%[l]+, fr10
        mov     %[r], %[s]

        fmov.s  @%[l]+, fr12
        add     #32, %[s]
        fmov.s  @%[l]+, fr13
        fmov.s  @%[l]+, fr14
        frchg

        fmov.s  @%[r]+, fr0
        pref    @%[s]
        fmov.s  @%[r]+, fr1
        fmov.s  @%[r]+, fr2
        fmov.s  @%[r]+, fr4
        ftrv    xmtrx, fv0

        fmov.s  @%[r]+, fr5
        fmov.s  @%[r]+, fr6
        fmov.s  @%[r]+, fr8
        ftrv    xmtrx, fv4

        fmov.s  @%[r]+, fr9
        fmov.s  @%[r]+, fr10
        fmov.s  @%[r]+, fr12
        fmov.s  @%[r]+, fr13
        fmov.s  @%[r]+, fr14
        ftrv    xmtrx, fv8

        ftrv    xmtrx, fv12
        frchg
    )"
    : [l] "+&r" (matrix1), [r] "+&r" (matrix2), [s] "=&r" (scratch)
    : "m" (*matrix1), "m" (*matrix2)
    : "fpul", "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15");
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_aligned4_4x4_sh4(const float matrix[16]) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    uintptr_t scratch;

    asm volatile(R"(
        pref    @%[mtx]
        mov     %[mtx], %[scr]

        add     #32, %[scr]
        pref    @%[scr]

        fmov.s  @%[mtx]+, fr0
        fmov.s  @%[mtx]+, fr1
        fmov.s  @%[mtx]+, fr2
        fmov.s  @%[mtx]+, fr3
        fmov.s  @%[mtx]+, fr4
        fmov.s  @%[mtx]+, fr5
        ftrv    xmtrx, fv0

        fmov.s  @%[mtx]+, fr6
        fmov.s  @%[mtx]+, fr7
        fmov.s  @%[mtx]+, fr8
        fmov.s  @%[mtx]+, fr9
        ftrv    xmtrx, fv4

        fmov.s  @%[mtx]+, fr10
        fmov.s  @%[mtx]+, fr11
        fmov.s  @%[mtx]+, fr12
        fmov.s  @%[mtx]+, fr13
        fmov.s  @%[mtx]+, fr14
        fmov.s  @%[mtx]+, fr15
        ftrv    xmtrx, fv8

        ftrv    xmtrx, fv12

        frchg
    )"
    : [mtx] "+&r" (matrix), [scr] "=r" (scratch)
    : "m" (*matrix)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15");
}

SHZ_INLINE void shz_xmtrx_apply_store_4x4_sh4(shz_mat4x4_t* out,
                                              const shz_mat4x4_t* in) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    asm volatile(R"(
        fschg

        fmov.d  @%[in]+, dr0
        add     #24, %[in]
        pref    @%[in]
        add     #-24, %[in]
        fmov.d  @%[in]+, dr2
        fmov.d  @%[in]+, dr4
        ftrv    xmtrx, fv0

        fmov.d  @%[in]+, dr6
        pref    @%[out]
        add     #16, %[out]
        fmov.d  @%[in]+, dr8
        fmov.d  @%[in]+, dr10
        ftrv    xmtrx, fv4

        fmov.d  dr2, @-%[out]
        fmov.d  dr0, @-%[out]
        add     #32, %[out]
        ftrv    xmtrx, fv8
        pref    @%[out]

        fmov.d  @%[in]+, dr0
        fmov.d  @%[in]+, dr2
        fmov.d  dr6, @-%[out]
        ftrv    xmtrx, fv0

        fmov.d  dr4, @-%[out]
        add     #32, %[out]
        fmov.d  dr10, @-%[out]
        fmov.d  dr8, @-%[out]

        add     #32, %[out]
        fmov.d  dr2, @-%[out]
        fmov.d  dr0, @-%[out]

        fschg
    )"
    : [out] "+r" (out), [in] "+r" (in), "=m" (*out)
    : "m" (*in)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5",
      "fr6", "fr7", "fr8", "fr9", "fr10", "fr11");
}

SHZ_INLINE void shz_xmtrx_apply_store_aligned4_4x4_sh4(float out[16],
                                                       const float in[16]) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    asm volatile(R"(
        fmov.s  @%[in]+, fr0
        add     #28, %[in]
        pref    @%[in]
        add     #-28, %[in]
        fmov.s  @%[in]+, fr1
        fmov.s  @%[in]+, fr2
        fmov.s  @%[in]+, fr3
        fmov.s  @%[in]+, fr4
        fmov.s  @%[in]+, fr5
        ftrv    xmtrx, fv0

        fmov.s  @%[in]+, fr6
        fmov.s  @%[in]+, fr7
        pref    @%[out]
        add     #16, %[out]
        fmov.s  @%[in]+, fr8
        fmov.s  @%[in]+, fr9
        ftrv    xmtrx, fv4

        fmov.s  @%[in]+, fr10
        fmov.s  @%[in]+, fr11
        fmov.s  fr3, @-%[out]
        fmov.s  fr2, @-%[out]
        fmov.s  fr1, @-%[out]
        fmov.s  fr0, @-%[out]
        add     #32, %[out]
        ftrv    xmtrx, fv8
        pref    @%[out]

        fmov.s  @%[in]+, fr0
        fmov.s  @%[in]+, fr1
        fmov.s  @%[in]+, fr2
        fmov.s  @%[in]+, fr3
        fmov.s  fr7, @-%[out]
        fmov.s  fr6, @-%[out]
        ftrv    xmtrx, fv0

        fmov.s  fr5, @-%[out]
        fmov.s  fr4, @-%[out]
        add     #32, %[out]
        fmov.s  fr11, @-%[out]
        fmov.s  fr10, @-%[out]
        fmov.s  fr9, @-%[out]
        fmov.s  fr8, @-%[out]

        add     #32, %[out]
        fmov.s  fr3, @-%[out]
        fmov.s  fr2, @-%[out]
        fmov.s  fr1, @-%[out]
        fmov.s  fr0, @-%[out]
    )"
    : [out] "+r" (out), [in] "+r" (in), "=m" (*((float (*)[16])out))
    : "m" (*((const float (*)[16])in))
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5",
      "fr6", "fr7", "fr8", "fr9", "fr10", "fr11");
}

SHZ_INLINE void shz_xmtrx_load_3x4_sh4(const shz_mat3x4_t* mat) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    asm volatile(R"(
        frchg

        fmov.s    @%[mat]+, fr0
        add       #28, %[mat]
        pref      @%[mat]
        add       #-28, %[mat]
        fldi1     fr15
        fldi0     fr11
        fldi0     fr3
        fldi0     fr7

        fmov.s    @%[mat]+, fr1
        fmov.s    @%[mat]+, fr2

        fmov.s    @%[mat]+, fr4
        fmov.s    @%[mat]+, fr5
        fmov.s    @%[mat]+, fr6

        fmov.s    @%[mat]+, fr8
        fmov.s    @%[mat]+, fr9
        fmov.s    @%[mat]+, fr10

        fmov.s    @%[mat]+, fr12
        fmov.s    @%[mat]+, fr13
        fmov.s    @%[mat]+, fr14

        frchg
    )"
    : [mat] "+&r" (mat)
    : "m" (*mat));
}

SHZ_INLINE void shz_xmtrx_load_transpose_3x4_sh4(const shz_mat3x4_t* mat) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    asm volatile(R"(
        frchg

        fmov.s    @%[mat]+, fr0
        add       #28, %[mat]
        pref      @%[mat]
        add       #-28, %[mat]
        fldi1     fr15
        fldi0     fr11
        fldi0     fr3
        fldi0     fr7

        fmov.s    @%[mat]+, fr4
        fmov.s    @%[mat]+, fr8
        fmov.s    @%[mat]+, fr12

        fmov.s    @%[mat]+, fr1
        fmov.s    @%[mat]+, fr5
        fmov.s    @%[mat]+, fr9
        fmov.s    @%[mat]+, fr13

        fmov.s    @%[mat]+, fr2
        fmov.s    @%[mat]+, fr6
        fmov.s    @%[mat]+, fr10
        fmov.s    @%[mat]+, fr14

        frchg
    )"
    : [mat] "+&r" (mat)
    : "m" (*mat));
}

SHZ_INLINE void shz_xmtrx_load_cols_4x3_sh4(const shz_vec4_t* c1,
                                            const shz_vec4_t* c2,
                                            const shz_vec4_t* c3) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    asm volatile(R"(
        pref    @%0
        frchg

        fldi0   fr12
        fldi0   fr13
        fldi0   fr14
        fldi1   fr15

        pref    @%1
        fmov.s  @%0+, fr0
        fmov.s  @%0+, fr1
        fmov.s  @%0+, fr2
        fmov.s  @%0,  fr3

        pref    @%2
        fmov.s  @%1+, fr4
        fmov.s  @%1+, fr5
        fmov.s  @%1+, fr6
        fmov.s  @%1,  fr7

        fmov.s  @%2+, fr8
        fmov.s  @%2+, fr9
        fmov.s  @%2+, fr10
        fmov.s  @%2,  fr11

        frchg
    )"
    : "+&r"(c1), "+&r"(c2), "+&r"(c3)
    : "m" (*c1), "m" (*c2), "m" (*c3));
}

SHZ_INLINE void shz_xmtrx_load_rows_3x4_sh4(const shz_vec4_t* r1,
                                            const shz_vec4_t* r2,
                                            const shz_vec4_t* r3) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    asm volatile(R"(
        pref    @%0
        frchg

        fldi0   fr3
        fldi0   fr7
        fldi0   fr11
        fldi1   fr15

        fmov.s  @%2+, fr2
        fmov.s  @%2+, fr6
        pref    @%1
        fmov.s  @%0+, fr0
        fmov.s  @%0+, fr4
        fmov.s  @%0+, fr8
        fmov.s  @%0+, fr12

        fmov.s  @%2+, fr10
        fmov.s  @%2+, fr14
        pref    @%2
        fmov.s  @%1+, fr1
        fmov.s  @%1+, fr5
        fmov.s  @%1+, fr9
        fmov.s  @%1+, fr13


        frchg
    )"
    : "+&r" (r1), "+&r" (r2), "+&r" (r3)
    : "m" (*r1), "m" (*r2), "m" (*r3));
}

SHZ_INLINE void shz_xmtrx_load_cols_3x4_sh4(const shz_vec3_t* c1,
                                            const shz_vec3_t* c2,
                                            const shz_vec3_t* c3,
                                            const shz_vec3_t* c4) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    asm volatile(R"(
        pref    @%0
        frchg
        fldi0   fr3
        fldi0   fr7

        fmov.s  @%0+, fr0
        fmov.s  @%0+, fr1
        fmov.s  @%0+, fr2

        fmov.s  @%1+, fr4
        pref    @%2
        fldi0   fr11
        fldi1   fr15
        fmov.s  @%1+, fr5
        fmov.s  @%1+, fr6

        fmov.s  @%2+, fr8
        fmov.s  @%2+, fr9
        fmov.s  @%2+, fr10

        fmov.s  @%3+, fr12
        fmov.s  @%3+, fr13
        fmov.s  @%3+, fr14

        frchg
    )"
    : "+r" (c1), "+r" (c2), "+r" (c3), "+r" (c4)
    : "m" (*c1), "m" (*c2), "m" (*c3), "m" (*c4));
}

SHZ_INLINE void shz_xmtrx_load_3x3_sh4(const shz_mat3x3_t* matrix) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    asm volatile(R"(
        frchg

        fmov.s  @%[mat]+, fr0
        fldi0   fr3
        fmov.s  @%[mat]+, fr1
        fldi0   fr12
        fmov.s  @%[mat]+, fr2

        fmov.s  @%[mat]+, fr4
        fldi0   fr7
        fmov.s  @%[mat]+, fr5
        fldi0   fr13
        fmov.s  @%[mat]+, fr6

        fmov.s  @%[mat]+, fr8
        fldi0   fr11
        fmov.s  @%[mat]+, fr9
        fldi0   fr14
        fmov.s  @%[mat], fr10
        fldi1   fr15

        frchg
    )"
    : [mat] "+r" (matrix)
    : "m" (*matrix));
}

SHZ_INLINE void shz_xmtrx_load_transpose_3x3_sh4(const shz_mat3x3_t* matrix) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    uintptr_t zero;

    asm volatile(R"(
        pref    @%[m]
        mov     #0, %[z]
        frchg
        fldi1   fr15
        lds     %[z], fpul
        fmov.s  @%[m]+, fr0
        add     #28, %[m]
        float   fpul, fr3
        pref    @%[m]
        add     #-28, %[m]
        fmov.s  @%[m]+, fr4
        float   fpul, fr12
        fmov.s  @%[m]+, fr8
        float   fpul, fr7
        fmov.s  @%[m]+, fr1
        float   fpul, fr13
        fmov.s  @%[m]+, fr5
        float   fpul, fr11
        fmov.s  @%[m]+, fr9
        float   fpul, fr14
        fmov.s  @%[m]+, fr2
        fmov.s  @%[m]+, fr6
        fmov.s  @%[m], fr10
        frchg
    )"
    : [m] "+r" (matrix), [z] "=r" (zero)
    : "m" (*matrix));
}

SHZ_INLINE void shz_xmtrx_load_2x2_sh4(const shz_mat2x2_t* matrix) SHZ_NOEXCEPT  {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    uintptr_t zero;

    asm volatile(R"(
        mov     #0, %[z]
        pref    @%[m]
        frchg
        lds     %[z], fpul
        fldi1   fr10
        float   fpul, fr2
        fldi1   fr15
        float   fpul, fr3
        fschg
        fmov    dr2, dr6
        float   fpul, fr11
        fmov    dr2, dr8
        float   fpul, fr14
        fmov    dr2, dr12
        fmov.d  @%[m]+, dr0
        frchg
        fmov.d  @%[m], xd4
        fschg
    )"
    : [z] "=r" (zero), [m] "+r" (matrix)
    : "m" (*matrix)
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_store_4x4_sh4(shz_mat4x4_t* matrix) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    asm volatile(R"(
        pref    @%[mtx]
        add     #64, %[mtx]
        fschg
        fmov.d  xd14, @-%[mtx]
        fmov.d  xd12, @-%[mtx]
        fmov.d  xd10, @-%[mtx]
        fmov.d  xd8, @-%[mtx]
        fmov.d  xd6, @-%[mtx]
        fmov.d  xd4, @-%[mtx]
        fmov.d  xd2, @-%[mtx]
        fmov.d  xd0, @-%[mtx]
        fschg
    )"
    : "=m" (*matrix)
    : [mtx] "r" (matrix));
}

SHZ_FORCE_INLINE void shz_xmtrx_store_aligned32_4x4_sh4(shz_mat4x4_t* mat) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    asm volatile(R"(
        movca.l r0, @%[m]
        add     #32, %[m]
        movca.l r0, @%[m]
        add     #32, %[m]
        fschg
        fmov.d  xd14, @-%[m]
        fmov.d  xd12, @-%[m]
        fmov.d  xd10, @-%[m]
        fmov.d  xd8, @-%[m]
        fmov.d  xd6, @-%[m]
        fmov.d  xd4, @-%[m]
        fmov.d  xd2, @-%[m]
        fmov.d  xd0, @-%[m]
        fschg
    )"
    : "=m" (*mat)
    : [m] "u" (mat));
}

SHZ_INLINE void shz_xmtrx_store_aligned4_4x4_sh4(float matrix[16]) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    asm volatile(R"(
        frchg
        add     #64, %[mtx]
        fmov.s  fr15, @-%[mtx]
        add     #-32, %[mtx]
        pref    @%[mtx]
        add     #32, %[mtx]
        fmov.s  fr14, @-%[mtx]
        fmov.s  fr13, @-%[mtx]
        fmov.s  fr12, @-%[mtx]
        fmov.s  fr11, @-%[mtx]
        fmov.s  fr10, @-%[mtx]
        fmov.s  fr9, @-%[mtx]
        fmov.s  fr8, @-%[mtx]
        fmov.s  fr7, @-%[mtx]
        fmov.s  fr6, @-%[mtx]
        fmov.s  fr5, @-%[mtx]
        fmov.s  fr4, @-%[mtx]
        fmov.s  fr3, @-%[mtx]
        fmov.s  fr2, @-%[mtx]
        fmov.s  fr1, @-%[mtx]
        fmov.s  fr0, @-%[mtx]
        frchg
    )"
    : "=m" (*((float (*)[16])matrix))
    : [mtx] "r" (matrix));
}

SHZ_INLINE void shz_xmtrx_store_transpose_4x4_sh4(shz_mat4x4_t* matrix) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    asm volatile(R"(
        frchg
        add     #64-4, %[mtx]
        fmov.s  fr15, @%[mtx]
        add     #-32, %[mtx]
        pref    @%[mtx]
        add     #32, %[mtx]
        fmov.s  fr11, @-%[mtx]
        fmov.s  fr7, @-%[mtx]
        fmov.s  fr3, @-%[mtx]
        fmov.s  fr14, @-%[mtx]
        fmov.s  fr10, @-%[mtx]
        fmov.s  fr6, @-%[mtx]
        fmov.s  fr2, @-%[mtx]
        fmov.s  fr13, @-%[mtx]
        fmov.s  fr9, @-%[mtx]
        fmov.s  fr5, @-%[mtx]
        fmov.s  fr1, @-%[mtx]
        fmov.s  fr12, @-%[mtx]
        fmov.s  fr8, @-%[mtx]
        fmov.s  fr4, @-%[mtx]
        fmov.s  fr0, @-%[mtx]
        frchg
    )"
    : [mtx] "+&r" (matrix), "=m" (*matrix));
}

SHZ_INLINE void shz_xmtrx_store_3x4_sh4(shz_mat3x4_t* mat) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    uintptr_t scr = (uintptr_t)mat;

    asm volatile(R"(
        add     #48, %[mat]
        frchg

        fmov.s  fr14, @-%[mat]
        pref    @%[scr]
        fmov.s  fr13, @-%[mat]
        fmov.s  fr12, @-%[mat]

        fmov.s  fr10, @-%[mat]
        fmov.s  fr9,  @-%[mat]
        fmov.s  fr8,  @-%[mat]

        fmov.s  fr6,  @-%[mat]
        fmov.s  fr5,  @-%[mat]
        fmov.s  fr4,  @-%[mat]

        fmov.s  fr2,  @-%[mat]
        fmov.s  fr1,  @-%[mat]
        fmov.s  fr0,  @-%[mat]

        frchg
    )"
    : "=m" (*mat)
    : [mat] "r" (mat), [scr] "r" (scr));
}

SHZ_INLINE void shz_xmtrx_store_transpose_3x4_sh4(shz_mat3x4_t* mat) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    uintptr_t scr = (uintptr_t)mat;

    asm volatile(R"(
        add     #48, %[mat]
        frchg

        fmov.s  fr14, @-%[mat]
        pref    @%[scr]
        fmov.s  fr10, @-%[mat]
        add     #-8, %[mat]

        fmov.s  fr13, @-%[mat]
        fmov.s  fr9,  @-%[mat]
        add     #-8, %[mat]

        fmov.s  fr12, @-%[mat]
        fmov.s  fr8,  @-%[mat]
        add     #32, %[mat]

        fmov.s  fr6,  @-%[mat]
        fmov.s  fr2,  @-%[mat]
        add     #-8, %[mat]

        fmov.s  fr5,  @-%[mat]
        fmov.s  fr1,  @-%[mat]
        add     #-8, %[mat]

        fmov.s  fr4,  @-%[mat]
        fmov.s  fr0,  @-%[mat]

        frchg
    )"
    : "=m" (*mat)
    : [mat] "u" (mat), [scr] "r" (scr));
}

SHZ_INLINE void shz_xmtrx_store_3x3_sh4(shz_mat3x3_t* matrix) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    uintptr_t pref = (uintptr_t)matrix;

    asm volatile(R"(
        add     #36, %[m]
        frchg
        fmov.s  fr10, @-%[m]
        pref    @%[p]
        fmov.s  fr9, @-%[m]
        fmov.s  fr8, @-%[m]

        fmov.s  fr6, @-%[m]
        fmov.s  fr5, @-%[m]
        fmov.s  fr4, @-%[m]

        fmov.s  fr2, @-%[m]
        fmov.s  fr1, @-%[m]
        fmov.s  fr0, @-%[m]
        frchg
    )"
    : "=m" (*matrix)
    : [m] "r" (matrix), [p] "r" (pref));
}

SHZ_INLINE void shz_xmtrx_store_transpose_3x3_sh4(shz_mat3x3_t* matrix) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    uintptr_t pref = (uintptr_t)matrix;

    asm volatile(R"(
        add     #36, %[m]
        frchg
        fmov.s  fr10, @-%[m]
        pref    @%[p]
        fmov.s  fr6, @-%[m]
        fmov.s  fr2, @-%[m]

        fmov.s  fr9, @-%[m]
        fmov.s  fr5, @-%[m]
        fmov.s  fr1, @-%[m]

        fmov.s  fr8, @-%[m]
        fmov.s  fr4, @-%[m]
        fmov.s  fr0, @-%[m]
        frchg
    )"
    : "=m" (*matrix), [m] "+&r" (matrix)
    : [p] "r" (pref));
}

SHZ_INLINE void shz_xmtrx_store_2x2_sh4(shz_mat2x2_t* matrix) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    asm volatile(R"(
        pref    @%[mtx]
        frchg
        fschg

        add     #16, %[mtx]
        fmov.d  dr4, @-%[mtx]
        fmov.d  dr0, @-%[mtx]

        fschg
        frchg
    )"
    : [mtx] "+&r" (matrix), "=m" (*matrix));
}

SHZ_INLINE void shz_xmtrx_init_identity_sh4(void) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    uintptr_t zero;

    asm volatile(R"(
        mov     #0, %[z]
        frchg
        fldi1   fr0
        lds     %[z], fpul
        fldi0   fr1
        float   fpul, fr2
        fldi0   fr3
        float   fpul, fr4
        fldi1   fr5
        float   fpul, fr11
        fldi0   fr6
        float   fpul, fr7
        fldi0   fr8
        float   fpul, fr9
        fldi1   fr10
        float   fpul, fr12
        fldi0   fr13
        float   fpul, fr14
        fldi1   fr15
        frchg
    )"
    : [z] "=r" (zero)
    :
    : "fpul");
}

SHZ_FORCE_INLINE void shz_xmtrx_init_identity_safe_sh4(void) SHZ_NOEXCEPT {
    shz_xmtrx_init_identity_sh4();
}

SHZ_INLINE void shz_xmtrx_init_zero_sh4(void) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    asm volatile(R"(
        frchg
        fldi0   fr0
        fldi0   fr1
        fschg
        fmov    dr0, dr2
        fmov    dr0, dr4
        fmov    dr0, dr6
        fmov    dr0, dr8
        fmov    dr0, dr10
        fmov    dr0, dr12
        fmov    dr0, dr14
        fschg
        frchg
    )");
}

SHZ_FORCE_INLINE void shz_xmtrx_init_one_sh4(void) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    asm volatile(R"(
        frchg
        fldi1   fr0
        fschg
        fldi1   fr1
        fmov    dr0, dr2
        fmov    dr0, dr4
        fmov    dr0, dr6
        fmov    dr0, dr8
        fmov    dr0, dr10
        fmov    dr0, dr12
        frchg
        fmov    xd0, xd14
        fschg
    )");
}

SHZ_INLINE void shz_xmtrx_init_fill_sh4(float value) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    asm volatile(R"(
        flds    %0, fpul
        frchg
        fsts    fpul, fr0
        fmov    fr0, fr1
        fschg
        fmov    dr0, dr2
        fmov    dr0, dr4
        fmov    dr0, dr6
        fmov    dr0, dr8
        fmov    dr0, dr10
        fmov    dr0, dr12
        fmov    dr0, dr14
        fschg
        frchg
    )"
    :
    : "f" (value)
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_init_diagonal_sh4(float x, float y, float z, float w) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float fr4 asm("fr4") = x;
    register float fr5 asm("fr5") = y;
    register float fr6 asm("fr6") = z;
    register float fr7 asm("fr7") = w;
    uintptr_t zero;

    asm volatile(R"(
        mov     #0, %[z]
        frchg
        lds     %[z], fpul
        fschg
        fmov    xd4, dr0
        float   fpul, fr2
        fmov    xd6, dr14
        float   fpul, fr3
        fldi0   fr4
        float   fpul, fr11
        fmov    dr2, dr6
        fmov    dr2, dr8
        fmov    dr2, dr12
        fschg
        fmov    fr1, fr5
        float   fpul, fr1
        fmov    fr14, fr10
        float   fpul, fr14
        frchg
    )"
    : "+f" (fr4), "+f" (fr5), "+f" (fr6), "+f" (fr7),
      [z] "=r" (zero)
    :
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_init_upper_triangular_sh4(float col1, shz_vec2_t col2, shz_vec3_t col3, shz_vec4_t col4) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    asm volatile(R"(
        flds    %[c1], fpul
        frchg
        fsts    fpul, fr0
        fldi0   fr1
        fldi0   fr2
        fldi0   fr3
        fmov.s  @%[c2]+, fr4
        fmov.s  @%[c2]+, fr5
        add     #-8, %[c2]
        fldi0   fr6
        fldi0   fr7
        fmov.s  @%[c3]+, fr8
        fmov.s  @%[c3]+, fr9
        fmov.s  @%[c3]+, fr10
        add     #-12, %[c3]
        fldi0   fr11
        fmov.s  @%[c4]+, fr12
        fmov.s  @%[c4]+, fr13
        fmov.s  @%[c4]+, fr14
        fmov.s  @%[c4]+, fr15
        add     #-16, %[c4]
        frchg
    )"
    :
    : [c2] "u" (&col2), [c3] "u" (&col3), [c4] "u" (&col4),
      [c1] "f" (col1), "m" (col2), "m" (col3), "m" (col4)
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_init_lower_triangular_sh4(shz_vec4_t col1, shz_vec3_t col2, shz_vec2_t col3, float col4) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    asm volatile(R"(
        flds    %[c4], fpul
        frchg
        fmov.s  @%[c1]+, fr0
        fmov.s  @%[c1]+, fr1
        fmov.s  @%[c1]+, fr2
        fmov.s  @%[c1]+, fr3
        add     #-16, %[c1]
        fldi0   fr4
        fmov.s  @%[c2]+, fr5
        fmov.s  @%[c2]+, fr6
        fmov.s  @%[c2]+, fr7
        add     #-12, %[c2]
        fldi0   fr8
        fldi0   fr9
        fmov.s  @%[c3]+, fr10
        fmov.s  @%[c3]+, fr11
        add     #-8, %[c3]
        fldi0   fr12
        fldi0   fr13
        fldi0   fr14
        fsts    fpul, fr15
        frchg
    )"
    :
    : [c1] "u" (&col1), [c2] "u" (&col2), [c3] "u" (&col3),
      [c4] "f" (col4), "m" (col1), "m" (col2), "m" (col3)
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_init_rotation_x_sh4(float x) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    uintptr_t zero;

    x *= SHZ_FSCA_RAD_FACTOR;

    asm volatile(R"(
        ftrc    %[x], fpul
        frchg
        mov     #0, %[z]
        fldi1   fr15
        fsca    fpul, dr0
        lds     %[z], fpul
        float   fpul, fr2
        fldi0   fr3
        float   fpul, fr4
        fmov    fr1, fr5
        float   fpul, fr7
        fmov    fr0, fr6
        float   fpul, fr8
        fmov    fr0, fr9
        float   fpul, fr11
        fneg    fr9
        float   fpul, fr12
        fmov    fr1, fr10
        float   fpul, fr13
        fldi0   fr14
        float   fpul, fr1
        fldi1   fr0
        frchg
    )"
    : [z] "=r" (zero)
    : [x] "f" (x)
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_init_rotation_y_sh4(float y) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    uintptr_t zero;

    y *= SHZ_FSCA_RAD_FACTOR;

    asm volatile(R"(
        ftrc    %[y], fpul
        frchg
        mov     #0, %[z]
        fldi1   fr5
        fsca    fpul, dr8
        lds     %[z], fpul
        fldi0   fr1
        float   fpul, fr3
        fmov    fr8, fr2
        float   fpul, fr4
        fmov    fr9, fr0
        float   fpul, fr6
        fmov    fr9, fr10
        float   fpul, fr7
        fneg    fr2
        float   fpul, fr9
        fldi0   fr11
        fschg
        fmov    dr6, dr12
        frchg
        fmov    xd4, xd14
        fschg
    )"
    : [z] "=r" (zero)
    : [y] "f" (y)
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_init_rotation_z_sh4(float z) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    uintptr_t zero;

    z *= SHZ_FSCA_RAD_FACTOR;

    asm volatile(R"(
        ftrc    %[z], fpul
        frchg
        fldi1   fr15
        mov     #0, %[f]
        fldi1   fr10
        fsca    fpul, dr4
        lds     %[f], fpul
        float   fpul, fr2
        fldi0   fr3
        float   fpul, fr11
        fmov    fr4, fr1
        float   fpul, fr14
        fmov    fr5, fr0
        fschg
        fmov    dr2, dr6
        fmov    dr2, dr8
        fmov    dr2, dr12
        fschg
        fneg    fr4
        frchg
    )"
    : [f] "=r" (zero)
    : [z] "f" (z)
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_init_rotation_x_yz_sh4(float y, float z) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float fr4 asm("fr4") = z;
    register float fr5 asm("fr5") = y;
    uintptr_t zero;

    asm volatile(R"(
        mov     #0, %[z]
        fschg
        lds     %[z], fpul
        frchg
        fmov    xd4, dr8
        fschg
        fmov    fr8, fr5
        float   fpul, fr1
        fmov    fr8, fr10
        fldi0   fr8
        float   fpul, fr2
        fmov    fr9, fr6
        float   fpul, fr3
        fneg    fr6
        float   fpul, fr4
        fldi1   fr0
        float   fpul, fr7
        fldi0   fr11
        float   fpul, fr12
        fldi0   fr13
        float   fpul, fr14
        fldi1   fr15
        frchg
    )"
    : [z] "=r" (zero)
    : "f" (fr4), "f" (fr5)
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_init_rotation_y_xz_sh4(float x, float z) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float fr4 asm("fr4") = z;
    register float fr5 asm("fr5") = x;
    uintptr_t zero;

    asm volatile(R"(
        mov     #0, %[z]
        fschg
        lds     %[z], fpul
        frchg
        fmov    xd4, dr0
        fschg
        fmov    fr1, fr2
        float   fpul, fr1
        fmov    fr2, fr8
        float   fpul, fr3
        fmov    fr0, fr10
        float   fpul, fr9
        fneg    fr2
        float   fpul, fr4
        fldi0   fr11
        float   fpul, fr6
        fldi1   fr5
        fldi0   fr7
        fschg
        fmov    dr4, dr14
        frchg
        fmov    xd6, xd12
        fschg
    )"
    : [z] "=r" (zero)
    : "f" (fr4), "f" (fr5)
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_init_rotation_z_xy_sh4(float x, float y) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float fr4 asm("fr4") = y;
    register float fr5 asm("fr5") = x;
    uintptr_t zero;

    asm volatile(R"(
        mov     #0, %[z]
        fschg
        lds     %[z], fpul
        frchg
        fmov    xd4, dr4
        fschg
        fmov    fr4, fr1
        float   fpul, fr2
        fmov    fr5, fr0
        float   fpul, fr3
        fneg    fr4
        float   fpul, fr11
        fldi1   fr10
        float   fpul, fr14
        fldi1   fr15
        fschg
        fmov    dr2, dr6
        fmov    dr2, dr8
        frchg
        fmov    xd2, xd12
        fschg
    )"
    : [z] "=r" (zero)
    : "f" (fr4), "f" (fr5)
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_init_rotation_zyx_sh4(float zAngle, float yAngle, float xAngle) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float x asm("fr5") = xAngle * SHZ_FSCA_RAD_FACTOR;
    register float y asm("fr4") = yAngle * SHZ_FSCA_RAD_FACTOR;
    register float z asm("fr7") = zAngle * SHZ_FSCA_RAD_FACTOR;
    uintptr_t zero;

    asm volatile(R"(
        fschg
        fmov    dr4, xd12
        frchg
        fmov    xd6, dr14
        fschg
        ftrc    fr13, fpul
        fsca    fpul, dr10
        ftrc    fr12, fpul
        fsca    fpul, dr12
        ftrc    fr15, fpul
        fmov    fr12, fr0
        fsca    fpul, dr2
        mov     #0, %[z]
        fmul    fr10,fr0
        fmov    fr2,fr4
        fmul    fr11,fr4
        fmov    fr3,fr5
        fmul    fr11,fr5
        fmov    fr2,fr8
        fmul    fr10,fr8
        fmov    fr3,fr9
        fmul    fr10,fr9
        fldi1   fr15
        fmac    fr0,fr2,fr5
        fneg    fr4
        fmac    fr0,fr3,fr4
        fmov    fr12,fr0
        fmul    fr11,fr0
        fmov    fr2,fr1
        fmov    fr13,fr6
        fmul    fr13,fr1
        fldi0   fr14
        fmul    fr10,fr6
        fneg    fr9
        fmac    fr0,fr3,fr8
        fmov    fr13,fr10
        fmac    fr0,fr2,fr9
        fmov    fr3,fr0
        lds     %[z], fpul
        fmov    fr12,fr2
        fmul    fr11,fr10
        fldi0   fr7
        fmul    fr13,fr0
        fneg    fr2
        float   fpul, fr3
        fldi0   fr11
        float   fpul, fr12
        fldi0   fr13
        frchg
    )"
    : [z] "=r" (zero)
    : "f" (x), "f" (y), "f" (z)
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_init_rotation_xyz_sh4(float xAngle, float yAngle, float zAngle) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float x asm("fr5") = xAngle * SHZ_FSCA_RAD_FACTOR;
    register float y asm("fr4") = yAngle * SHZ_FSCA_RAD_FACTOR;
    register float z asm("fr7") = zAngle * SHZ_FSCA_RAD_FACTOR;
    uintptr_t zero;

    asm volatile(R"(
        fschg
        fmov    dr4, xd12
        frchg
        fmov    xd6, dr14
        fschg
        ftrc    fr13, fpul
        fsca    fpul, dr10
        ftrc    fr12, fpul
        fsca    fpul, dr12
        ftrc    fr15, fpul
        fsca    fpul, dr14
        mov     #0, %[z]
        fmov    fr12, fr0
        fmul    fr10, fr0
        fmov    fr11, fr1
        fmul    fr14, fr1
        fmov    fr11, fr5
        fmul    fr15, fr5
        lds     %[z], fpul
        fmac    fr0, fr15, fr1
        fneg    fr0
        fmov    fr10, fr6
        fmac    fr0, fr14, fr5
        fmov    fr12, fr0
        fmul    fr11, fr0
        fmov    fr10, fr2
        fmul    fr15, fr6
        fmov    fr13, fr4
        fmul    fr14, fr2
        fmov    fr12, fr8
        fmac    fr0, fr14, fr6
        fneg    fr0
        fmov    fr10, fr9
        fmac    fr0, fr15, fr2
        fmov    fr13, fr0
        fmul    fr14, fr4
        fmov    fr11, fr10
        fmul    fr13, fr9
        fldi0   fr3
        fmul    fr15, fr0
        fneg    fr4
        fmul    fr13, fr10
        fneg    fr9
        float   fpul, fr7
        fldi0   fr11
        float   fpul, fr12
        fldi0   fr13
        float   fpul, fr14
        fldi1   fr15
        frchg
    )"
    : [z] "=r" (zero)
    : "f" (x), "f" (y), "f" (z)
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_init_rotation_zxy_sh4(float zAngle, float xAngle, float yAngle) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float x asm("fr5") = xAngle * SHZ_FSCA_RAD_FACTOR;
    register float y asm("fr4") = yAngle * SHZ_FSCA_RAD_FACTOR;
    register float z asm("fr7") = zAngle * SHZ_FSCA_RAD_FACTOR;
    uintptr_t zero;

    asm volatile(R"(
        fschg
        fmov    dr4, xd12
        frchg
        fmov    xd6, dr14
        fschg
        ftrc    fr13, fpul
        fsca    fpul, dr10
        ftrc    fr12, fpul
        fsca    fpul, dr12
        ftrc    fr15, fpul
        fsca    fpul, dr14
        mov     #0, %[z]
        fmov    fr14, fr0
        fmul    fr10, fr0
        fmov    fr15, fr8
        fmul    fr12, fr8
        fmov    fr15, fr3
        fmul    fr13, fr3
        lds     %[z], fpul
        fmac    fr0, fr13, fr8
        fneg    fr0
        fmov    fr14, fr1
        fmac    fr0, fr12, fr3
        fmov    fr15, fr0
        fmul    fr10, fr0
        fmov    fr14, fr9
        fmul    fr13, fr1
        fmov    fr11, fr2
        fmul    fr12, fr9
        fmov    fr11, fr4
        fmac    fr0, fr12, fr1
        fneg    fr0
        fmov    fr11, fr5
        fmac    fr0, fr13, fr9
        fmov    fr10, fr6
        fmul    fr12, fr2
        fmov    fr11, fr10
        fmul    fr14, fr4
        fmov    fr3, fr0
        fmul    fr15, fr5
        fneg    fr2
        fmul    fr13, fr10
        fneg    fr4
        float   fpul, fr3
        fldi0   fr7
        float   fpul, fr11
        fldi0   fr12
        float   fpul, fr13
        fldi0   fr14
        fldi1   fr15
        frchg
    )"
    : [z] "=r" (zero)
    : "f" (x), "f" (y), "f" (z)
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_init_rotation_yxz_sh4(float yAngle, float xAngle, float zAngle) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float x asm("fr5") = xAngle * SHZ_FSCA_RAD_FACTOR;
    register float y asm("fr4") = yAngle * SHZ_FSCA_RAD_FACTOR;
    register float z asm("fr7") = zAngle * SHZ_FSCA_RAD_FACTOR;
    uintptr_t zero;

    asm volatile(R"(
        fschg
        fmov    dr4, xd12
        frchg
        fmov    xd6, dr14
        fschg
        ftrc    fr13, fpul
        fsca    fpul, dr10
        ftrc    fr12, fpul
        fsca    fpul, dr12
        ftrc    fr15, fpul
        fsca    fpul, dr14
        mov     #0, %[z]
        fmov    fr12, fr0
        fmul    fr10, fr0
        fmov    fr13, fr3
        fmul    fr15, fr3
        fmov    fr13, fr4
        fmul    fr14, fr4
        lds     %[z], fpul
        fmac    fr0, fr14, fr3
        fneg    fr4
        fmov    fr12, fr2
        fmac    fr0, fr15, fr4
        fmov    fr13, fr0
        fmul    fr10, fr0
        fmov    fr12, fr6
        fmul    fr15, fr2
        fmov    fr11, fr1
        fmul    fr14, fr6
        fneg    fr2
        fmac    fr0, fr15, fr6
        fmov    fr11, fr5
        fmac    fr0, fr14, fr2
        fmov    fr11, fr8
        fmul    fr14, fr1
        fmov    fr10, fr9
        fmul    fr15, fr5
        fmov    fr11, fr10
        fmul    fr12, fr8
        fneg    fr9
        fmul    fr13, fr10
        fmov    fr3, fr0
        float   fpul, fr3
        fldi0   fr7
        float   fpul, fr11
        fldi0   fr12
        float   fpul, fr13
        fldi0   fr14
        fldi1   fr15
        frchg
    )"
    : [z] "=r" (zero)
    : "f" (x), "f" (y), "f" (z)
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_init_rotation_yzx_sh4(float yAngle, float zAngle, float xAngle) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float x asm("fr5") = xAngle * SHZ_FSCA_RAD_FACTOR;
    register float y asm("fr4") = yAngle * SHZ_FSCA_RAD_FACTOR;
    register float z asm("fr7") = zAngle * SHZ_FSCA_RAD_FACTOR;
    uintptr_t zero;

    asm volatile(R"(
        fschg
        fmov    dr4, xd12
        frchg
        fmov    xd6, dr14
        fschg
        ftrc    fr13, fpul
        fsca    fpul, dr10
        ftrc    fr12, fpul
        fsca    fpul, dr12
        ftrc    fr15, fpul
        fsca    fpul, dr14
        mov     #0, %[z]
        fmov    fr14, fr0
        fmul    fr11, fr0
        fmov    fr13, fr6
        fmul    fr10, fr6
        fmov    fr10, fr4
        fmul    fr12, fr4
        lds     %[z], fpul
        fmac    fr0, fr12, fr6
        fneg    fr0
        fmov    fr12, fr8
        fmac    fr0, fr13, fr4
        fmov    fr14, fr0
        fmul    fr10, fr0
        fmov    fr15, fr9
        fmul    fr11, fr8
        fmov    fr13, fr3
        fmul    fr10, fr9
        fmov    fr15, fr5
        fmac    fr0, fr13, fr8
        fneg    fr0
        fmov    fr13, fr10
        fmul    fr11, fr5
        fmov    fr14, fr1
        fmul    fr11, fr10
        fmov    fr12, fr2
        fmul    fr15, fr3
        fneg    fr9
        fmac    fr0, fr12, fr10
        fmul    fr15, fr2
        fmov    fr3, fr0
        fneg    fr2
        float   fpul, fr3
        fldi0   fr7
        float   fpul, fr11
        fldi0   fr12
        float   fpul, fr13
        fldi0   fr14
        fldi1   fr15
        frchg
    )"
    : [z] "=r" (zero)
    : "f" (x), "f" (y), "f" (z)
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_init_rotation_x_u16_sh4(uint16_t x) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    uintptr_t zero;

    asm volatile(R"(
        lds     %[x], fpul
        frchg
        mov     #0, %[z]
        fldi1   fr15
        fsca    fpul, dr0
        lds     %[z], fpul
        float   fpul, fr2
        fldi0   fr3
        float   fpul, fr4
        fmov    fr1, fr5
        float   fpul, fr7
        fmov    fr0, fr6
        float   fpul, fr8
        fmov    fr0, fr9
        float   fpul, fr11
        fneg    fr9
        float   fpul, fr12
        fmov    fr1, fr10
        float   fpul, fr13
        fldi0   fr14
        float   fpul, fr1
        fldi1   fr0
        frchg
    )"
    : [z] "=r" (zero)
    : [x] "r" (x)
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_init_rotation_y_u16_sh4(uint16_t y) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    uintptr_t zero;

    asm volatile(R"(
        lds     %[y], fpul
        frchg
        mov     #0, %[z]
        fldi1   fr5
        fsca    fpul, dr8
        lds     %[z], fpul
        fldi0   fr1
        float   fpul, fr3
        fmov    fr8, fr2
        float   fpul, fr4
        fmov    fr9, fr0
        float   fpul, fr6
        fmov    fr9, fr10
        float   fpul, fr7
        fneg    fr2
        float   fpul, fr9
        fldi0   fr11
        fschg
        fmov    dr6, dr12
        frchg
        fmov    xd4, xd14
        fschg
    )"
    : [z] "=r" (zero)
    : [y] "r" (y)
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_init_rotation_z_u16_sh4(uint16_t z) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    uintptr_t zero;

    asm volatile(R"(
        lds     %[z], fpul
        frchg
        fldi1   fr15
        mov     #0, %[f]
        fldi1   fr10
        fsca    fpul, dr4
        lds     %[f], fpul
        float   fpul, fr2
        fldi0   fr3
        float   fpul, fr11
        fmov    fr4, fr1
        float   fpul, fr14
        fmov    fr5, fr0
        fschg
        fmov    dr2, dr6
        fmov    dr2, dr8
        fmov    dr2, dr12
        fschg
        fneg    fr4
        frchg
    )"
    : [f] "=r" (zero)
    : [z] "r" (z)
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_init_rotation_zyx_u16_sh4(uint16_t zAngle, uint16_t yAngle, uint16_t xAngle) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    uintptr_t zero;

    asm volatile(R"(
        frchg
        lds     %[x], fpul
        fsca    fpul, dr10
        lds     %[y], fpul
        fsca    fpul, dr12
        lds     %[z], fpul
        fmov    fr12, fr0
        fsca    fpul, dr2
        mov     #0, %[f]
        fmul    fr10,fr0
        fmov    fr2,fr4
        fmul    fr11,fr4
        fmov    fr3,fr5
        fmul    fr11,fr5
        fmov    fr2,fr8
        fmul    fr10,fr8
        fmov    fr3,fr9
        fmul    fr10,fr9
        fldi1   fr15
        fmac    fr0,fr2,fr5
        fneg    fr4
        fmac    fr0,fr3,fr4
        fmov    fr12,fr0
        fmul    fr11,fr0
        fmov    fr2,fr1
        fmov    fr13,fr6
        fmul    fr13,fr1
        fldi0   fr14
        fmul    fr10,fr6
        fneg    fr9
        fmac    fr0,fr3,fr8
        fmov    fr13,fr10
        fmac    fr0,fr2,fr9
        fmov    fr3,fr0
        lds     %[f], fpul
        fmov    fr12,fr2
        fmul    fr11,fr10
        fldi0   fr7
        fmul    fr13,fr0
        fneg    fr2
        float   fpul, fr3
        fldi0   fr11
        float   fpul, fr12
        fldi0   fr13
        frchg
    )"
    : [f] "=r" (zero)
    : [x] "r" (xAngle), [y] "r" (yAngle), [z] "r" (zAngle)
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_init_rotation_xyz_u16_sh4(uint16_t xAngle, uint16_t yAngle, uint16_t zAngle) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    uintptr_t zero;

    asm volatile(R"(
        frchg
        lds     %[x], fpul
        fsca    fpul, dr10
        lds     %[y], fpul
        fsca    fpul, dr12
        lds     %[z], fpul
        fsca    fpul, dr14
        mov     #0, %[f]
        fmov    fr12, fr0
        fmul    fr10, fr0
        fmov    fr11, fr1
        fmul    fr14, fr1
        fmov    fr11, fr5
        fmul    fr15, fr5
        lds     %[f], fpul
        fmac    fr0, fr15, fr1
        fneg    fr0
        fmov    fr10, fr6
        fmac    fr0, fr14, fr5
        fmov    fr12, fr0
        fmul    fr11, fr0
        fmov    fr10, fr2
        fmul    fr15, fr6
        fmov    fr13, fr4
        fmul    fr14, fr2
        fmov    fr12, fr8
        fmac    fr0, fr14, fr6
        fneg    fr0
        fmov    fr10, fr9
        fmac    fr0, fr15, fr2
        fmov    fr13, fr0
        fmul    fr14, fr4
        fmov    fr11, fr10
        fmul    fr13, fr9
        fldi0   fr3
        fmul    fr15, fr0
        fneg    fr4
        fmul    fr13, fr10
        fneg    fr9
        float   fpul, fr7
        fldi0   fr11
        float   fpul, fr12
        fldi0   fr13
        float   fpul, fr14
        fldi1   fr15
        frchg
    )"
    : [f] "=r" (zero)
    : [x] "r" (xAngle), [y] "r" (yAngle), [z] "r" (zAngle)
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_init_rotation_zxy_u16_sh4(uint16_t zAngle, uint16_t xAngle, uint16_t yAngle) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    uintptr_t zero;

    asm volatile(R"(
        frchg
        lds     %[x], fpul
        fsca    fpul, dr10
        lds     %[y], fpul
        fsca    fpul, dr12
        lds     %[z], fpul
        fsca    fpul, dr14
        mov     #0, %[f]
        fmov    fr14, fr0
        fmul    fr10, fr0
        fmov    fr15, fr8
        fmul    fr12, fr8
        fmov    fr15, fr3
        fmul    fr13, fr3
        lds     %[f], fpul
        fmac    fr0, fr13, fr8
        fneg    fr0
        fmov    fr14, fr1
        fmac    fr0, fr12, fr3
        fmov    fr15, fr0
        fmul    fr10, fr0
        fmov    fr14, fr9
        fmul    fr13, fr1
        fmov    fr11, fr2
        fmul    fr12, fr9
        fmov    fr11, fr4
        fmac    fr0, fr12, fr1
        fneg    fr0
        fmov    fr11, fr5
        fmac    fr0, fr13, fr9
        fmov    fr10, fr6
        fmul    fr12, fr2
        fmov    fr11, fr10
        fmul    fr14, fr4
        fmov    fr3, fr0
        fmul    fr15, fr5
        fneg    fr2
        fmul    fr13, fr10
        fneg    fr4
        float   fpul, fr3
        fldi0   fr7
        float   fpul, fr11
        fldi0   fr12
        float   fpul, fr13
        fldi0   fr14
        fldi1   fr15
        frchg
    )"
    : [f] "=r" (zero)
    : [x] "r" (xAngle), [y] "r" (yAngle), [z] "r" (zAngle)
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_init_rotation_yxz_u16_sh4(uint16_t yAngle, uint16_t xAngle, uint16_t zAngle) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    uintptr_t zero;

    asm volatile(R"(
        frchg
        lds     %[x], fpul
        fsca    fpul, dr10
        lds     %[y], fpul
        fsca    fpul, dr12
        lds     %[z], fpul
        fsca    fpul, dr14
        mov     #0, %[f]
        fmov    fr12, fr0
        fmul    fr10, fr0
        fmov    fr13, fr3
        fmul    fr15, fr3
        fmov    fr13, fr4
        fmul    fr14, fr4
        lds     %[f], fpul
        fmac    fr0, fr14, fr3
        fneg    fr4
        fmov    fr12, fr2
        fmac    fr0, fr15, fr4
        fmov    fr13, fr0
        fmul    fr10, fr0
        fmov    fr12, fr6
        fmul    fr15, fr2
        fmov    fr11, fr1
        fmul    fr14, fr6
        fneg    fr2
        fmac    fr0, fr15, fr6
        fmov    fr11, fr5
        fmac    fr0, fr14, fr2
        fmov    fr11, fr8
        fmul    fr14, fr1
        fmov    fr10, fr9
        fmul    fr15, fr5
        fmov    fr11, fr10
        fmul    fr12, fr8
        fneg    fr9
        fmul    fr13, fr10
        fmov    fr3, fr0
        float   fpul, fr3
        fldi0   fr7
        float   fpul, fr11
        fldi0   fr12
        float   fpul, fr13
        fldi0   fr14
        fldi1   fr15
        frchg
    )"
    : [f] "=r" (zero)
    : [x] "r" (xAngle), [y] "r" (yAngle), [z] "r" (zAngle)
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_init_rotation_yzx_u16_sh4(uint16_t yAngle, uint16_t zAngle, uint16_t xAngle) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    uintptr_t zero;

    asm volatile(R"(
        frchg
        lds     %[x], fpul
        fsca    fpul, dr10
        lds     %[y], fpul
        fsca    fpul, dr12
        lds     %[z], fpul
        fsca    fpul, dr14
        mov     #0, %[f]
        fmov    fr14, fr0
        fmul    fr11, fr0
        fmov    fr13, fr6
        fmul    fr10, fr6
        fmov    fr10, fr4
        fmul    fr12, fr4
        lds     %[f], fpul
        fmac    fr0, fr12, fr6
        fneg    fr0
        fmov    fr12, fr8
        fmac    fr0, fr13, fr4
        fmov    fr14, fr0
        fmul    fr10, fr0
        fmov    fr15, fr9
        fmul    fr11, fr8
        fmov    fr13, fr3
        fmul    fr10, fr9
        fmov    fr15, fr5
        fmac    fr0, fr13, fr8
        fneg    fr0
        fmov    fr13, fr10
        fmul    fr11, fr5
        fmov    fr14, fr1
        fmul    fr11, fr10
        fmov    fr12, fr2
        fmul    fr15, fr3
        fneg    fr9
        fmac    fr0, fr12, fr10
        fmul    fr15, fr2
        fmov    fr3, fr0
        fneg    fr2
        float   fpul, fr3
        fldi0   fr7
        float   fpul, fr11
        fldi0   fr12
        float   fpul, fr13
        fldi0   fr14
        fldi1   fr15
        frchg
    )"
    : [f] "=r" (zero)
    : [x] "r" (xAngle), [y] "r" (yAngle), [z] "r" (zAngle)
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_rotate_zyx_sh4(float zAngle, float yAngle, float xAngle) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float x asm("fr5") = xAngle * SHZ_FSCA_RAD_FACTOR;
    register float y asm("fr4") = yAngle * SHZ_FSCA_RAD_FACTOR;
    register float z asm("fr7") = zAngle * SHZ_FSCA_RAD_FACTOR;

    asm volatile(R"(
        ftrc    fr5, fpul
        fsca    fpul, dr10
        ftrc    fr4, fpul
        fsca    fpul, dr12
        ftrc    fr7, fpul
        fmov    fr12, fr0
        fsca    fpul, dr2
        fmul    fr10, fr0
        fmov    fr2, fr4
        fmul    fr11, fr4
        fmov    fr3, fr5
        fmul    fr11, fr5
        fmov    fr2, fr8
        fmul    fr10, fr8
        fmov    fr3, fr9
        fmul    fr10, fr9
        fldi0   fr7
        fmac    fr0, fr2, fr5
        fneg    fr4
        fmac    fr0, fr3, fr4
        fmov    fr12, fr0
        fmul    fr11, fr0
        fmov    fr2, fr1
        fmul    fr13, fr1
        fmov    fr13, fr6
        fmul    fr10, fr6
        fneg    fr9
        fmac    fr0, fr3, fr8
        fmov    fr13, fr10
        fmac    fr0, fr2, fr9
        fmov    fr3, fr0
        fmul    fr11, fr10
        fmov    fr12, fr2
        fmul    fr13, fr0
        fneg    fr2
        ftrv    xmtrx, fv4
        fldi0   fr3
        fschg
        fldi0   fr11
        ftrv    xmtrx, fv0
        fmov    xd12, dr12
        ftrv    xmtrx, fv8
        fmov    xd14, dr14
        fschg
        frchg

    )"
    : "+f" (x), "+f" (y), "+f" (z)
    :
    : "fr0", "fr1", "fr2", "fr3", "fr6", "fr8", "fr9",
      "fr10", "fr11", "fr12", "fr13", "fr14", "fr15",
      "fpul");
}

SHZ_INLINE void shz_xmtrx_rotate_xyz_sh4(float xAngle, float yAngle, float zAngle) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float x asm("fr5") = xAngle * SHZ_FSCA_RAD_FACTOR;
    register float y asm("fr4") = yAngle * SHZ_FSCA_RAD_FACTOR;
    register float z asm("fr7") = zAngle * SHZ_FSCA_RAD_FACTOR;

    asm volatile(R"(
        ftrc    fr5, fpul
        fsca    fpul, dr10
        ftrc    fr4, fpul
        fsca    fpul, dr12
        ftrc    fr7, fpul
        fsca    fpul, dr14
        fmov    fr12, fr0
        fmul    fr10, fr0
        fmov    fr11, fr1
        fmul    fr14, fr1
        fmov    fr11, fr5
        fmul    fr15, fr5
        fldi0   fr7
        fmac    fr0, fr15, fr1
        fneg    fr0
        fmov    fr10, fr6
        fmac    fr0, fr14, fr5
        fmov    fr12, fr0
        fmul    fr11, fr0
        fmov    fr10, fr2
        fmul    fr15, fr6
        fmov    fr13, fr4
        fmul    fr14, fr2
        fmov    fr12, fr8
        fmac    fr0, fr14, fr6
        fneg    fr0
        fmov    fr10, fr9
        fmac    fr0, fr15, fr2
        fmov    fr13, fr0
        fmul    fr14, fr4
        fmov    fr11, fr10
        fmul    fr13, fr9
        fmul    fr15, fr0
        fneg    fr4
        fmul    fr13, fr10
        fneg    fr9
        ftrv    xmtrx, fv4
        fldi0   fr3
        fschg
        fldi0   fr11
        ftrv    xmtrx, fv0
        fmov    xd12, dr12
        ftrv    xmtrx, fv8
        fmov    xd14, dr14
        fschg
        frchg
    )"
    : "+f" (x), "+f" (y), "+f" (z)
    :
    : "fr0", "fr1", "fr2", "fr3", "fr6", "fr8", "fr9",
      "fr10", "fr11", "fr12", "fr13", "fr14", "fr15",
      "fpul");
}

SHZ_INLINE void shz_xmtrx_rotate_zxy_sh4(float zAngle, float xAngle, float yAngle) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float x asm("fr5") = xAngle * SHZ_FSCA_RAD_FACTOR;
    register float y asm("fr4") = yAngle * SHZ_FSCA_RAD_FACTOR;
    register float z asm("fr7") = zAngle * SHZ_FSCA_RAD_FACTOR;

    asm volatile(R"(
        ftrc    fr5, fpul
        fsca    fpul, dr10
        ftrc    fr4, fpul
        fsca    fpul, dr12
        ftrc    fr7, fpul
        fsca    fpul, dr14
        fmov    fr14, fr0
        fmul    fr10, fr0
        fmov    fr15, fr8
        fmul    fr12, fr8
        fmov    fr15, fr3
        fmul    fr13, fr3
        fldi0   fr7
        fmac    fr0, fr13, fr8
        fneg    fr0
        fmov    fr14, fr1
        fmac    fr0, fr12, fr3
        fmov    fr15, fr0
        fmul    fr10, fr0
        fmov    fr14, fr9
        fmul    fr13, fr1
        fmov    fr11, fr2
        fmul    fr12, fr9
        fmov    fr11, fr4
        fmac    fr0, fr12, fr1
        fneg    fr0
        fmov    fr11, fr5
        fmac    fr0, fr13, fr9
        fmov    fr10, fr6
        fmul    fr12, fr2
        fmov    fr11, fr10
        fmul    fr14, fr4
        fmov    fr3, fr0
        fmul    fr15, fr5
        fneg    fr2
        fmul    fr13, fr10
        fneg    fr4
        ftrv    xmtrx, fv4
        fldi0   fr3
        fschg
        fldi0   fr11
        ftrv    xmtrx, fv0
        fmov    xd12, dr12
        ftrv    xmtrx, fv8
        fmov    xd14, dr14
        fschg
        frchg
    )"
    : "+f" (x), "+f" (y), "+f" (z)
    :
    : "fr0", "fr1", "fr2", "fr3", "fr6", "fr8", "fr9",
      "fr10", "fr11", "fr12", "fr13", "fr14", "fr15",
      "fpul");
}

SHZ_INLINE void shz_xmtrx_rotate_yxz_sh4(float yAngle, float xAngle, float zAngle) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float x asm("fr5") = xAngle * SHZ_FSCA_RAD_FACTOR;
    register float y asm("fr4") = yAngle * SHZ_FSCA_RAD_FACTOR;
    register float z asm("fr7") = zAngle * SHZ_FSCA_RAD_FACTOR;

    asm volatile(R"(
        ftrc    fr5, fpul
        fsca    fpul, dr10
        ftrc    fr4, fpul
        fsca    fpul, dr12
        ftrc    fr7, fpul
        fsca    fpul, dr14
        fmov    fr12, fr0
        fmul    fr10, fr0
        fmov    fr13, fr3
        fmul    fr15, fr3
        fmov    fr13, fr4
        fmul    fr14, fr4
        fldi0   fr7
        fmac    fr0, fr14, fr3
        fneg    fr4
        fmov    fr12, fr2
        fmac    fr0, fr15, fr4
        fmov    fr13, fr0
        fmul    fr10, fr0
        fmov    fr12, fr6
        fmul    fr15, fr2
        fmov    fr11, fr1
        fmul    fr14, fr6
        fneg    fr2
        fmac    fr0, fr15, fr6
        fmov    fr11, fr5
        fmac    fr0, fr14, fr2
        fmov    fr11, fr8
        fmul    fr14, fr1
        fmov    fr10, fr9
        fmul    fr15, fr5
        fmov    fr11, fr10
        fmul    fr12, fr8
        fneg    fr9
        fmul    fr13, fr10
        fmov    fr3, fr0
        ftrv    xmtrx, fv4
        fldi0   fr3
        fschg
        fldi0   fr11
        ftrv    xmtrx, fv0
        fmov    xd12, dr12
        ftrv    xmtrx, fv8
        fmov    xd14, dr14
        fschg
        frchg
    )"
    : "+f" (x), "+f" (y), "+f" (z)
    :
    : "fr0", "fr1", "fr2", "fr3", "fr6", "fr8", "fr9",
      "fr10", "fr11", "fr12", "fr13", "fr14", "fr15",
      "fpul");
}

SHZ_INLINE void shz_xmtrx_rotate_yzx_sh4(float yAngle, float zAngle, float xAngle) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float x asm("fr5") = xAngle * SHZ_FSCA_RAD_FACTOR;
    register float y asm("fr4") = yAngle * SHZ_FSCA_RAD_FACTOR;
    register float z asm("fr7") = zAngle * SHZ_FSCA_RAD_FACTOR;

    asm volatile(R"(
        ftrc    fr5, fpul
        fsca    fpul, dr10
        ftrc    fr4, fpul
        fsca    fpul, dr12
        ftrc    fr7, fpul
        fsca    fpul, dr14
        fmov    fr14, fr0
        fmul    fr11, fr0
        fmov    fr13, fr6
        fmul    fr10, fr6
        fmov    fr10, fr4
        fmul    fr12, fr4
        fldi0   fr7
        fmac    fr0, fr12, fr6
        fneg    fr0
        fmov    fr12, fr8
        fmac    fr0, fr13, fr4
        fmov    fr14, fr0
        fmul    fr10, fr0
        fmov    fr15, fr9
        fmul    fr11, fr8
        fmov    fr13, fr3
        fmul    fr10, fr9
        fmov    fr15, fr5
        fmac    fr0, fr13, fr8
        fneg    fr0
        fmov    fr13, fr10
        fmul    fr11, fr5
        fmov    fr14, fr1
        fmul    fr11, fr10
        fmov    fr12, fr2
        fmul    fr15, fr3
        fneg    fr9
        fmac    fr0, fr12, fr10
        fmul    fr15, fr2
        fmov    fr3, fr0
        fneg    fr2
        ftrv    xmtrx, fv4
        fldi0   fr3
        fschg
        fldi0   fr11
        ftrv    xmtrx, fv0
        fmov    xd12, dr12
        ftrv    xmtrx, fv8
        fmov    xd14, dr14
        fschg
        frchg
    )"
    : "+f" (x), "+f" (y), "+f" (z)
    :
    : "fr0", "fr1", "fr2", "fr3", "fr6", "fr8", "fr9",
      "fr10", "fr11", "fr12", "fr13", "fr14", "fr15",
      "fpul");
}

SHZ_INLINE void shz_xmtrx_rotate_zyx_u16_sh4(uint16_t zAngle, uint16_t yAngle, uint16_t xAngle) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    asm volatile(R"(
        lds     %[x], fpul
        fsca    fpul, dr10
        lds     %[y], fpul
        fsca    fpul, dr12
        lds     %[z], fpul
        fmov    fr12, fr0
        fsca    fpul, dr2
        fmul    fr10, fr0
        fmov    fr2, fr4
        fmul    fr11, fr4
        fmov    fr3, fr5
        fmul    fr11, fr5
        fmov    fr2, fr8
        fmul    fr10, fr8
        fmov    fr3, fr9
        fmul    fr10, fr9
        fldi0   fr7
        fmac    fr0, fr2, fr5
        fneg    fr4
        fmac    fr0, fr3, fr4
        fmov    fr12, fr0
        fmul    fr11, fr0
        fmov    fr2, fr1
        fmul    fr13, fr1
        fmov    fr13, fr6
        fmul    fr10, fr6
        fneg    fr9
        fmac    fr0, fr3, fr8
        fmov    fr13, fr10
        fmac    fr0, fr2, fr9
        fmov    fr3, fr0
        fmul    fr11, fr10
        fmov    fr12, fr2
        fmul    fr13, fr0
        fneg    fr2
        ftrv    xmtrx, fv4
        fldi0   fr3
        fschg
        fldi0   fr11
        ftrv    xmtrx, fv0
        fmov    xd12, dr12
        ftrv    xmtrx, fv8
        fmov    xd14, dr14
        fschg
        frchg
    )"
    :
    : [x] "r" (xAngle), [y] "r" (yAngle), [z] "r" (zAngle)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15",
      "fpul");
}

SHZ_INLINE void shz_xmtrx_rotate_xyz_u16_sh4(uint16_t xAngle, uint16_t yAngle, uint16_t zAngle) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    asm volatile(R"(
        lds     %[x], fpul
        fsca    fpul, dr10
        lds     %[y], fpul
        fsca    fpul, dr12
        lds     %[z], fpul
        fsca    fpul, dr14
        fmov    fr12, fr0
        fmul    fr10, fr0
        fmov    fr11, fr1
        fmul    fr14, fr1
        fmov    fr11, fr5
        fmul    fr15, fr5
        fldi0   fr7
        fmac    fr0, fr15, fr1
        fneg    fr0
        fmov    fr10, fr6
        fmac    fr0, fr14, fr5
        fmov    fr12, fr0
        fmul    fr11, fr0
        fmov    fr10, fr2
        fmul    fr15, fr6
        fmov    fr13, fr4
        fmul    fr14, fr2
        fmov    fr12, fr8
        fmac    fr0, fr14, fr6
        fneg    fr0
        fmov    fr10, fr9
        fmac    fr0, fr15, fr2
        fmov    fr13, fr0
        fmul    fr14, fr4
        fmov    fr11, fr10
        fmul    fr13, fr9
        fmul    fr15, fr0
        fneg    fr4
        fmul    fr13, fr10
        fneg    fr9
        ftrv    xmtrx, fv4
        fldi0   fr3
        fschg
        fldi0   fr11
        ftrv    xmtrx, fv0
        fmov    xd12, dr12
        ftrv    xmtrx, fv8
        fmov    xd14, dr14
        fschg
        frchg
    )"
    :
    : [x] "r" (xAngle), [y] "r" (yAngle), [z] "r" (zAngle)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15",
      "fpul");
}

SHZ_INLINE void shz_xmtrx_rotate_zxy_u16_sh4(uint16_t zAngle, uint16_t xAngle, uint16_t yAngle) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    asm volatile(R"(
        lds     %[x], fpul
        fsca    fpul, dr10
        lds     %[y], fpul
        fsca    fpul, dr12
        lds     %[z], fpul
        fsca    fpul, dr14
        fmov    fr14, fr0
        fmul    fr10, fr0
        fmov    fr15, fr8
        fmul    fr12, fr8
        fmov    fr15, fr3
        fmul    fr13, fr3
        fldi0   fr7
        fmac    fr0, fr13, fr8
        fneg    fr0
        fmov    fr14, fr1
        fmac    fr0, fr12, fr3
        fmov    fr15, fr0
        fmul    fr10, fr0
        fmov    fr14, fr9
        fmul    fr13, fr1
        fmov    fr11, fr2
        fmul    fr12, fr9
        fmov    fr11, fr4
        fmac    fr0, fr12, fr1
        fneg    fr0
        fmov    fr11, fr5
        fmac    fr0, fr13, fr9
        fmov    fr10, fr6
        fmul    fr12, fr2
        fmov    fr11, fr10
        fmul    fr14, fr4
        fmov    fr3, fr0
        fmul    fr15, fr5
        fneg    fr2
        fmul    fr13, fr10
        fneg    fr4
        ftrv    xmtrx, fv4
        fldi0   fr3
        fschg
        fldi0   fr11
        ftrv    xmtrx, fv0
        fmov    xd12, dr12
        ftrv    xmtrx, fv8
        fmov    xd14, dr14
        fschg
        frchg
    )"
    :
    : [x] "r" (xAngle), [y] "r" (yAngle), [z] "r" (zAngle)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15",
      "fpul");
}

SHZ_INLINE void shz_xmtrx_rotate_yxz_u16_sh4(uint16_t yAngle, uint16_t xAngle, uint16_t zAngle) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    asm volatile(R"(
        lds     %[x], fpul
        fsca    fpul, dr10
        lds     %[y], fpul
        fsca    fpul, dr12
        lds     %[z], fpul
        fsca    fpul, dr14
        fmov    fr12, fr0
        fmul    fr10, fr0
        fmov    fr13, fr3
        fmul    fr15, fr3
        fmov    fr13, fr4
        fmul    fr14, fr4
        fldi0   fr7
        fmac    fr0, fr14, fr3
        fneg    fr4
        fmov    fr12, fr2
        fmac    fr0, fr15, fr4
        fmov    fr13, fr0
        fmul    fr10, fr0
        fmov    fr12, fr6
        fmul    fr15, fr2
        fmov    fr11, fr1
        fmul    fr14, fr6
        fneg    fr2
        fmac    fr0, fr15, fr6
        fmov    fr11, fr5
        fmac    fr0, fr14, fr2
        fmov    fr11, fr8
        fmul    fr14, fr1
        fmov    fr10, fr9
        fmul    fr15, fr5
        fmov    fr11, fr10
        fmul    fr12, fr8
        fneg    fr9
        fmul    fr13, fr10
        fmov    fr3, fr0
        ftrv    xmtrx, fv4
        fldi0   fr3
        fschg
        fldi0   fr11
        ftrv    xmtrx, fv0
        fmov    xd12, dr12
        ftrv    xmtrx, fv8
        fmov    xd14, dr14
        fschg
        frchg
    )"
    :
    : [x] "r" (xAngle), [y] "r" (yAngle), [z] "r" (zAngle)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15",
      "fpul");
}

SHZ_INLINE void shz_xmtrx_rotate_yzx_u16_sh4(uint16_t yAngle, uint16_t zAngle, uint16_t xAngle) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    asm volatile(R"(
        lds     %[x], fpul
        fsca    fpul, dr10
        lds     %[y], fpul
        fsca    fpul, dr12
        lds     %[z], fpul
        fsca    fpul, dr14
        fmov    fr14, fr0
        fmul    fr11, fr0
        fmov    fr13, fr6
        fmul    fr10, fr6
        fmov    fr10, fr4
        fmul    fr12, fr4
        fldi0   fr7
        fmac    fr0, fr12, fr6
        fneg    fr0
        fmov    fr12, fr8
        fmac    fr0, fr13, fr4
        fmov    fr14, fr0
        fmul    fr10, fr0
        fmov    fr15, fr9
        fmul    fr11, fr8
        fmov    fr13, fr3
        fmul    fr10, fr9
        fmov    fr15, fr5
        fmac    fr0, fr13, fr8
        fneg    fr0
        fmov    fr13, fr10
        fmul    fr11, fr5
        fmov    fr14, fr1
        fmul    fr11, fr10
        fmov    fr12, fr2
        fmul    fr15, fr3
        fneg    fr9
        fmac    fr0, fr12, fr10
        fmul    fr15, fr2
        fmov    fr3, fr0
        fneg    fr2
        ftrv    xmtrx, fv4
        fldi0   fr3
        fschg
        fldi0   fr11
        ftrv    xmtrx, fv0
        fmov    xd12, dr12
        ftrv    xmtrx, fv8
        fmov    xd14, dr14
        fschg
        frchg
    )"
    :
    : [x] "r" (xAngle), [y] "r" (yAngle), [z] "r" (zAngle)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15",
      "fpul");
}

/* TRS builds the scaled rotation in FV0/FV4/FV8 and (pos, 1) in FV12.
   Both angle formats enter each shared sequence with sine/cosine pairs
   for X and Y in DR10 and DR12, and the Z angle in FPUL. */
#define SHZ_TRS_XYZ_ R"(
        fsca    fpul, dr14
        fmov    fr12, fr0
        fmul    fr10, fr0
        fmov    fr11, fr1
        fmul    fr14, fr1
        fmov    fr11, fr5
        fmul    fr15, fr5
        fldi0   fr7
        fmac    fr0, fr15, fr1
        fneg    fr0
        fmov    fr10, fr6
        fmac    fr0, fr14, fr5
        fmov    fr12, fr0
        fmul    fr11, fr0
        fmov    fr10, fr2
        fmul    fr15, fr6
        fmov    fr13, fr4
        fmul    fr14, fr2
        fmov    fr12, fr8
        fmac    fr0, fr14, fr6
        fneg    fr0
        fmov    fr10, fr9
        fmac    fr0, fr15, fr2
        fmov.s  @%[s]+, fr12
        fmov    fr13, fr0
        fmul    fr14, fr4
        fmov    fr11, fr10
        fmul    fr13, fr9
        fmov.s  @%[s]+, fr14
        fmul    fr15, fr0
        fneg    fr4
        fmul    fr13, fr10
        fmov.s  @%[s], fr15
        fneg    fr9
        fmul    fr12, fr1
        fldi0   fr3
        fmul    fr12, fr2
        fldi0   fr11
        fmul    fr12, fr0
        fmul    fr14, fr5
        fmov.s  @%[p]+, fr12
        fmul    fr14, fr6
        fmov.s  @%[p]+, fr13
        fmul    fr14, fr4
        fmul    fr15, fr8
        fmov.s  @%[p], fr14
        fmul    fr15, fr9
        fmul    fr15, fr10
        ftrv    xmtrx, fv0
        fldi1   fr15
        ftrv    xmtrx, fv4
        ftrv    xmtrx, fv8
        ftrv    xmtrx, fv12
        frchg
    )"

SHZ_INLINE void shz_xmtrx_trs_xyz_sh4(const shz_vec3_t* pos, float xAngle, float yAngle, float zAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float x asm("fr5") = xAngle * SHZ_FSCA_RAD_FACTOR;
    register float y asm("fr4") = yAngle * SHZ_FSCA_RAD_FACTOR;
    register float z asm("fr7") = zAngle * SHZ_FSCA_RAD_FACTOR;
    const float* p = pos->e;
    const float* s = scale->e;

    asm volatile(R"(
        ftrc    fr5, fpul
        fsca    fpul, dr10
        ftrc    fr4, fpul
        fsca    fpul, dr12
        ftrc    fr7, fpul
    )" SHZ_TRS_XYZ_
    : "+f" (x), "+f" (y), "+f" (z), [p] "+&r" (p), [s] "+&r" (s)
    : "m" (*pos), "m" (*scale)
    : "fr0", "fr1", "fr2", "fr3", "fr6", "fr8", "fr9",
      "fr10", "fr11", "fr12", "fr13", "fr14", "fr15",
      "fpul");
}

SHZ_INLINE void shz_xmtrx_trs_xyz_u16_sh4(const shz_vec3_t* pos, uint16_t xAngle, uint16_t yAngle, uint16_t zAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    const float* p = pos->e;
    const float* s = scale->e;

    asm volatile(R"(
        lds     %[x], fpul
        fsca    fpul, dr10
        lds     %[y], fpul
        fsca    fpul, dr12
        lds     %[z], fpul
    )" SHZ_TRS_XYZ_
    : [p] "+&r" (p), [s] "+&r" (s)
    : [x] "r" (xAngle), [y] "r" (yAngle), [z] "r" (zAngle),
      "m" (*pos), "m" (*scale)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15",
      "fpul");
}

#undef SHZ_TRS_XYZ_

#define SHZ_TRS_ZYX_ R"(
        fmov.s  @%[s]+, fr14
        fsca    fpul, dr2
        fmov.s  @%[s]+, fr15
        fmov    fr12, fr0
        fmul    fr10, fr0
        fmov    fr2, fr4
        fmul    fr11, fr4
        fmov    fr3, fr5
        fmul    fr11, fr5
        fmov    fr2, fr8
        fmul    fr10, fr8
        fmov    fr3, fr9
        fmul    fr10, fr9
        fmov.s  @%[s], fr7
        fmac    fr0, fr2, fr5
        fneg    fr4
        fmac    fr0, fr3, fr4
        fmov    fr12, fr0
        fmul    fr11, fr0
        fmov    fr13, fr6
        fmul    fr10, fr6
        fmov    fr13, fr10
        fmul    fr11, fr10
        fneg    fr9
        fmac    fr0, fr3, fr8
        fmov    fr2, fr1
        fmac    fr0, fr2, fr9
        fmov    fr3, fr0
        fmul    fr14, fr13
        fmov    fr12, fr2
        fmul    fr15, fr4
        fmov.s  @%[p]+, fr12
        fmul    fr15, fr5
        fneg    fr2
        fmul    fr15, fr6
        fldi1   fr15
        fmul    fr14, fr2
        fldi0   fr3
        fmul    fr7, fr8
        fldi0   fr11
        fmul    fr7, fr9
        fmul    fr7, fr10
        fmul    fr13, fr0
        fldi0   fr7
        fmul    fr13, fr1
        ftrv    xmtrx, fv4
        fmov.s  @%[p]+, fr13
        ftrv    xmtrx, fv8
        fmov.s  @%[p], fr14
        ftrv    xmtrx, fv0
        ftrv    xmtrx, fv12
        frchg
    )"

SHZ_INLINE void shz_xmtrx_trs_zyx_sh4(const shz_vec3_t* pos, float zAngle, float yAngle, float xAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float x asm("fr5") = xAngle * SHZ_FSCA_RAD_FACTOR;
    register float y asm("fr4") = yAngle * SHZ_FSCA_RAD_FACTOR;
    register float z asm("fr7") = zAngle * SHZ_FSCA_RAD_FACTOR;
    const float* p = pos->e;
    const float* s = scale->e;

    asm volatile(R"(
        ftrc    fr5, fpul
        fsca    fpul, dr10
        ftrc    fr4, fpul
        fsca    fpul, dr12
        ftrc    fr7, fpul
    )" SHZ_TRS_ZYX_
    : "+f" (x), "+f" (y), "+f" (z), [p] "+&r" (p), [s] "+&r" (s)
    : "m" (*pos), "m" (*scale)
    : "fr0", "fr1", "fr2", "fr3", "fr6", "fr8", "fr9",
      "fr10", "fr11", "fr12", "fr13", "fr14", "fr15",
      "fpul");
}

SHZ_INLINE void shz_xmtrx_trs_zyx_u16_sh4(const shz_vec3_t* pos, uint16_t zAngle, uint16_t yAngle, uint16_t xAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    const float* p = pos->e;
    const float* s = scale->e;

    asm volatile(R"(
        lds     %[x], fpul
        fsca    fpul, dr10
        lds     %[y], fpul
        fsca    fpul, dr12
        lds     %[z], fpul
    )" SHZ_TRS_ZYX_
    : [p] "+&r" (p), [s] "+&r" (s)
    : [x] "r" (xAngle), [y] "r" (yAngle), [z] "r" (zAngle),
      "m" (*pos), "m" (*scale)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15",
      "fpul");
}

#undef SHZ_TRS_ZYX_

#define SHZ_TRS_ZXY_ R"(
        fsca    fpul, dr14
        fmov    fr14, fr0
        fmul    fr10, fr0
        fmov    fr15, fr8
        fmul    fr12, fr8
        fmov    fr15, fr3
        fmul    fr13, fr3
        fldi0   fr7
        fmac    fr0, fr13, fr8
        fneg    fr0
        fmov    fr14, fr1
        fmac    fr0, fr12, fr3
        fmov    fr15, fr0
        fmul    fr10, fr0
        fmov    fr14, fr9
        fmul    fr13, fr1
        fmov    fr11, fr2
        fmul    fr12, fr9
        fmov    fr11, fr4
        fmac    fr0, fr12, fr1
        fneg    fr0
        fmov    fr11, fr5
        fmac    fr0, fr13, fr9
        fmov    fr10, fr6
        fmul    fr12, fr2
        fmov    fr11, fr10
        fmul    fr14, fr4
        fmov.s  @%[s]+, fr12
        fmov    fr3, fr0
        fmul    fr15, fr5
        fmov.s  @%[s]+, fr14
        fneg    fr2
        fmul    fr13, fr10
        fmov.s  @%[s], fr15
        fneg    fr4
        fmul    fr12, fr0
        fldi0   fr3
        fmul    fr12, fr1
        fldi0   fr11
        fmul    fr12, fr2
        fmul    fr14, fr6
        fmov.s  @%[p]+, fr12
        fmul    fr14, fr5
        fmov.s  @%[p]+, fr13
        fmul    fr14, fr4
        fmul    fr15, fr8
        fmov.s  @%[p], fr14
        fmul    fr15, fr9
        fmul    fr15, fr10
        ftrv    xmtrx, fv0
        fldi1   fr15
        ftrv    xmtrx, fv4
        ftrv    xmtrx, fv8
        ftrv    xmtrx, fv12
        frchg
    )"

SHZ_INLINE void shz_xmtrx_trs_zxy_sh4(const shz_vec3_t* pos, float zAngle, float xAngle, float yAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float x asm("fr5") = xAngle * SHZ_FSCA_RAD_FACTOR;
    register float y asm("fr4") = yAngle * SHZ_FSCA_RAD_FACTOR;
    register float z asm("fr7") = zAngle * SHZ_FSCA_RAD_FACTOR;
    const float* p = pos->e;
    const float* s = scale->e;

    asm volatile(R"(
        ftrc    fr5, fpul
        fsca    fpul, dr10
        ftrc    fr4, fpul
        fsca    fpul, dr12
        ftrc    fr7, fpul
    )" SHZ_TRS_ZXY_
    : "+f" (x), "+f" (y), "+f" (z), [p] "+&r" (p), [s] "+&r" (s)
    : "m" (*pos), "m" (*scale)
    : "fr0", "fr1", "fr2", "fr3", "fr6", "fr8", "fr9",
      "fr10", "fr11", "fr12", "fr13", "fr14", "fr15",
      "fpul");
}

SHZ_INLINE void shz_xmtrx_trs_zxy_u16_sh4(const shz_vec3_t* pos, uint16_t zAngle, uint16_t xAngle, uint16_t yAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    const float* p = pos->e;
    const float* s = scale->e;

    asm volatile(R"(
        lds     %[x], fpul
        fsca    fpul, dr10
        lds     %[y], fpul
        fsca    fpul, dr12
        lds     %[z], fpul
    )" SHZ_TRS_ZXY_
    : [p] "+&r" (p), [s] "+&r" (s)
    : [x] "r" (xAngle), [y] "r" (yAngle), [z] "r" (zAngle),
      "m" (*pos), "m" (*scale)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15",
      "fpul");
}

#undef SHZ_TRS_ZXY_

#define SHZ_TRS_YXZ_ R"(
        fsca    fpul, dr14
        fmov    fr12, fr0
        fmul    fr10, fr0
        fmov    fr13, fr3
        fmul    fr15, fr3
        fmov    fr13, fr4
        fmul    fr14, fr4
        fldi0   fr7
        fmac    fr0, fr14, fr3
        fneg    fr4
        fmov    fr12, fr2
        fmac    fr0, fr15, fr4
        fmov    fr13, fr0
        fmul    fr10, fr0
        fmov    fr12, fr6
        fmul    fr15, fr2
        fmov    fr11, fr1
        fmul    fr14, fr6
        fneg    fr2
        fmac    fr0, fr15, fr6
        fmov    fr11, fr5
        fmac    fr0, fr14, fr2
        fmov    fr11, fr8
        fmul    fr14, fr1
        fmov    fr10, fr9
        fmul    fr15, fr5
        fmov.s  @%[s]+, fr14
        fmov    fr11, fr10
        fmul    fr12, fr8
        fmov.s  @%[s]+, fr15
        fneg    fr9
        fmul    fr13, fr10
        fmov.s  @%[s], fr12
        fmov    fr3, fr0
        fmul    fr14, fr0
        fldi0   fr3
        fmul    fr14, fr2
        fldi0   fr11
        fmul    fr14, fr1
        fmul    fr12, fr9
        fmul    fr12, fr8
        fmul    fr12, fr10
        fmul    fr15, fr4
        fmov.s  @%[p]+, fr12
        fmul    fr15, fr6
        fmov.s  @%[p]+, fr13
        fmul    fr15, fr5
        fmov.s  @%[p], fr14
        ftrv    xmtrx, fv0
        fldi1   fr15
        ftrv    xmtrx, fv8
        ftrv    xmtrx, fv4
        ftrv    xmtrx, fv12
        frchg
    )"

SHZ_INLINE void shz_xmtrx_trs_yxz_sh4(const shz_vec3_t* pos, float yAngle, float xAngle, float zAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float x asm("fr5") = xAngle * SHZ_FSCA_RAD_FACTOR;
    register float y asm("fr4") = yAngle * SHZ_FSCA_RAD_FACTOR;
    register float z asm("fr7") = zAngle * SHZ_FSCA_RAD_FACTOR;
    const float* p = pos->e;
    const float* s = scale->e;

    asm volatile(R"(
        ftrc    fr5, fpul
        fsca    fpul, dr10
        ftrc    fr4, fpul
        fsca    fpul, dr12
        ftrc    fr7, fpul
    )" SHZ_TRS_YXZ_
    : "+f" (x), "+f" (y), "+f" (z), [p] "+&r" (p), [s] "+&r" (s)
    : "m" (*pos), "m" (*scale)
    : "fr0", "fr1", "fr2", "fr3", "fr6", "fr8", "fr9",
      "fr10", "fr11", "fr12", "fr13", "fr14", "fr15",
      "fpul");
}

SHZ_INLINE void shz_xmtrx_trs_yxz_u16_sh4(const shz_vec3_t* pos, uint16_t yAngle, uint16_t xAngle, uint16_t zAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    const float* p = pos->e;
    const float* s = scale->e;

    asm volatile(R"(
        lds     %[x], fpul
        fsca    fpul, dr10
        lds     %[y], fpul
        fsca    fpul, dr12
        lds     %[z], fpul
    )" SHZ_TRS_YXZ_
    : [p] "+&r" (p), [s] "+&r" (s)
    : [x] "r" (xAngle), [y] "r" (yAngle), [z] "r" (zAngle),
      "m" (*pos), "m" (*scale)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15",
      "fpul");
}

#undef SHZ_TRS_YXZ_

#define SHZ_TRS_YZX_ R"(
        fsca    fpul, dr14
        fmov    fr14, fr0
        fmul    fr11, fr0
        fmov    fr13, fr6
        fmul    fr10, fr6
        fmov    fr10, fr4
        fmul    fr12, fr4
        fldi0   fr7
        fmac    fr0, fr12, fr6
        fneg    fr0
        fmov    fr12, fr8
        fmac    fr0, fr13, fr4
        fmov    fr14, fr0
        fmul    fr10, fr0
        fmov    fr15, fr9
        fmul    fr11, fr8
        fmov    fr13, fr3
        fmul    fr10, fr9
        fmov    fr15, fr5
        fmac    fr0, fr13, fr8
        fneg    fr0
        fmov    fr13, fr10
        fmul    fr11, fr5
        fmov    fr14, fr1
        fmul    fr11, fr10
        fmov    fr12, fr2
        fmul    fr15, fr3
        fneg    fr9
        fmac    fr0, fr12, fr10
        fmul    fr15, fr2
        fmov    fr3, fr0
        fneg    fr2
        fmov.s  @%[s]+, fr12
        fldi0   fr3
        fmov.s  @%[s]+, fr13
        fldi0   fr11
        fmov.s  @%[s], fr14
        fmul    fr12, fr0
        fmul    fr12, fr1
        fmul    fr12, fr2
        fmov.s  @%[p]+, fr12
        fmul    fr13, fr4
        fmul    fr13, fr5
        fmul    fr13, fr6
        fmov.s  @%[p]+, fr13
        fmul    fr14, fr8
        fmul    fr14, fr9
        fmul    fr14, fr10
        fmov.s  @%[p], fr14
        ftrv    xmtrx, fv0
        fldi1   fr15
        ftrv    xmtrx, fv4
        ftrv    xmtrx, fv8
        ftrv    xmtrx, fv12
        frchg
    )"

SHZ_INLINE void shz_xmtrx_trs_yzx_sh4(const shz_vec3_t* pos, float yAngle, float zAngle, float xAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float x asm("fr5") = xAngle * SHZ_FSCA_RAD_FACTOR;
    register float y asm("fr4") = yAngle * SHZ_FSCA_RAD_FACTOR;
    register float z asm("fr7") = zAngle * SHZ_FSCA_RAD_FACTOR;
    const float* p = pos->e;
    const float* s = scale->e;

    asm volatile(R"(
        ftrc    fr5, fpul
        fsca    fpul, dr10
        ftrc    fr4, fpul
        fsca    fpul, dr12
        ftrc    fr7, fpul
    )" SHZ_TRS_YZX_
    : "+f" (x), "+f" (y), "+f" (z), [p] "+&r" (p), [s] "+&r" (s)
    : "m" (*pos), "m" (*scale)
    : "fr0", "fr1", "fr2", "fr3", "fr6", "fr8", "fr9",
      "fr10", "fr11", "fr12", "fr13", "fr14", "fr15",
      "fpul");
}

SHZ_INLINE void shz_xmtrx_trs_yzx_u16_sh4(const shz_vec3_t* pos, uint16_t yAngle, uint16_t zAngle, uint16_t xAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    const float* p = pos->e;
    const float* s = scale->e;

    asm volatile(R"(
        lds     %[x], fpul
        fsca    fpul, dr10
        lds     %[y], fpul
        fsca    fpul, dr12
        lds     %[z], fpul
    )" SHZ_TRS_YZX_
    : [p] "+&r" (p), [s] "+&r" (s)
    : [x] "r" (xAngle), [y] "r" (yAngle), [z] "r" (zAngle),
      "m" (*pos), "m" (*scale)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15",
      "fpul");
}

#undef SHZ_TRS_YZX_

SHZ_INLINE void shz_xmtrx_trs_dir_sh4(const shz_vec3_t* pos, float angle, shz_vec3_t dir, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float fr12 asm("fr12") = dir.x;
    register float fr13 asm("fr13") = dir.y;
    register float fr14 asm("fr14") = dir.z;
    register float fr15 asm("fr15") = angle * SHZ_FSCA_RAD_FACTOR;
    const float* p = pos->e;
    const float* s = scale->e;

    asm volatile(R"(
        ftrc    fr15, fpul
        fldi1   fr15
        fsca    fpul, dr8
        fmov    fr8, fr10
        fmov    fr8, fr7
        fsub    fr9, fr15
        fmov    fr8, fr11
        fmul    fr14, fr7
        fmov    fr15, fr0
        fmul    fr13, fr11
        fmov    fr7, fr1
        fmul    fr12, fr0
        fmov    fr11, fr8
        fmac    fr0, fr13, fr1
        fneg    fr11
        fmac    fr0, fr14, fr8
        fmov    fr11, fr2
        fneg    fr7
        fmac    fr0, fr14, fr2
        fmov.s  @%[s]+, fr11
        fmov    fr7, fr4
        fmac    fr0, fr13, fr4
        fmov    fr9, fr6
        fmov.s  @%[s]+, fr7
        fmov    fr10, fr3
        fmac    fr0, fr12, fr6
        fmov    fr15, fr0
        fmul    fr12, fr3
        fmov    fr9, fr5
        fmul    fr13, fr0
        fmul    fr11, fr6
        fmul    fr11, fr1
        fmul    fr11, fr2
        flds    fr6, fpul
        fmov    fr3, fr6
        fmac    fr0, fr13, fr5
        fneg    fr3
        fmac    fr0, fr14, fr6
        fmov.s  @%[s], fr13
        fmov    fr9, fr10
        fmul    fr14, fr15
        fmov    fr3, fr9
        fmul    fr7, fr4
        fmac    fr0, fr14, fr9
        fmul    fr7, fr5
        fmov    fr15, fr0
        fmul    fr7, fr6
        fldi0   fr7
        fmac    fr0, fr14, fr10
        ftrv    xmtrx, fv4
        fmul    fr13, fr8
        fsts    fpul, fr0
        fmul    fr13, fr9
        fldi0   fr3
        fmul    fr13, fr10
        fldi0   fr11
        fmov.s  @%[p]+, fr12
        ftrv    xmtrx, fv0
        fmov.s  @%[p]+, fr13
        ftrv    xmtrx, fv8
        fmov.s  @%[p], fr14
        fldi1   fr15
        ftrv    xmtrx, fv12
        frchg
    )"
    : "+f" (fr12), "+f" (fr13), "+f" (fr14), "+f" (fr15), [p] "+&r" (p), [s] "+&r" (s)
    : "m" (*pos), "m" (*scale)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fpul");
}

SHZ_INLINE void shz_xmtrx_trs_quat_sh4(const shz_vec3_t* pos, shz_quat_t q, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float x asm("fr12") = q.x;
    register float y asm("fr13") = q.y;
    register float z asm("fr14") = q.z;
    register float w asm("fr15") = q.w;
    const float* p = pos->e;
    const float* s = scale->e;

    asm volatile(R"(
        fmov    fr13, fr7
        fadd    fr13, fr7
        fmov    fr14, fr11
        fadd    fr14, fr11
        fmov    fr12, fr3
        fadd    fr12, fr3
        fmov    fr12, fr1
        fmul    fr7, fr1
        fmov    fr12, fr2
        fmul    fr11, fr2
        fmov    fr13, fr6
        fmul    fr11, fr6
        fmov    fr12, fr0
        fldi1   fr5
        fneg    fr0
        fmov    fr5, fr10
        fmac    fr0, fr3, fr5
        fmov    fr1, fr4
        fmac    fr0, fr3, fr10
        fmov    fr13, fr0
        fldi1   fr12
        fneg    fr0
        fmov.s  @%[s]+, fr13
        fmov    fr2, fr8
        fmac    fr0, fr7, fr10
        fmov    fr6, fr9
        fmac    fr0, fr7, fr12
        fmov    fr14, fr0
        fneg    fr0
        fmov.s  @%[s]+, fr14
        fmac    fr0, fr11, fr5
        fmac    fr0, fr11, fr12
        fmov    fr15, fr0
        fmac    fr0, fr11, fr1
        fmov.s  @%[s], fr15
        fmac    fr0, fr7, fr8
        fmac    fr0, fr3, fr6
        fneg    fr0
        fmac    fr0, fr11, fr4
        fldi0   fr11
        fmac    fr0, fr7, fr2
        fldi0   fr7
        fmac    fr0, fr3, fr9
        fmul    fr14, fr5
        fmul    fr14, fr6
        fmul    fr14, fr4
        fldi0   fr3
        fmul    fr13, fr12
        ftrv    xmtrx, fv4
        fmul    fr13, fr1
        fmul    fr13, fr2
        fmul    fr15, fr10
        fmov    fr12, fr0
        fmul    fr15, fr8
        fmov.s  @%[p]+, fr12
        fmul    fr15, fr9
        ftrv    xmtrx, fv0
        fmov.s  @%[p]+, fr13
        ftrv    xmtrx, fv8
        fmov.s  @%[p], fr14
        fldi1   fr15
        ftrv    xmtrx, fv12
        frchg
    )"
    : [x] "+f" (x), [y] "+f" (y), [z] "+f" (z), [w] "+f" (w), [p] "+&r" (p), [s] "+&r" (s)
    : "m" (*pos), "m" (*scale)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11");
}

#define SHZ_INIT_TRS_XYZ_ R"(
        fsca    fpul, dr14
        fmov    fr12, fr0
        fmul    fr10, fr0
        fmov    fr11, fr1
        fmul    fr14, fr1
        fmov    fr11, fr5
        fmul    fr15, fr5
        fldi0   fr7
        fmac    fr0, fr15, fr1
        fneg    fr0
        fmov    fr10, fr6
        fmac    fr0, fr14, fr5
        fmov    fr12, fr0
        fmul    fr11, fr0
        fmov    fr10, fr2
        fmul    fr15, fr6
        fmov    fr13, fr4
        fmul    fr14, fr2
        fmov    fr12, fr8
        fmac    fr0, fr14, fr6
        fneg    fr0
        fmov    fr10, fr9
        fmac    fr0, fr15, fr2
        fmov.s  @%[s]+, fr12
        fmov    fr13, fr0
        fmul    fr14, fr4
        fmov    fr11, fr10
        fmul    fr13, fr9
        fmov.s  @%[s]+, fr14
        fmul    fr15, fr0
        fneg    fr4
        fmul    fr13, fr10
        fmov.s  @%[s], fr15
        fneg    fr9
        fmul    fr12, fr1
        fldi0   fr3
        fmul    fr12, fr2
        fldi0   fr11
        fmul    fr12, fr0
        fmul    fr14, fr5
        fmov.s  @%[p]+, fr12
        fmul    fr14, fr6
        fmov.s  @%[p]+, fr13
        fmul    fr14, fr4
        fmul    fr15, fr8
        fmov.s  @%[p], fr14
        fmul    fr15, fr9
        fmul    fr15, fr10
        fldi1   fr15
        frchg
    )"

SHZ_INLINE void shz_xmtrx_init_trs_xyz_sh4(const shz_vec3_t* pos, float xAngle, float yAngle, float zAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float x asm("fr5") = xAngle * SHZ_FSCA_RAD_FACTOR;
    register float y asm("fr4") = yAngle * SHZ_FSCA_RAD_FACTOR;
    register float z asm("fr7") = zAngle * SHZ_FSCA_RAD_FACTOR;
    const float* p = pos->e;
    const float* s = scale->e;

    asm volatile(R"(
        fschg
        fmov    dr4, xd12
        frchg
        fmov    xd6, dr14
        fschg
        ftrc    fr13, fpul
        fsca    fpul, dr10
        ftrc    fr12, fpul
        fsca    fpul, dr12
        ftrc    fr15, fpul
    )" SHZ_INIT_TRS_XYZ_
    : [p] "+&r" (p), [s] "+&r" (s)
    : "f" (x), "f" (y), "f" (z), "m" (*pos), "m" (*scale)
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_init_trs_xyz_u16_sh4(const shz_vec3_t* pos, uint16_t xAngle, uint16_t yAngle, uint16_t zAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    const float* p = pos->e;
    const float* s = scale->e;

    asm volatile(R"(
        frchg
        lds     %[x], fpul
        fsca    fpul, dr10
        lds     %[y], fpul
        fsca    fpul, dr12
        lds     %[z], fpul
    )" SHZ_INIT_TRS_XYZ_
    : [p] "+&r" (p), [s] "+&r" (s)
    : [x] "r" (xAngle), [y] "r" (yAngle), [z] "r" (zAngle),
      "m" (*pos), "m" (*scale)
    : "fpul");
}

#undef SHZ_INIT_TRS_XYZ_

#define SHZ_INIT_TRS_ZYX_ R"(
        fmov.s  @%[s]+, fr14
        fsca    fpul, dr2
        fmov.s  @%[s]+, fr15
        fmov    fr12, fr0
        fmul    fr10, fr0
        fmov    fr2, fr4
        fmul    fr11, fr4
        fmov    fr3, fr5
        fmul    fr11, fr5
        fmov    fr2, fr8
        fmul    fr10, fr8
        fmov    fr3, fr9
        fmul    fr10, fr9
        fmov.s  @%[s], fr7
        fmac    fr0, fr2, fr5
        fneg    fr4
        fmac    fr0, fr3, fr4
        fmov    fr12, fr0
        fmul    fr11, fr0
        fmov    fr13, fr6
        fmul    fr10, fr6
        fmov    fr13, fr10
        fmul    fr11, fr10
        fneg    fr9
        fmac    fr0, fr3, fr8
        fmov    fr2, fr1
        fmac    fr0, fr2, fr9
        fmov    fr3, fr0
        fmul    fr14, fr13
        fmov    fr12, fr2
        fmul    fr15, fr4
        fmov.s  @%[p]+, fr12
        fmul    fr15, fr5
        fneg    fr2
        fmul    fr15, fr6
        fldi1   fr15
        fmul    fr14, fr2
        fldi0   fr3
        fmul    fr7, fr8
        fldi0   fr11
        fmul    fr7, fr9
        fmul    fr7, fr10
        fmul    fr13, fr0
        fldi0   fr7
        fmul    fr13, fr1
        fmov.s  @%[p]+, fr13
        fmov.s  @%[p], fr14
        frchg
    )"

SHZ_INLINE void shz_xmtrx_init_trs_zyx_sh4(const shz_vec3_t* pos, float zAngle, float yAngle, float xAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float x asm("fr5") = xAngle * SHZ_FSCA_RAD_FACTOR;
    register float y asm("fr4") = yAngle * SHZ_FSCA_RAD_FACTOR;
    register float z asm("fr7") = zAngle * SHZ_FSCA_RAD_FACTOR;
    const float* p = pos->e;
    const float* s = scale->e;

    asm volatile(R"(
        fschg
        fmov    dr4, xd12
        frchg
        fmov    xd6, dr14
        fschg
        ftrc    fr13, fpul
        fsca    fpul, dr10
        ftrc    fr12, fpul
        fsca    fpul, dr12
        ftrc    fr15, fpul
    )" SHZ_INIT_TRS_ZYX_
    : [p] "+&r" (p), [s] "+&r" (s)
    : "f" (x), "f" (y), "f" (z), "m" (*pos), "m" (*scale)
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_init_trs_zyx_u16_sh4(const shz_vec3_t* pos, uint16_t zAngle, uint16_t yAngle, uint16_t xAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    const float* p = pos->e;
    const float* s = scale->e;

    asm volatile(R"(
        frchg
        lds     %[x], fpul
        fsca    fpul, dr10
        lds     %[y], fpul
        fsca    fpul, dr12
        lds     %[z], fpul
    )" SHZ_INIT_TRS_ZYX_
    : [p] "+&r" (p), [s] "+&r" (s)
    : [x] "r" (xAngle), [y] "r" (yAngle), [z] "r" (zAngle),
      "m" (*pos), "m" (*scale)
    : "fpul");
}

#undef SHZ_INIT_TRS_ZYX_

#define SHZ_INIT_TRS_ZXY_ R"(
        fsca    fpul, dr14
        fmov    fr14, fr0
        fmul    fr10, fr0
        fmov    fr15, fr8
        fmul    fr12, fr8
        fmov    fr15, fr3
        fmul    fr13, fr3
        fldi0   fr7
        fmac    fr0, fr13, fr8
        fneg    fr0
        fmov    fr14, fr1
        fmac    fr0, fr12, fr3
        fmov    fr15, fr0
        fmul    fr10, fr0
        fmov    fr14, fr9
        fmul    fr13, fr1
        fmov    fr11, fr2
        fmul    fr12, fr9
        fmov    fr11, fr4
        fmac    fr0, fr12, fr1
        fneg    fr0
        fmov    fr11, fr5
        fmac    fr0, fr13, fr9
        fmov    fr10, fr6
        fmul    fr12, fr2
        fmov    fr11, fr10
        fmul    fr14, fr4
        fmov.s  @%[s]+, fr12
        fmov    fr3, fr0
        fmul    fr15, fr5
        fmov.s  @%[s]+, fr14
        fneg    fr2
        fmul    fr13, fr10
        fmov.s  @%[s], fr15
        fneg    fr4
        fmul    fr12, fr0
        fldi0   fr3
        fmul    fr12, fr1
        fldi0   fr11
        fmul    fr12, fr2
        fmul    fr14, fr6
        fmov.s  @%[p]+, fr12
        fmul    fr14, fr5
        fmov.s  @%[p]+, fr13
        fmul    fr14, fr4
        fmul    fr15, fr8
        fmov.s  @%[p], fr14
        fmul    fr15, fr9
        fmul    fr15, fr10
        fldi1   fr15
        frchg
    )"

SHZ_INLINE void shz_xmtrx_init_trs_zxy_sh4(const shz_vec3_t* pos, float zAngle, float xAngle, float yAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float x asm("fr5") = xAngle * SHZ_FSCA_RAD_FACTOR;
    register float y asm("fr4") = yAngle * SHZ_FSCA_RAD_FACTOR;
    register float z asm("fr7") = zAngle * SHZ_FSCA_RAD_FACTOR;
    const float* p = pos->e;
    const float* s = scale->e;

    asm volatile(R"(
        fschg
        fmov    dr4, xd12
        frchg
        fmov    xd6, dr14
        fschg
        ftrc    fr13, fpul
        fsca    fpul, dr10
        ftrc    fr12, fpul
        fsca    fpul, dr12
        ftrc    fr15, fpul
    )" SHZ_INIT_TRS_ZXY_
    : [p] "+&r" (p), [s] "+&r" (s)
    : "f" (x), "f" (y), "f" (z), "m" (*pos), "m" (*scale)
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_init_trs_zxy_u16_sh4(const shz_vec3_t* pos, uint16_t zAngle, uint16_t xAngle, uint16_t yAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    const float* p = pos->e;
    const float* s = scale->e;

    asm volatile(R"(
        frchg
        lds     %[x], fpul
        fsca    fpul, dr10
        lds     %[y], fpul
        fsca    fpul, dr12
        lds     %[z], fpul
    )" SHZ_INIT_TRS_ZXY_
    : [p] "+&r" (p), [s] "+&r" (s)
    : [x] "r" (xAngle), [y] "r" (yAngle), [z] "r" (zAngle),
      "m" (*pos), "m" (*scale)
    : "fpul");
}

#undef SHZ_INIT_TRS_ZXY_

#define SHZ_INIT_TRS_YXZ_ R"(
        fsca    fpul, dr14
        fmov    fr12, fr0
        fmul    fr10, fr0
        fmov    fr13, fr3
        fmul    fr15, fr3
        fmov    fr13, fr4
        fmul    fr14, fr4
        fldi0   fr7
        fmac    fr0, fr14, fr3
        fneg    fr4
        fmov    fr12, fr2
        fmac    fr0, fr15, fr4
        fmov    fr13, fr0
        fmul    fr10, fr0
        fmov    fr12, fr6
        fmul    fr15, fr2
        fmov    fr11, fr1
        fmul    fr14, fr6
        fneg    fr2
        fmac    fr0, fr15, fr6
        fmov    fr11, fr5
        fmac    fr0, fr14, fr2
        fmov    fr11, fr8
        fmul    fr14, fr1
        fmov    fr10, fr9
        fmul    fr15, fr5
        fmov.s  @%[s]+, fr14
        fmov    fr11, fr10
        fmul    fr12, fr8
        fmov.s  @%[s]+, fr15
        fneg    fr9
        fmul    fr13, fr10
        fmov.s  @%[s], fr12
        fmov    fr3, fr0
        fmul    fr14, fr0
        fldi0   fr3
        fmul    fr14, fr2
        fldi0   fr11
        fmul    fr14, fr1
        fmul    fr12, fr9
        fmul    fr12, fr8
        fmul    fr12, fr10
        fmul    fr15, fr4
        fmov.s  @%[p]+, fr12
        fmul    fr15, fr6
        fmov.s  @%[p]+, fr13
        fmul    fr15, fr5
        fmov.s  @%[p], fr14
        fldi1   fr15
        frchg
    )"

SHZ_INLINE void shz_xmtrx_init_trs_yxz_sh4(const shz_vec3_t* pos, float yAngle, float xAngle, float zAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float x asm("fr5") = xAngle * SHZ_FSCA_RAD_FACTOR;
    register float y asm("fr4") = yAngle * SHZ_FSCA_RAD_FACTOR;
    register float z asm("fr7") = zAngle * SHZ_FSCA_RAD_FACTOR;
    const float* p = pos->e;
    const float* s = scale->e;

    asm volatile(R"(
        fschg
        fmov    dr4, xd12
        frchg
        fmov    xd6, dr14
        fschg
        ftrc    fr13, fpul
        fsca    fpul, dr10
        ftrc    fr12, fpul
        fsca    fpul, dr12
        ftrc    fr15, fpul
    )" SHZ_INIT_TRS_YXZ_
    : [p] "+&r" (p), [s] "+&r" (s)
    : "f" (x), "f" (y), "f" (z), "m" (*pos), "m" (*scale)
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_init_trs_yxz_u16_sh4(const shz_vec3_t* pos, uint16_t yAngle, uint16_t xAngle, uint16_t zAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    const float* p = pos->e;
    const float* s = scale->e;

    asm volatile(R"(
        frchg
        lds     %[x], fpul
        fsca    fpul, dr10
        lds     %[y], fpul
        fsca    fpul, dr12
        lds     %[z], fpul
    )" SHZ_INIT_TRS_YXZ_
    : [p] "+&r" (p), [s] "+&r" (s)
    : [x] "r" (xAngle), [y] "r" (yAngle), [z] "r" (zAngle),
      "m" (*pos), "m" (*scale)
    : "fpul");
}

#undef SHZ_INIT_TRS_YXZ_

#define SHZ_INIT_TRS_YZX_ R"(
        fsca    fpul, dr14
        fmov    fr14, fr0
        fmul    fr11, fr0
        fmov    fr13, fr6
        fmul    fr10, fr6
        fmov    fr10, fr4
        fmul    fr12, fr4
        fldi0   fr7
        fmac    fr0, fr12, fr6
        fneg    fr0
        fmov    fr12, fr8
        fmac    fr0, fr13, fr4
        fmov    fr14, fr0
        fmul    fr10, fr0
        fmov    fr15, fr9
        fmul    fr11, fr8
        fmov    fr13, fr3
        fmul    fr10, fr9
        fmov    fr15, fr5
        fmac    fr0, fr13, fr8
        fneg    fr0
        fmov    fr13, fr10
        fmul    fr11, fr5
        fmov    fr14, fr1
        fmul    fr11, fr10
        fmov    fr12, fr2
        fmul    fr15, fr3
        fneg    fr9
        fmac    fr0, fr12, fr10
        fmul    fr15, fr2
        fmov    fr3, fr0
        fneg    fr2
        fmov.s  @%[s]+, fr12
        fldi0   fr3
        fmov.s  @%[s]+, fr13
        fldi0   fr11
        fmov.s  @%[s], fr14
        fmul    fr12, fr0
        fmul    fr12, fr1
        fmul    fr12, fr2
        fmov.s  @%[p]+, fr12
        fmul    fr13, fr4
        fmul    fr13, fr5
        fmul    fr13, fr6
        fmov.s  @%[p]+, fr13
        fmul    fr14, fr8
        fmul    fr14, fr9
        fmul    fr14, fr10
        fmov.s  @%[p], fr14
        fldi1   fr15
        frchg
    )"

SHZ_INLINE void shz_xmtrx_init_trs_yzx_sh4(const shz_vec3_t* pos, float yAngle, float zAngle, float xAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float x asm("fr5") = xAngle * SHZ_FSCA_RAD_FACTOR;
    register float y asm("fr4") = yAngle * SHZ_FSCA_RAD_FACTOR;
    register float z asm("fr7") = zAngle * SHZ_FSCA_RAD_FACTOR;
    const float* p = pos->e;
    const float* s = scale->e;

    asm volatile(R"(
        fschg
        fmov    dr4, xd12
        frchg
        fmov    xd6, dr14
        fschg
        ftrc    fr13, fpul
        fsca    fpul, dr10
        ftrc    fr12, fpul
        fsca    fpul, dr12
        ftrc    fr15, fpul
    )" SHZ_INIT_TRS_YZX_
    : [p] "+&r" (p), [s] "+&r" (s)
    : "f" (x), "f" (y), "f" (z), "m" (*pos), "m" (*scale)
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_init_trs_yzx_u16_sh4(const shz_vec3_t* pos, uint16_t yAngle, uint16_t zAngle, uint16_t xAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    const float* p = pos->e;
    const float* s = scale->e;

    asm volatile(R"(
        frchg
        lds     %[x], fpul
        fsca    fpul, dr10
        lds     %[y], fpul
        fsca    fpul, dr12
        lds     %[z], fpul
    )" SHZ_INIT_TRS_YZX_
    : [p] "+&r" (p), [s] "+&r" (s)
    : [x] "r" (xAngle), [y] "r" (yAngle), [z] "r" (zAngle),
      "m" (*pos), "m" (*scale)
    : "fpul");
}

#undef SHZ_INIT_TRS_YZX_

SHZ_INLINE void shz_xmtrx_init_trs_dir_sh4(const shz_vec3_t* pos, float angle, shz_vec3_t dir, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float fr4 asm("fr4") = dir.x;
    register float fr5 asm("fr5") = dir.y;
    register float fr6 asm("fr6") = dir.z;
    register float fr7 asm("fr7") = angle * SHZ_FSCA_RAD_FACTOR;
    const float* p = pos->e;
    const float* s = scale->e;

    asm volatile(R"(
        ftrc    fr7, fpul
        fschg
        frchg
        fmov    xd4, dr12
        fsca    fpul, dr8
        fmov    xd6, dr14
        fschg
        fldi1   fr15
        fmov    fr8, fr10
        fmov    fr8, fr7
        fsub    fr9, fr15
        fmov    fr8, fr11
        fmul    fr14, fr7
        fmov    fr15, fr0
        fmul    fr13, fr11
        fmov    fr7, fr1
        fmul    fr12, fr0
        fmov    fr11, fr8
        fmac    fr0, fr13, fr1
        fneg    fr11
        fmac    fr0, fr14, fr8
        fmov    fr11, fr2
        fneg    fr7
        fmac    fr0, fr14, fr2
        fmov.s  @%[s]+, fr11
        fmov    fr7, fr4
        fmac    fr0, fr13, fr4
        fmov    fr9, fr6
        fmov.s  @%[s]+, fr7
        fmov    fr10, fr3
        fmac    fr0, fr12, fr6
        fmov    fr15, fr0
        fmul    fr12, fr3
        fmov    fr9, fr5
        fmul    fr13, fr0
        fmul    fr11, fr6
        fmul    fr11, fr1
        fmul    fr11, fr2
        flds    fr6, fpul
        fmov    fr3, fr6
        fmac    fr0, fr13, fr5
        fneg    fr3
        fmac    fr0, fr14, fr6
        fmov.s  @%[s], fr13
        fmov    fr9, fr10
        fmul    fr14, fr15
        fmov    fr3, fr9
        fmul    fr7, fr4
        fmac    fr0, fr14, fr9
        fmul    fr7, fr5
        fmov    fr15, fr0
        fmul    fr7, fr6
        fldi0   fr7
        fmac    fr0, fr14, fr10
        fmul    fr13, fr8
        fsts    fpul, fr0
        fmul    fr13, fr9
        fldi0   fr3
        fmul    fr13, fr10
        fldi0   fr11
        fmov.s  @%[p]+, fr12
        fmov.s  @%[p]+, fr13
        fmov.s  @%[p], fr14
        fldi1   fr15
        frchg
    )"
    : [p] "+&r" (p), [s] "+&r" (s)
    : "f" (fr4), "f" (fr5), "f" (fr6), "f" (fr7), "m" (*pos), "m" (*scale)
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_init_trs_quat_sh4(const shz_vec3_t* pos, shz_quat_t q, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float x asm("fr4") = q.x;
    register float y asm("fr5") = q.y;
    register float z asm("fr6") = q.z;
    register float w asm("fr7") = q.w;
    const float* p = pos->e;
    const float* s = scale->e;

    asm volatile(R"(
        fschg
        fmov    dr4, xd12
        frchg
        fmov    xd6, dr14
        fschg
        fmov    fr13, fr7
        fadd    fr13, fr7
        fmov    fr14, fr11
        fadd    fr14, fr11
        fmov    fr12, fr3
        fadd    fr12, fr3
        fmov    fr12, fr1
        fmul    fr7, fr1
        fmov    fr12, fr2
        fmul    fr11, fr2
        fmov    fr13, fr6
        fmul    fr11, fr6
        fmov    fr12, fr0
        fldi1   fr5
        fneg    fr0
        fmov    fr5, fr10
        fmac    fr0, fr3, fr5
        fmov    fr1, fr4
        fmac    fr0, fr3, fr10
        fmov    fr13, fr0
        fldi1   fr12
        fneg    fr0
        fmov.s  @%[s]+, fr13
        fmov    fr2, fr8
        fmac    fr0, fr7, fr10
        fmov    fr6, fr9
        fmac    fr0, fr7, fr12
        fmov    fr14, fr0
        fneg    fr0
        fmov.s  @%[s]+, fr14
        fmac    fr0, fr11, fr5
        fmac    fr0, fr11, fr12
        fmov    fr15, fr0
        fmac    fr0, fr11, fr1
        fmov.s  @%[s], fr15
        fmac    fr0, fr7, fr8
        fmac    fr0, fr3, fr6
        fneg    fr0
        fmac    fr0, fr11, fr4
        fldi0   fr11
        fmac    fr0, fr7, fr2
        fldi0   fr7
        fmac    fr0, fr3, fr9
        fmul    fr14, fr5
        fmul    fr14, fr6
        fmul    fr14, fr4
        fldi0   fr3
        fmul    fr13, fr12
        fmul    fr13, fr1
        fmul    fr13, fr2
        fmul    fr15, fr10
        fmov    fr12, fr0
        fmul    fr15, fr8
        fmov.s  @%[p]+, fr12
        fmul    fr15, fr9
        fmov.s  @%[p]+, fr13
        fmov.s  @%[p], fr14
        fldi1   fr15
        frchg
    )"
    : [p] "+&r" (p), [s] "+&r" (s)
    : [x] "f" (x), [y] "f" (y), [z] "f" (z), [w] "f" (w), "m" (*pos), "m" (*scale)
    : "fpul");
}

/* Rodrigues' Rotation Formula

    s = sin(angle), c = cos(angle), t = 1 - c
    <x, y, z> = axis (prenormalized)

       XF0  = x*x*t + c    XF4  = x*y*t - z*s  XF8  = x*z*t + y*s  XF12 = 0
       XF1  = x*y*t + z*s  XF5  = y*y*t + c    XF9  = y*z*t - x*s  XF13 = 0
       XF2  = x*z*t - y*s  XF6  = y*z*t + x*s  XF10 = z*z*t + c    XF14 = 0
       XF3  = 0            XF7  = 0            XF11 = 0            XF15 = 1
*/
SHZ_INLINE void shz_xmtrx_init_rotation_dir_sh4(float angle, float x, float y, float z) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float fr4 asm("fr4") = x;
    register float fr5 asm("fr5") = y;
    register float fr6 asm("fr6") = z;
    register float fr7 asm("fr7") = angle * SHZ_FSCA_RAD_FACTOR;

    asm volatile(R"(
        ftrc    fr7, fpul
        fschg
        frchg
        fmov    xd4, dr12           ! fr12 = x, fr13 = y
        fsca    fpul, dr8           ! fr8  = s, fr9 = c
        fmov    xd6, dr14           ! fr14 = z
        fschg
        fldi1   fr15                ! fr15 = 1
        fmov    fr8, fr10           ! fr10 = s
    .align 2
        fmov    fr8, fr7            ! fr7  = s
        fsub    fr9, fr15           ! fr15 = t = 1-c
        fmov    fr8, fr11           ! fr11 = s
        fmul    fr14, fr7           ! fr7  = z*s
        fmov    fr15, fr0           ! fr0  = t
        fmul    fr13, fr11          ! fr11 = y*s
        fmov    fr7, fr1            ! fr1  = z*s
        fmul    fr12, fr0           ! fr0  = x*t
        fmov    fr11, fr8           ! fr8  = y*s
        fmac    fr0, fr13, fr1      ! fr1  = x*y*t + z*s  => XF1
        fneg    fr11                ! fr11 = -y*s
        fmac    fr0, fr14, fr8      ! fr8  = x*z*t + y*s  => XF8
        fmov    fr11, fr2           ! fr2  = -y*s
        fneg    fr7                 ! fr7  = -z*s
        fmac    fr0, fr14, fr2      ! fr2  = x*z*t - y*s  => XF2
        fmov    fr7, fr4            ! fr4  = -z*s
        fmac    fr0, fr13, fr4      ! fr4  = x*y*t - z*s  => XF4
        fmov    fr9, fr6            ! fr6  = c
        fmov    fr10, fr3           ! fr3  = s
        fmac    fr0, fr12, fr6      ! fr6  = x*x*t + c    => XF0
        fmov    fr15, fr0           ! fr0  = t
        fmul    fr12, fr3           ! fr3  = x*s
        fmov    fr9, fr5            ! fr5  = c
        fmul    fr13, fr0           ! fr0  = y*t
        flds    fr6, fpul           ! fpul = XF0 value
        fmov    fr3, fr6            ! fr6  = x*s
        fmac    fr0, fr13, fr5      ! fr5  = y*y*t + c    => XF5
        fneg    fr3                 ! fr3  = -x*s
        fmac    fr0, fr14, fr6      ! fr6  = y*z*t + x*s  => XF6
        fmov    fr9, fr10           ! fr10 = c
        fmul    fr14, fr15          ! fr15 = z*t
        fmov    fr3, fr9            ! fr9  = -x*s
        fldi0   fr7                 ! fr7  = 0            => XF7
        fmac    fr0, fr14, fr9      ! fr9  = y*z*t - x*s  => XF9
        fmov    fr15, fr0           ! fr0  = z*t
        fmac    fr0, fr14, fr10     ! fr10 = z*z*t + c    => XF10
        fsts    fpul, fr0           ! fr0                 => XF0
        flds    fr7, fpul
        fldi1   fr15                ! fr15 = 1            => XF15
        float   fpul, fr12          ! fr12 = 0            => XF12
        fldi0   fr11                ! fr11 = 0            => XF11
        float   fpul, fr14          ! fr14 = 0            => XF14
        fldi0   fr13                ! fr13 = 0            => XF13
        float   fpul, fr3           ! fr3  = 0            => XF3
        frchg
    )"
    :
    : "f" (fr4), "f" (fr5), "f" (fr6), "f" (fr7)
    : "fpul");
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_sh4(float angle, float x, float y, float z) SHZ_NOEXCEPT {
    const shz_vec3_t dir = shz_vec3_normalize(shz_vec3_init(x, y, z));

    shz_xmtrx_init_rotation_dir_sh4(angle, dir.x, dir.y, dir.z);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_translation_sh4(float x, float y, float z) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float fr4 asm("fr4") = x;
    register float fr5 asm("fr5") = y;
    register float fr6 asm("fr6") = z;
    uintptr_t zero;

    asm volatile(R"(
        mov     #0, %[z]
        frchg
        lds     %[z], fpul
        fldi1   fr0
        float   fpul, fr1
        fldi0   fr2
        float   fpul, fr3
        fldi1   fr5
        float   fpul, fr4
        fldi1   fr10
        float   fpul, fr11
        fschg
        fmov    dr2, dr6
        fmov    dr2, dr8
        fmov    xd4, dr12
        fmov    xd6, dr14
        fschg
        fldi1   fr15
        frchg
    )"
    : [z] "=r" (zero)
    : "f" (fr4), "f" (fr5), "f" (fr6)
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_init_symmetric_skew_sh4(float x, float y, float z) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    asm volatile(R"(
        frchg

        fldi0   fr0
        fmov.s  @%[z], fr1
        fmov.s  @%[y], fr2
        fldi0   fr3

        fmov    fr1, fr4
        fldi0   fr5
        fmov.s  @%[x], fr6
        fldi0   fr7

        fmov    fr2, fr8
        fmov    fr6, fr9
        fldi0   fr10
        fldi0   fr11

        fldi0   fr12
        fneg    fr1
        fldi0   fr13
        fneg    fr6
        fldi0   fr14
        fneg    fr8
        fldi1   fr15

        frchg
    )"
    :
    : [x] "r" (&x), [y] "r" (&y), [z] "r" (&z),
      "m" (x), "m" (y), "m" (z));
}

/* This actually does a 4x4 matrix multiply to do the outer product.
   It's this:

   [ x1 x1 x1 x1 ] [ y1 0 0 0 ]     [ x1y1 x1y2 x1y3 x1y4 ]
   [ x2 x2 x2 x2 ] [ 0 y2 0 0 ]  =  [ x2y1 x2y2 x2y3 x2y4 ]
   [ x3 x3 x3 x3 ] [ 0 0 y3 0 ]     [ x3y1 x3y2 x3y3 x3y4 ]
   [ x4 x4 x4 x4 ] [ 0 0 0 y4 ]     [ x4y1 x4y2 x4y3 x4y4 ]

    -- MoopTheHedgehog
*/
SHZ_INLINE void shz_xmtrx_init_outer_product_sh4(shz_vec4_t a, shz_vec4_t b) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float ax asm("fr4") = a.x;
    register float ay asm("fr5") = a.y;
    register float az asm("fr6") = a.z;
    register float aw asm("fr7") = a.w;

    register float bx asm("fr8")  = b.x;
    register float by asm("fr9")  = b.y;
    register float bz asm("fr10") = b.z;
    register float bw asm("fr11") = b.w;

    asm volatile(R"(
        fldi0   fr2
        fmov    fr2, fr3

        fschg
        fmov    dr4, xd0
        fmov    dr4, xd4
        fmov    dr4, xd8
        fmov    dr4, xd12

        fmov    dr6, xd2
        fmov    dr6, xd6
        fmov    dr6, xd10
        fmov    dr6, xd14

        fmov    dr8, dr0
        fmov    dr8, dr4
        fmov    dr10, dr14

        fmov    dr2, dr6
        fmov    dr2, dr8
        fmov    dr2, dr12
        fschg

        fmov    fr2, fr1
        fmov    fr6, fr4
        ftrv    xmtrx, fv0

        fmov    fr8, fr11
        ftrv    xmtrx, fv4

        fmov    fr12, fr14
        ftrv    xmtrx, fv8

        ftrv    xmtrx, fv12

        frchg
    )"
    :
    : "f" (ax), "f" (ay), "f" (az), "f" (aw),
      "f" (bx), "f" (by), "f" (bz), "f" (bw)
    : "fr0", "fr1", "fr2", "fr3", "fr12", "fr13", "fr14", "fr15");
}

SHZ_INLINE void shz_xmtrx_skew_symmetric_sh4(float x, float y, float z) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    asm volatile(R"(
        fldi0   fr0
        fmov.s  @%[z], fr1
        fmov.s  @%[y], fr2
        fneg    fr2
        fldi0   fr3
        ftrv    xmtrx, fv0

        fmov    fr1, fr4
        fneg    fr4
        fldi0   fr5
        fmov.s  @%[x], fr6
        fldi0   fr7
        ftrv    xmtrx, fv4

        fmov    fr2, fr8
        fneg    fr8
        fmov    fr6, fr9
        fneg    fr9
        fldi0   fr10
        fldi0   fr11
        ftrv    xmtrx, fv8

        fschg
        fmov.d  xd12, dr12
        fmov.d  xd14, dr14
        fschg

        frchg
    )"
    :
    : [x] "r" (&x), [y] "r" (&y), [z] "r" (&z),
      "m" (x), "m" (y), "m" (z));
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_4x4_sh4(const shz_mat4x4_t* matrix) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    uintptr_t scratch;

    asm volatile(R"(
        pref    @%[mtx]
        mov     %[mtx], %[scr]

        add     #32, %[scr]
        fschg

        pref    @%[scr]
        fmov.d  @%[mtx]+, dr0
        fmov.d  @%[mtx]+, dr2
        fmov.d  @%[mtx]+, dr4
        fmov.d  @%[mtx]+, dr6
        ftrv    xmtrx, fv0

        fmov.d  @%[mtx]+, dr8
        fmov.d  @%[mtx]+, dr10
        fmov.d  @%[mtx]+, dr12
        ftrv    xmtrx, fv4

        fmov.d  @%[mtx]+, dr14
        ftrv    xmtrx, fv8

        fschg
        ftrv    xmtrx, fv12

        frchg
    )"
    : [mtx] "+&r" (matrix), [scr] "=r" (scratch)
    : "m" (*matrix)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15");
}

SHZ_INLINE void shz_xmtrx_apply_transpose_4x4_sh4(const shz_mat4x4_t* matrix) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    asm volatile(R"(
        fmov.s  @%[mtx]+, fr0
        add     #28, %[mtx]
        pref    @%[mtx]
        add     #-28, %[mtx]
        fmov.s  @%[mtx]+, fr4
        fmov.s  @%[mtx]+, fr8
        fmov.s  @%[mtx]+, fr12

        fmov.s  @%[mtx]+, fr1
        fmov.s  @%[mtx]+, fr5
        fmov.s  @%[mtx]+, fr9
        fmov.s  @%[mtx]+, fr13

        fmov.s  @%[mtx]+, fr2
        fmov.s  @%[mtx]+, fr6
        fmov.s  @%[mtx]+, fr10
        fmov.s  @%[mtx]+, fr14

        fmov.s  @%[mtx]+, fr3
        fmov.s  @%[mtx]+, fr7
        ftrv    xmtrx, fv0

        fmov.s  @%[mtx]+, fr11
        ftrv    xmtrx, fv4

        fmov.s  @%[mtx]+, fr15
        ftrv    xmtrx, fv8
        ftrv    xmtrx, fv12

        frchg
    )"
    : [mtx] "+r" (matrix)
    : "m" (*matrix)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15");
}

SHZ_INLINE void shz_xmtrx_translate_reverse_sh4(float x, float y, float z) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    register float fr12 asm("fr12") = x;
    register float fr13 asm("fr13") = y;
    register float fr14 asm("fr14") = z;
    uintptr_t zero;

    asm volatile(R"(
        mov     #0, %[z]
        fldi0   fr1
        lds     %[z], fpul
        fldi1   fr0
        float   fpul, fr2
        fldi1   fr5
        float   fpul, fr3
        fldi0   fr4
        float   fpul, fr7
        fldi1   fr15
        float   fpul, fr8
        fldi0   fr9
        float   fpul, fr6
        fldi1   fr10
        float   fpul, fr11
        frchg
        ftrv    xmtrx, fv0
        ftrv    xmtrx, fv4
        ftrv    xmtrx, fv8
        ftrv    xmtrx, fv12
        frchg
    )"
    : [z] "=r" (zero)
    : "f" (fr12), "f" (fr13), "f" (fr14)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fr15", "fpul");
}

SHZ_INLINE void shz_xmtrx_scale_reverse_sh4(float x, float y, float z) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    register float fr0  asm("fr0")  = x;
    register float fr5  asm("fr5")  = y;
    register float fr10 asm("fr10") = z;
    uintptr_t zero;

    asm volatile(R"(
        mov     #0, %[z]
        fldi0   fr1
        lds     %[z], fpul
        float   fpul, fr2
        fldi0   fr3
        float   fpul, fr4
        fldi0   fr6
        float   fpul, fr7
        fldi0   fr8
        float   fpul, fr9
        fldi0   fr11
        float   fpul, fr12
        fldi0   fr13
        float   fpul, fr14
        fldi1   fr15
        frchg
        ftrv    xmtrx, fv0
        ftrv    xmtrx, fv4
        ftrv    xmtrx, fv8
        ftrv    xmtrx, fv12
        frchg
    )"
    : [z] "=r" (zero)
    : "f" (fr0), "f" (fr5), "f" (fr10)
    : "fr1", "fr2", "fr3", "fr4", "fr6", "fr7",
      "fr8", "fr9", "fr11", "fr12", "fr13", "fr14", "fr15", "fpul");
}

SHZ_INLINE void shz_xmtrx_apply_reverse_4x4_sh4(const shz_mat4x4_t* matrix) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    uintptr_t scratch;

    asm volatile(R"(
        pref    @%[mtx]
        mov     %[mtx], %[scr]

        add     #32, %[scr]
        fschg

        pref    @%[scr]
        fmov.d  @%[mtx]+, dr0
        fmov.d  @%[mtx]+, dr2
        fmov.d  @%[mtx]+, dr4
        fmov.d  @%[mtx]+, dr6
        fmov.d  @%[mtx]+, dr8
        fmov.d  @%[mtx]+, dr10
        fmov.d  @%[mtx]+, dr12
        fmov.d  @%[mtx]+, dr14

        frchg
        fschg

        ftrv    xmtrx, fv0
        ftrv    xmtrx, fv4
        ftrv    xmtrx, fv8
        ftrv    xmtrx, fv12

        frchg
    )"
    : [mtx] "+&r" (matrix), [scr] "=r" (scratch)
    : "m" (*matrix)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15");
}

SHZ_INLINE void shz_xmtrx_apply_reverse_aligned4_4x4_sh4(const float matrix[16]) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    asm volatile(R"(
        fmov.s  @%[mtx]+, fr0
        add     #28, %[mtx]
        pref    @%[mtx]
        add     #-28, %[mtx]
        fmov.s  @%[mtx]+, fr1
        fmov.s  @%[mtx]+, fr2
        fmov.s  @%[mtx]+, fr3
        fmov.s  @%[mtx]+, fr4
        fmov.s  @%[mtx]+, fr5
        fmov.s  @%[mtx]+, fr6
        fmov.s  @%[mtx]+, fr7
        fmov.s  @%[mtx]+, fr8
        fmov.s  @%[mtx]+, fr9
        fmov.s  @%[mtx]+, fr10
        fmov.s  @%[mtx]+, fr11
        fmov.s  @%[mtx]+, fr12
        fmov.s  @%[mtx]+, fr13
        fmov.s  @%[mtx]+, fr14
        fmov.s  @%[mtx]+, fr15

        frchg
        ftrv    xmtrx, fv0
        ftrv    xmtrx, fv4
        ftrv    xmtrx, fv8
        ftrv    xmtrx, fv12
        frchg
    )"
    : [mtx] "+r" (matrix)
    : "m" (*matrix)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15");
}

SHZ_INLINE void shz_xmtrx_apply_reverse_transpose_4x4_sh4(const shz_mat4x4_t* matrix) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    asm volatile(R"(
        fmov.s  @%[mtx]+, fr0
        add     #28, %[mtx]
        pref    @%[mtx]
        add     #-28, %[mtx]
        fmov.s  @%[mtx]+, fr4
        fmov.s  @%[mtx]+, fr8
        fmov.s  @%[mtx]+, fr12
        fmov.s  @%[mtx]+, fr1
        fmov.s  @%[mtx]+, fr5
        fmov.s  @%[mtx]+, fr9
        fmov.s  @%[mtx]+, fr13
        fmov.s  @%[mtx]+, fr2
        fmov.s  @%[mtx]+, fr6
        fmov.s  @%[mtx]+, fr10
        fmov.s  @%[mtx]+, fr14
        fmov.s  @%[mtx]+, fr3
        fmov.s  @%[mtx]+, fr7
        fmov.s  @%[mtx]+, fr11
        fmov.s  @%[mtx]+, fr15

        frchg
        ftrv    xmtrx, fv0
        ftrv    xmtrx, fv4
        ftrv    xmtrx, fv8
        ftrv    xmtrx, fv12
        frchg
    )"
    : [mtx] "+r" (matrix)
    : "m" (*matrix)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15");
}

SHZ_INLINE void shz_xmtrx_apply_3x4_sh4(const shz_mat3x4_t* mat) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    asm volatile(R"(
        fmov.s    @%[mat]+, fr0
        add       #28, %[mat]
        fldi0     fr3
        pref      @%[mat]
        fldi0     fr7
        add       #-28, %[mat]
        fldi0     fr11
        fldi1     fr15
        fmov.s    @%[mat]+, fr1
        fmov.s    @%[mat]+, fr2

        fmov.s    @%[mat]+, fr4
        fmov.s    @%[mat]+, fr5
        ftrv      xmtrx, fv0

        fmov.s    @%[mat]+, fr6
        fmov.s    @%[mat]+, fr8
        fmov.s    @%[mat]+, fr9
        ftrv      xmtrx, fv4

        fmov.s    @%[mat]+, fr10
        fmov.s    @%[mat]+, fr12
        fmov.s    @%[mat]+, fr13
        fmov.s    @%[mat]+, fr14

        ftrv      xmtrx, fv8
        ftrv      xmtrx, fv12

        frchg
    )"
    : [mat] "+r" (mat)
    : "m" (*mat)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15");
}

SHZ_INLINE void shz_xmtrx_apply_transpose_3x4_sh4(const shz_mat3x4_t* mat) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    asm volatile(R"(
        fmov.s    @%[mat]+, fr0
        add       #28, %[mat]
        pref      @%[mat]
        add       #-28, %[mat]
        fldi1     fr15
        fldi0     fr11
        fldi0     fr3
        fldi0     fr7

        fmov.s    @%[mat]+, fr4
        fmov.s    @%[mat]+, fr8
        fmov.s    @%[mat]+, fr12

        fmov.s    @%[mat]+, fr1
        fmov.s    @%[mat]+, fr5
        fmov.s    @%[mat]+, fr9
        fmov.s    @%[mat]+, fr13

        fmov.s    @%[mat]+, fr2
        fmov.s    @%[mat]+, fr6
        ftrv      xmtrx, fv0

        fmov.s    @%[mat]+, fr10
        ftrv      xmtrx, fv4

        fmov.s    @%[mat]+, fr14
        ftrv      xmtrx, fv8

        ftrv      xmtrx, fv12
        frchg
    )"
    : [mat] "+&r" (mat)
    : "m" (*mat)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15");
}

SHZ_INLINE void shz_xmtrx_apply_reverse_3x4_sh4(const shz_mat3x4_t* mat) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    asm volatile(R"(
        pref    @%[m]
        fldi0   fr3
        fldi0   fr7
        fldi0   fr11
        fldi1   fr15

        fmov.s  @%[m]+, fr0
        add     #28, %[m]
        pref    @%[m]
        add     #-28, %[m]
        fmov.s  @%[m]+, fr1
        fmov.s  @%[m]+, fr2

        fmov.s  @%[m]+, fr4
        fmov.s  @%[m]+, fr5
        fmov.s  @%[m]+, fr6

        fmov.s  @%[m]+, fr8
        fmov.s  @%[m]+, fr9
        fmov.s  @%[m]+, fr10

        fmov.s  @%[m]+, fr12
        fmov.s  @%[m]+, fr13
        fmov.s  @%[m]+, fr14

        frchg
        ftrv    xmtrx, fv0
        ftrv    xmtrx, fv4
        ftrv    xmtrx, fv8
        ftrv    xmtrx, fv12
        frchg
    )"
    : [m] "+r" (mat)
    : "m" (*mat)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15");
}

SHZ_INLINE void shz_xmtrx_apply_reverse_transpose_3x4_sh4(const shz_mat3x4_t* mat) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    asm volatile(R"(
        pref    @%[m]
        fldi0   fr3
        fldi0   fr7
        fldi0   fr11
        fldi1   fr15

        fmov.s  @%[m]+, fr0
        add     #28, %[m]
        pref    @%[m]
        add     #-28, %[m]
        fmov.s  @%[m]+, fr4
        fmov.s  @%[m]+, fr8
        fmov.s  @%[m]+, fr12

        fmov.s  @%[m]+, fr1
        fmov.s  @%[m]+, fr5
        fmov.s  @%[m]+, fr9
        fmov.s  @%[m]+, fr13

        fmov.s  @%[m]+, fr2
        fmov.s  @%[m]+, fr6
        fmov.s  @%[m]+, fr10
        fmov.s  @%[m]+, fr14

        frchg
        ftrv    xmtrx, fv0
        ftrv    xmtrx, fv4
        ftrv    xmtrx, fv8
        ftrv    xmtrx, fv12
        frchg
    )"
    : [m] "+r" (mat)
    : "m" (*mat)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15");
}

SHZ_INLINE void shz_xmtrx_apply_3x3_sh4(const shz_mat3x3_t* matrix) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    asm volatile(R"(
        fmov.s  @%[mtx]+, fr0
        add     #32, %[mtx]
        pref    @%[mtx]
        add     #-32, %[mtx]
        fmov.s  @%[mtx]+, fr1
        fmov.s  @%[mtx]+, fr2
        fldi0   fr3

        fmov.s  @%[mtx]+, fr4
        fmov.s  @%[mtx]+, fr5
        fmov.s  @%[mtx]+, fr6
        fldi0   fr7

        ftrv    xmtrx, fv0

        fmov.s  @%[mtx]+, fr8
        fmov.s  @%[mtx]+, fr9
        fmov.s  @%[mtx]+, fr10
        fldi0   fr11

        ftrv    xmtrx, fv4

        fschg
        fmov    xd12, dr12
        fmov    xd14, dr14
        fschg

        ftrv    xmtrx, fv8

        frchg
    )"
    : [mtx] "+r" (matrix)
    : "m" (*matrix)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15");
}

SHZ_INLINE void shz_xmtrx_apply_transpose_3x3_sh4(const shz_mat3x3_t* matrix) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    uintptr_t pref;

    asm volatile(R"(
        pref    @%[m]
        mov     %[m], %[p]
        fldi0   fr3
        add     #32, %[p]
        fldi0   fr7
        fldi0   fr11

        fmov.s  @%[m]+, fr0
        pref    @%[p]
        fmov.s  @%[m]+, fr4
        fmov.s  @%[m]+, fr8

        fmov.s  @%[m]+, fr1
        fmov.s  @%[m]+, fr5
        fmov.s  @%[m]+, fr9

        fmov.s  @%[m]+, fr2
        fmov.s  @%[m]+, fr6
        ftrv    xmtrx, fv0

        fmov.s  @%[m], fr10
        ftrv    xmtrx, fv4

        fschg
        ftrv    xmtrx, fv8
        fmov    dr0, xd0
        fmov    dr2, xd2
        fmov    dr4, xd4
        fmov    dr6, xd6
        fmov    dr8, xd8
        fmov    dr10, xd10
        fschg
    )"
    : [m] "+&r" (matrix), [p] "=&r" (pref)
    : "m" (*matrix)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11");
}

SHZ_INLINE void shz_xmtrx_apply_2x2_sh4(const shz_mat2x2_t* matrix) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    asm volatile(R"(
        pref    @%[mtx]
        fschg

        fldi0   fr2
        fldi0   fr3
        fmov    dr2, dr6

        fmov.d  @%[mtx]+, dr0
        fmov.d  @%[mtx]+, dr4

        ftrv    xmtrx, fv0
        ftrv    xmtrx, fv4

        fmov    dr0, xd0
        fmov    dr2, xd2
        fmov    dr4, xd4
        fmov    dr6, xd6

        fschg
    )"
    : [mtx] "+r" (matrix)
    : "m" (*matrix)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7");
}

SHZ_FORCE_INLINE void shz_xmtrx_set_translation_sh4(float x, float y, float z) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float fr4 asm("fr4") = x;
    register float fr5 asm("fr5") = y;
    register float fr6 asm("fr6") = z;

    asm volatile(R"(
        fschg
        flds    fr6, fpul
        frchg
        fmov    xd4, dr12
        fschg
        fsts    fpul, fr14
        frchg
    )"
    :
    : "f" (fr4), "f" (fr5), "f" (fr6)
    : "fpul");
}

SHZ_FORCE_INLINE void shz_xmtrx_set_scale_sh4(float x, float y, float z) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float fr4 asm("fr4") = x;
    register float fr5 asm("fr5") = z;
    register float fr7 asm("fr7") = y;
    uintptr_t zero;

    asm volatile(R"(
        mov     #0, %[z]
        frchg
        lds     %[z], fpul
        fschg
        fmov    xd4, dr0
        float   fpul, fr2
        fmov    xd6, dr4
        fschg
        float   fpul, fr4
        fmov    fr1, fr10
        float   fpul, fr8
        fldi0   fr9
        float   fpul, fr1
        fldi0   fr6
        frchg
    )"
    : [z] "=r" (zero)
    : "f" (fr4), "f" (fr5), "f" (fr7)
    : "fpul");
}

SHZ_FORCE_INLINE shz_vec3_t shz_xmtrx_get_translation_sh4(void) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float fr4 asm("fr4");
    register float fr5 asm("fr5");
    register float fr6 asm("fr6");

    asm volatile(R"(
        fschg
        fmov  xd12, dr4
        fmov  xd14, dr6
        fschg
    )"
    : "=f" (fr4), "=f" (fr5), "=f" (fr6)
    :
    : "fr7");

    return shz_vec3_init(fr4, fr5, fr6);
}

SHZ_INLINE shz_vec3_t shz_xmtrx_get_scale_sh4(void) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float fr3  asm("fr3");
    register float fr6  asm("fr6");
    register float fr10 asm("fr10");
    uintptr_t zero;

    asm volatile(R"(
        mov       #0, %[z]
        fschg
        lds       %[z], fpul
        mov       #4, %[z]
        fmov      xd2, dr10
        shll16    %[z]
        fmov      xd6, dr6
        float     fpul, fr11
        fmov      xd10, dr2
        float     fpul, fr7
        fmov      xd0, dr8
        float     fpul, fr3
        fmov      xd4, dr4
        shll8     %[z]
        fmov      xd8, dr0
        fipr      fv8, fv8
        lds       %[z], fpul
        fipr      fv4, fv4
        fsts      fpul, fr10
        fipr      fv0, fv0
        fsts      fpul, fr6
        fadd      fr11, fr10
        fadd      fr7, fr6
        fsqrt     fr3
        fsrra     fr10
        fsrra     fr6
        fmul      fr11, fr10
        fmul      fr7, fr6
        fschg
    )"
    : "=f" (fr3), "=f" (fr6), "=f" (fr10),
       [z] "=r" (zero)
    :
    : "fpul", "fr0", "fr1", "fr2", "fr4",
      "fr5", "fr7", "fr8", "fr9", "fr11");

    return shz_vec3_init(fr10, fr6, fr3);
}

SHZ_FORCE_INLINE void shz_xmtrx_add_translation_sh4(float x, float y, float z) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float fr4 asm("fr4") = x;
    register float fr5 asm("fr5") = y;
    register float fr6 asm("fr6") = z;

    asm volatile(R"(
        fschg
        fmov    xd12, dr8
        fmov    xd14, dr10
        fadd    fr4, fr8
        fadd    fr5, fr9
        fadd    fr6, fr10
        fmov    dr8, xd12
        fmov    dr10, xd14
        fschg
    )"
    :
    : "f" (fr4), "f" (fr5), "f" (fr6)
    : "fr8", "fr9", "fr10", "fr11");
}

SHZ_FORCE_INLINE void shz_xmtrx_scale_3x3_sh4(float x, float y, float z) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float fr4 asm("fr4") = x;
    register float fr5 asm("fr5") = y;
    register float fr6 asm("fr6") = z;

    asm volatile(R"(
        fschg
        fmov    xd12, dr0
        fmov    dr4, xd12
        frchg
        fmov    dr14, xd2
        fmov    xd6, dr14
        fmul    fr12, fr0
        fmul    fr12, fr1
        fmul    fr12, fr2
        fmul    fr13, fr4
        fmul    fr13, fr5
        fmul    fr13, fr6
        fmov    xd0, dr12
        fmul    fr14, fr8
        fmul    fr14, fr9
        fmul    fr14, fr10
        fmov    xd2, dr14
        frchg
        fschg
    )"
    :
    : "f" (fr4), "f" (fr5), "f" (fr6)
    : "fr0", "fr1", "fr2", "fr3");
}

SHZ_INLINE void shz_xmtrx_rotate_dir_sh4(float angle, float x, float y, float z) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float fr12 asm("fr12") = x;
    register float fr13 asm("fr13") = y;
    register float fr14 asm("fr14") = z;
    register float fr15 asm("fr15") = angle * SHZ_FSCA_RAD_FACTOR;

    asm volatile(R"(
        ftrc    fr15, fpul
        fldi1   fr15                ! fr15 = 1
        fsca    fpul, dr8           ! fr8  = s, fr9 = c
        fmov    fr8, fr10           ! fr10 = s
        fmov    fr8, fr7            ! fr7  = s
        fsub    fr9, fr15           ! fr15 = t = 1-c
        fmov    fr8, fr11           ! fr11 = s
        fmul    fr14, fr7           ! fr7  = z*s
        fmov    fr15, fr0           ! fr0  = t
        fmul    fr13, fr11          ! fr11 = y*s
        fmov    fr7, fr1            ! fr1  = z*s
        fmul    fr12, fr0           ! fr0  = x*t
        fmov    fr11, fr8           ! fr8  = y*s
        fmac    fr0, fr13, fr1      ! fr1  = x*y*t + z*s  => XF1
        fneg    fr11                ! fr11 = -y*s
        fmac    fr0, fr14, fr8      ! fr8  = x*z*t + y*s  => XF8
        fmov    fr11, fr2           ! fr2  = -y*s
        fneg    fr7                 ! fr7  = -z*s
        fmac    fr0, fr14, fr2      ! fr2  = x*z*t - y*s  => XF2
        fmov    fr7, fr4            ! fr4  = -z*s
        fmac    fr0, fr13, fr4      ! fr4  = x*y*t - z*s  => XF4
        fmov    fr9, fr6            ! fr6  = c
        fmov    fr10, fr3           ! fr3  = s
        fmac    fr0, fr12, fr6      ! fr6  = x*x*t + c    => XF0
        fmov    fr15, fr0           ! fr0  = t
        fmul    fr12, fr3           ! fr3  = x*s
        fmov    fr9, fr5            ! fr5  = c
        fmul    fr13, fr0           ! fr0  = y*t
        flds    fr6, fpul           ! fpul = XF0 value
        fmov    fr3, fr6            ! fr6  = x*s
        fmac    fr0, fr13, fr5      ! fr5  = y*y*t + c    => XF5
        fneg    fr3                 ! fr3  = -x*s
        fmac    fr0, fr14, fr6      ! fr6  = y*z*t + x*s  => XF6
        fmov    fr9, fr10           ! fr10 = c
        fmul    fr14, fr15          ! fr15 = z*t
        fmov    fr3, fr9            ! fr9  = -x*s
        fmac    fr0, fr14, fr9      ! fr9  = y*z*t - x*s  => XF9
        fldi0   fr7                 ! fr7  = 0            => XF7
        ftrv    xmtrx, fv4
        fmov    fr15, fr0           ! fr0  = z*t
        fmac    fr0, fr14, fr10     ! fr10 = z*z*t + c    => XF10
        fsts    fpul, fr0           ! fr0                 => XF0
        fldi0   fr11                ! fr11 = 0            => XF11
        fldi0   fr3                 ! fr3  = 0            => XF3
        fschg
        ftrv    xmtrx, fv8
        fmov    xd12, dr12          ! fr12, fr13          => XF12, XF13
        ftrv    xmtrx, fv0
        fmov    xd14, dr14          ! fr14, fr15          => XF14, XF15
        fschg
        frchg
    )"
    : "+f" (fr12), "+f" (fr13), "+f" (fr14), "+f" (fr15)
    :
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fpul");
}

SHZ_INLINE void shz_xmtrx_rotate_dir_u16_sh4(uint16_t radians16, float x, float y, float z) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float fr12 asm("fr12") = x;
    register float fr13 asm("fr13") = y;
    register float fr14 asm("fr14") = z;
    register float fr15 asm("fr15");

    asm volatile(R"(
        lds     %[angle], fpul
        fldi1   fr15                ! fr15 = 1
        fsca    fpul, dr8           ! fr8  = s, fr9 = c
        fmov    fr8, fr10           ! fr10 = s
        fmov    fr8, fr7            ! fr7  = s
        fsub    fr9, fr15           ! fr15 = t = 1-c
        fmov    fr8, fr11           ! fr11 = s
        fmul    fr14, fr7           ! fr7  = z*s
        fmov    fr15, fr0           ! fr0  = t
        fmul    fr13, fr11          ! fr11 = y*s
        fmov    fr7, fr1            ! fr1  = z*s
        fmul    fr12, fr0           ! fr0  = x*t
        fmov    fr11, fr8           ! fr8  = y*s
        fmac    fr0, fr13, fr1      ! fr1  = x*y*t + z*s  => XF1
        fneg    fr11                ! fr11 = -y*s
        fmac    fr0, fr14, fr8      ! fr8  = x*z*t + y*s  => XF8
        fmov    fr11, fr2           ! fr2  = -y*s
        fneg    fr7                 ! fr7  = -z*s
        fmac    fr0, fr14, fr2      ! fr2  = x*z*t - y*s  => XF2
        fmov    fr7, fr4            ! fr4  = -z*s
        fmac    fr0, fr13, fr4      ! fr4  = x*y*t - z*s  => XF4
        fmov    fr9, fr6            ! fr6  = c
        fmov    fr10, fr3           ! fr3  = s
        fmac    fr0, fr12, fr6      ! fr6  = x*x*t + c    => XF0
        fmov    fr15, fr0           ! fr0  = t
        fmul    fr12, fr3           ! fr3  = x*s
        fmov    fr9, fr5            ! fr5  = c
        fmul    fr13, fr0           ! fr0  = y*t
        flds    fr6, fpul           ! fpul = XF0 value
        fmov    fr3, fr6            ! fr6  = x*s
        fmac    fr0, fr13, fr5      ! fr5  = y*y*t + c    => XF5
        fneg    fr3                 ! fr3  = -x*s
        fmac    fr0, fr14, fr6      ! fr6  = y*z*t + x*s  => XF6
        fmov    fr9, fr10           ! fr10 = c
        fmul    fr14, fr15          ! fr15 = z*t
        fmov    fr3, fr9            ! fr9  = -x*s
        fmac    fr0, fr14, fr9      ! fr9  = y*z*t - x*s  => XF9
        fldi0   fr7                 ! fr7  = 0            => XF7
        ftrv    xmtrx, fv4
        fmov    fr15, fr0           ! fr0  = z*t
        fmac    fr0, fr14, fr10     ! fr10 = z*z*t + c    => XF10
        fsts    fpul, fr0           ! fr0                 => XF0
        fldi0   fr11                ! fr11 = 0            => XF11
        fldi0   fr3                 ! fr3  = 0            => XF3
        fschg
        ftrv    xmtrx, fv8
        fmov    xd12, dr12          ! fr12, fr13          => XF12, XF13
        ftrv    xmtrx, fv0
        fmov    xd14, dr14          ! fr14, fr15          => XF14, XF15
        fschg
        frchg
    )"
    : "+f" (fr12), "+f" (fr13), "+f" (fr14), "=f" (fr15)
    : [angle] "r" (radians16)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fpul");
}

SHZ_INLINE void shz_xmtrx_rotate_sh4(float angle, float x, float y, float z) SHZ_NOEXCEPT {
    const shz_vec3_t dir = shz_vec3_normalize(shz_vec3_init(x, y, z));

    shz_xmtrx_rotate_dir_sh4(angle, dir.x, dir.y, dir.z);
}

SHZ_INLINE void shz_xmtrx_rotate_u16_sh4(uint16_t radians16, float x, float y, float z) SHZ_NOEXCEPT {
    const shz_vec3_t dir = shz_vec3_normalize(shz_vec3_init(x, y, z));

    shz_xmtrx_rotate_dir_u16_sh4(radians16, dir.x, dir.y, dir.z);
}

SHZ_INLINE void shz_xmtrx_init_rotation_quat_sh4(shz_quat_t q) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float x asm("fr4") = q.x;
    register float y asm("fr5") = q.y;
    register float z asm("fr6") = q.z;
    register float w asm("fr7") = q.w;

    asm volatile(R"(
        fschg
        fmov    dr4, xd12
        frchg
        fmov    xd6, dr14
        fschg
        fmov    fr13, fr7
        fadd    fr13, fr7
        fmov    fr14, fr11
        fadd    fr14, fr11
        fmov    fr12, fr3
        fadd    fr12, fr3
        fmov    fr12, fr1
        fmul    fr7, fr1
        fmov    fr12, fr2
        fmul    fr11, fr2
        fmov    fr13, fr6
        fmul    fr11, fr6
        fmov    fr12, fr0
        fldi1   fr5
        fneg    fr0
        fmov    fr5, fr10
        fmac    fr0, fr3, fr5
        fmov    fr1, fr4
        fmac    fr0, fr3, fr10
        fmov    fr13, fr0
        fldi1   fr12
        fneg    fr0
        fmov    fr2, fr8
        fmac    fr0, fr7, fr10
        fmov    fr6, fr9
        fmac    fr0, fr7, fr12
        fmov    fr14, fr0
        fneg    fr0
        fmac    fr0, fr11, fr5
        fldi0   fr14
        fmac    fr0, fr11, fr12
        fmov    fr15, fr0
        fmac    fr0, fr11, fr1
        fmac    fr0, fr7, fr8
        fldi0   fr13
        fmac    fr0, fr3, fr6
        fneg    fr0
        fmac    fr0, fr11, fr4
        fldi0   fr11
        fmac    fr0, fr7, fr2
        fldi0   fr7
        fmac    fr0, fr3, fr9
        fmov    fr12, fr0
        fldi0   fr3
        fldi0   fr12
        fldi1   fr15
        frchg
    )"
    :
    : [x] "f" (x), [y] "f" (y), [z] "f" (z), [w] "f" (w));
}

SHZ_INLINE void shz_xmtrx_rotate_quat_sh4(shz_quat_t q) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float x asm("fr12") = q.x;
    register float y asm("fr13") = q.y;
    register float z asm("fr14") = q.z;
    register float w asm("fr15") = q.w;

    asm volatile(R"(
        fmov    fr13, fr7
        fadd    fr13, fr7
        fmov    fr14, fr11
        fadd    fr14, fr11
        fmov    fr12, fr3
        fadd    fr12, fr3
        fmov    fr12, fr1
        fmul    fr7, fr1
        fmov    fr12, fr2
        fmul    fr11, fr2
        fmov    fr13, fr6
        fmul    fr11, fr6
        fmov    fr12, fr0
        fldi1   fr5
        fneg    fr0
        fmov    fr5, fr10
        fmac    fr0, fr3, fr5
        fmov    fr1, fr4
        fmac    fr0, fr3, fr10
        fmov    fr13, fr0
        fldi1   fr12
        fneg    fr0
        fmov    fr2, fr8
        fmac    fr0, fr7, fr10
        fmov    fr6, fr9
        fmac    fr0, fr7, fr12
        fmov    fr14, fr0
        fneg    fr0
        fmac    fr0, fr11, fr5
        fmac    fr0, fr11, fr12
        fmov    fr15, fr0
        fmac    fr0, fr11, fr1
        fmac    fr0, fr7, fr8
        fmac    fr0, fr3, fr6
        fneg    fr0
        fmac    fr0, fr11, fr4
        fldi0   fr11
        fmac    fr0, fr7, fr2
        fldi0   fr7
        fmac    fr0, fr3, fr9
        fmov    fr12, fr0
        fschg
        fldi0   fr3
        ftrv    xmtrx, fv4
        fmov    xd12, dr12
        ftrv    xmtrx, fv0
        fmov    xd14, dr14
        ftrv    xmtrx, fv8
        fschg
        frchg
    )"
    : [x] "+f" (x), [y] "+f" (y), [z] "+f" (z), [w] "+f" (w)
    :
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5",
      "fr6", "fr7", "fr8", "fr9", "fr10", "fr11");
}

SHZ_INLINE void shz_xmtrx_transpose_sh4(void) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    asm volatile (R"(
        frchg

        flds    fr1, fpul
        fmov    fr4, fr1
        fsts    fpul, fr4

        flds    fr2, fpul
        fmov    fr8, fr2
        fsts    fpul, fr8

        flds    fr3, fpul
        fmov    fr12, fr3
        fsts    fpul, fr12

        flds    fr6, fpul
        fmov    fr9, fr6
        fsts    fpul, fr9

        flds    fr7, fpul
        fmov    fr13, fr7
        fsts    fpul, fr13

        flds    fr11, fpul
        fmov    fr14, fr11
        fsts    fpul, fr14

        frchg
    )"
    :
    :
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_lookat_sh4(shz_vec3_t eye,
                                     shz_vec3_t center,
                                     shz_vec3_t up) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    register float fr8  asm("fr8")  = center.x;
    register float fr9  asm("fr9")  = center.y;
    register float fr10 asm("fr10") = center.z;

    register float fr12 asm("fr12") = eye.x;
    register float fr13 asm("fr13") = eye.y;
    register float fr14 asm("fr14") = eye.z;

    register float fr4 asm("fr4") = up.x;
    register float fr5 asm("fr5") = up.y;
    register float fr6 asm("fr6") = up.z;

    asm volatile(R"(
        /* z = position - target */
        fneg    fr8
        fadd    fr12, fr8
        fneg    fr9
        fadd    fr13, fr9
        fneg    fr10
        fadd    fr14, fr10
        fldi0   fr11
        fipr    fv8, fv8

        fsrra   fr11
        fmul    fr11, fr8
        fmul    fr11, fr9
        fmul    fr11, fr10
        fldi0   fr11
        fipr    fv12, fv8

        /* x = cross(up, z) */
        fmov    fr6, fr15
        fmul    fr9, fr15
        fmov    fr5, fr0
        fmul    fr10, fr0
        fmov    fr4, fr3
        fmul    fr10, fr3
        fsub    fr15, fr0
        fmov    fr6, fr1
        fmul    fr8, fr1
        fmov    fr4, fr2
        fmul    fr9, fr2
        fmov    fr5, fr15
        fmul    fr8, fr15
        fsub    fr3, fr1
        fldi0   fr3
        fsub    fr15, fr2
        fipr    fv0, fv0

        fsrra   fr3
        fmul    fr3, fr0
        fmul    fr3, fr1
        fmul    fr3, fr2
        fldi0   fr3
        fipr    fv12, fv0

        /* y = cross(z, x) */
        fmov    fr10, fr15
        fmul    fr1, fr15
        fmov    fr9, fr4
        fmul    fr2, fr4
        fmov    fr8, fr7
        fmul    fr2, fr7
        fsub    fr15, fr4
        fmov    fr10, fr5
        fmul    fr0, fr5
        fmov    fr8, fr6
        fmul    fr1, fr6
        fmov    fr9, fr15
        fmul    fr0, fr15
        fsub    fr7, fr5
        fldi0   fr7
        fsub    fr15, fr6
        fldi0   fr15
        fipr    fv12, fv4

        fneg    fr3
        fneg    fr11
        fneg    fr7
        fmov    fr3, fr12
        fmov    fr7, fr13
        fmov    fr11, fr14
        fldi1   fr15
        ftrv    xmtrx, fv12

        fmov    fr1, fr11
        fmov    fr2, fr3
        fmov    fr6, fr7

        fmov    fr4, fr1
        fmov    fr8, fr2
        fmov    fr11, fr4
        fmov    fr9, fr11
        fmov    fr3, fr8
        fmov    fr7, fr9

        fldi0   fr3
        ftrv    xmtrx, fv0
        fldi0   fr7
        fmov    fr11, fr6
        ftrv    xmtrx, fv4
        fldi0   fr11
        ftrv    xmtrx, fv8

        frchg
    )"
    : "+f" (fr4), "+f" (fr5), "+f" (fr6),
      "+f" (fr8), "+f" (fr9), "+f" (fr10),
      "+f" (fr12), "+f" (fr13), "+f" (fr14)
    :
    : "fr0", "fr1", "fr2", "fr3", "fr7", "fr11", "fr15");
}


SHZ_INLINE void shz_xmtrx_ortho_sh4(float left, float right, float bottom, float top, float znear, float zfar) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    shz_vec3_t box   = shz_vec3_inv(shz_vec3_init(right - left, top - bottom, zfar - znear));
    shz_vec3_t scale = shz_vec3_mul(shz_vec3_init(2.0f, 2.0f, -2.0f), box);
    shz_vec3_t trans = shz_vec3_mul(shz_vec3_init(-(right + left), -(top + bottom), -(zfar + znear)), box);

    asm volatile(R"(
        fmov.s  @%[s]+, fr0
        fldi0   fr1
        fldi0   fr2
        fldi0   fr3
        fldi0   fr4
        ftrv    xmtrx, fv0

        fmov.s  @%[s]+, fr5
        fldi0   fr6
        fldi0   fr7
        fldi0   fr8
        ftrv    xmtrx, fv4

        fldi0   fr9
        fmov.s  @%[s], fr10
        fldi0   fr11
        fmov.s  @%[t]+, fr12
        add     #-8, %[s]
        ftrv    xmtrx, fv8

        fmov.s  @%[t]+, fr13
        fmov.s  @%[t], fr14
        fldi1   fr15
        add     #-8, %[t]
        ftrv    xmtrx, fv12

        frchg
    )"
    :
    : [s] "u" (&scale), [t] "u" (&trans),
          "m"  (scale),     "m" (trans)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15");
}

SHZ_INLINE void shz_xmtrx_frustum_sh4(float left, float right, float bottom, float top, float znear, float zfar) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    const float values[6] = {
        2.0f * znear / (right - left),
        2.0f * znear / (top - bottom),
        (right + left) / (right - left),
        (top + bottom) / (top - bottom),
        -(zfar + znear) / (zfar - znear),
        -(2.0f * zfar * znear) / (zfar - znear)
    };
    const float *p = values;

    asm volatile(R"(
        fmov.s  @%0+, fr0
        fldi0   fr1
        fldi0   fr2
        fldi0   fr3
        ftrv    xmtrx, fv0

        fldi0   fr4
        fmov.s  @%0+, fr5
        fldi0   fr6
        fldi0   fr7
        ftrv    xmtrx, fv4

        fmov.s  @%0+, fr8
        fmov.s  @%0+, fr9
        fmov.s  @%0+, fr10
        fldi1   fr11
        fneg    fr11
        ftrv    xmtrx, fv8

        fldi0   fr12
        fldi0   fr13
        fmov.s  @%0+, fr14
        fldi0   fr15
        ftrv    xmtrx, fv12

        frchg
    )"
    : "+&r" (p)
    : "m" (*(const float (*)[6])values)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15");
}

// ****************************************************************
// void shz_xmtrx_perspective(float f, float a, float nz)
// ****************************************************************
//  fr[n + 0] | fr[n + 4] | fr[n + 8] | fr[n + 12]
// -----------+-----------+-----------+-----------
// cot(f)/a   | 0.0f      | 0.0f      | 0.0f
// 	0.0f      | cot(f)    | 0.0f      | 0.0f
// 	0.0f      | 0.0f      | 0.0f      | nz
// 	0.0f      | 0.0f      | -1.0f     | 0.0f
// ****************************************************************
SHZ_INLINE void shz_xmtrx_perspective_sh4(float fov, float aspect, float znear) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float f asm("fr4") = fov * 0.5f * SHZ_FSCA_RAD_FACTOR;
    register float a asm("fr5") = aspect;
    register float n asm("fr6") = znear;

    asm volatile(R"(
        fmov    fr5, fr7
        fmul    fr7, fr7
        fsrra   fr7
        fschg
        ftrc    fr4, fpul
        fsca    fpul, dr4
        fdiv    fr4, fr5

        fmov    xd8, dr8
        fmul    fr6, fr8
        fmov    xd10, dr10
        fmul    fr6, fr9
        fmul    fr6, fr10
        fmul    fr6, fr11

        fmov    xd12, xd8
        fmov    xd14, xd10
        fmov    dr8, xd12
        fmov    dr10, xd14

        fmov    xd4, dr8
        fmul    fr5, fr8
        fmul    fr5, fr9
        fmov    xd6, dr10
        fmul    fr5, fr10
        fmul    fr5, fr11
        fmov    dr8, xd4
        fmov    dr10, xd6

        fmov    xd0, dr8
        fmul    fr7, fr5
        fmov    xd2, dr10
        fmul    fr5, fr8
        fmul    fr5, fr9
        fmul    fr5, fr10
        fmul    fr5, fr11
        fmov    dr8, xd0
        fmov    dr10, xd2

        frchg
        fneg    fr8
        fneg    fr9
        fneg    fr10
        fneg    fr11
        frchg

        fschg
    )"
    :
    : "f"(f), "f"(a), "f"(n)
    : "fpul", "fr7", "fr8", "fr9", "fr10", "fr11");
}

// ****************************************************************
// shz_xmtrx_init_screen(float w, float h)
// ****************************************************************
//  fr[n + 0] | fr[n + 4] | fr[n + 8] | fr[n + 12]
// -----------+-----------+-----------+-----------
//	w*0.5f    | 0.0f      | 0.0f      | w*0.5f
// 	0.0f      | -h*0.5f   | 0.0f      | h*0.5f
// 	0.0f      | 0.0f      | 1.0f      | 0.0f
//  0.0f      | 0.0f      | 0.0f      | 1.0f
// ****************************************************************
SHZ_INLINE void shz_xmtrx_init_screen_sh4(float width, float height) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    uintptr_t zero;

    register float w asm("fr4") = width  * 0.5f;
    register float h asm("fr5") = height * 0.5f;

    asm volatile(R"(
        mov     #0, %[z]
        frchg
        lds     %[z], fpul
        fschg
        fmov    xd4, dr12
        fldi1   fr15
        float   fpul, fr2
        fldi0   fr3
        float   fpul, fr1
        fmov    dr2, dr6
        fldi1   fr10
        fmov    dr2, dr8
        float   fpul, fr4
        fldi0   fr11
        fschg
        fmov    fr13, fr5
        float   fpul, fr14
        fmov    fr12, fr0
        fneg    fr5
        frchg
    )"
    : [z] "=r" (zero)
    : "f" (w), "f" (h));
}

// ****************************************************************
// shz_xmtrx_screen(float w, float h)
// ****************************************************************
//  fr[n + 0] | fr[n + 4] | fr[n + 8] | fr[n + 12]
// -----------+-----------+-----------+-----------
//	w*0.5f    | 0.0f      | 0.0f      | w*0.5f
// 	0.0f      | -h*0.5f   | 0.0f      | h*0.5f
// 	0.0f      | 0.0f      | 1.0f      | 0.0f
//  0.0f      | 0.0f      | 0.0f      | 1.0f
// ****************************************************************
SHZ_INLINE void shz_xmtrx_screen_sh4(float width, float height) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float w asm("fr4") = width * 0.5f;
    register float h asm("fr5") = height * 0.5f;

    asm volatile(R"(
        fldi0   fr6
        fldi1   fr7
        fmov    fr4, fr8
        fmov    fr5, fr9
        ftrv    xmtrx, fv4
        fschg
        fneg    fr9
        fmov    xd0, dr10
        fmul    fr8, fr10
        fmul    fr8, fr11
        fmov    dr4, xd12
        fmov    dr6, xd14
        fmov    xd2, dr4
        fmul    fr8, fr4
        fmul    fr8, fr5
        fmov    dr10, xd0
        fmov    xd4, dr6
        fmul    fr9, fr6
        fmul    fr9, fr7
        fmov    dr4, xd2
        fmov    xd6, dr10
        fmul    fr9, fr10
        fmul    fr9, fr11
        fmov    dr6, xd4
        fmov    dr10, xd6
        fschg
    )"
    :
    : "f"(w), "f"(h)
    : "fr6", "fr7", "fr8", "fr9", "fr10", "fr11");
}

SHZ_INLINE void shz_xmtrx_init_permutation_wxyz_sh4(void) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    uintptr_t zero;

    asm volatile(R"(
        mov     #0, %[z]
        frchg
        lds     %[z], fpul
        fldi1   fr1
        float   fpul, fr0
        fldi1   fr6
        float   fpul, fr7
        fldi0   fr2
        fschg
        fldi0   fr3
        frchg
        fmov    xd0, xd10
        fmov    xd6, xd12
        fmov    xd2, xd4
        fmov    xd2, xd8
        fmov    xd2, xd14
        fschg
    )"
    : [z] "=r" (zero)
    :
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_init_permutation_yzwx_sh4(void) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    uintptr_t zero;

    asm volatile(R"(
        mov     #0, %[z]
        frchg
        lds     %[z], fpul
        fldi1   fr3
        float   fpul, fr0
        fldi1   fr4
        float   fpul, fr1
        fldi0   fr2
        fschg
        fldi0   fr5
        frchg
        fmov    xd0, xd6
        fmov    xd2, xd8
        fmov    xd0, xd10
        fmov    xd0, xd12
        fmov    xd4, xd14
        fschg
    )"
    : [z] "=r" (zero)
    :
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_init_permutation_wzyx_sh4(void) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    uintptr_t zero;

    asm volatile(R"(
        mov     #0, %[z]
        frchg
        lds     %[z], fpul
        fldi1   fr3
        float   fpul, fr0
        fldi1   fr6
        float   fpul, fr1
        fldi0   fr2
        fschg
        fldi0   fr7
        frchg
        fmov    xd0, xd4
        fmov    xd2, xd8
        fmov    xd0, xd10
        fmov    xd6, xd12
        fmov    xd0, xd14
        fschg
    )"
    : [z] "=r" (zero)
    :
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_permute_yzwx_sh4(void) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    asm volatile(R"(
        fschg
        fmov    xd0, dr4
        fmov    xd2, dr6
        fmov    xd12, xd0
        fmov    xd14, xd2
        fmov    xd8, xd12
        fmov    xd10, xd14
        fmov    xd4, xd8
        fmov    xd6, xd10
        fmov    dr4, xd4
        fmov    dr6, xd6
        fschg
    )"
    :
    :
    : "fr4", "fr5", "fr6", "fr7");
}

SHZ_INLINE void shz_xmtrx_permute_wxyz_sh4(void) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    asm volatile(R"(
        fschg
        fmov    xd0, dr4
        fmov    xd2, dr6
        fmov    xd4, xd0
        fmov    xd6, xd2
        fmov    xd8, xd4
        fmov    xd10, xd6
        fmov    xd12, xd8
        fmov    xd14, xd10
        fmov    dr4, xd12
        fmov    dr6, xd14
        fschg
    )"
    :
    :
    : "fr4", "fr5", "fr6", "fr7");
}

SHZ_INLINE void shz_xmtrx_permute_wzyx_sh4(void) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    asm volatile(R"(
        fschg
        fmov    xd0, dr4
        fmov    xd2, dr6
        fmov    xd12, xd0
        fmov    xd14, xd2
        fmov    dr4, xd12
        fmov    dr6, xd14
        fmov    xd4, dr4
        fmov    xd6, dr6
        fmov    xd8, xd4
        fmov    xd10, xd6
        fmov    dr4, xd8
        fmov    dr6, xd10
        fschg
    )"
    :
    :
    : "fr4", "fr5", "fr6", "fr7");
}

SHZ_INLINE void shz_xmtrx_apply_self_sh4(void) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    asm volatile(R"(
        fschg
        fmov    xd0, dr0
        fmov    xd2, dr2
        ftrv    xmtrx, fv0

        fmov    xd4, dr4
        fmov    xd6, dr6
        ftrv    xmtrx, fv4

        fmov    xd8, dr8
        fmov    xd10, dr10
        ftrv    xmtrx, fv8

        fmov    xd12, dr12
        fmov    xd14, dr14

        fschg
        ftrv    xmtrx, fv12
        frchg
    )"
    :
    :
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15");
}

/* This routine and its optimization tricks are from World Series Baseball 2k2.
   Credit for it goes to John Brooks, its lead technologist. */
SHZ_FORCE_INLINE void shz_xmtrx_translate_sh4(float x, float y, float z) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float fr4 asm("fr4") = x;
    register float fr5 asm("fr5") = y;
    register float fr6 asm("fr6") = z;
    register float fr7 asm("fr7") = 1.0f;

    asm volatile(R"(
        ftrv    xmtrx, fv4
        fschg
        fmov    dr4, xd12
        fmov    dr6, xd14
        fschg
    )"
    : "+f" (fr4), "+f" (fr5), "+f" (fr6), "+f" (fr7));
}

SHZ_FORCE_INLINE void shz_xmtrx_scale_sh4(float x, float y, float z) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float fr4 asm("fr4") = x;
    register float fr5 asm("fr5") = y;
    register float fr6 asm("fr6") = z;

    asm volatile(R"(
        fschg
        fmov    xd12, dr0
        fmov    dr4, xd12
        frchg
        fmov    dr14, xd2
        fmov    xd6, dr14
        fmul    fr12, fr0
        fmul    fr12, fr1
        fmul    fr12, fr2
        fmul    fr12, fr3
        fmul    fr13, fr4
        fmul    fr13, fr5
        fmul    fr13, fr6
        fmul    fr13, fr7
        fmov    xd0, dr12
        fmul    fr14, fr8
        fmul    fr14, fr9
        fmul    fr14, fr10
        fmul    fr14, fr11
        fmov    xd2, dr14
        frchg
        fschg
    )"
    :
    : "f" (fr4), "f" (fr5), "f" (fr6)
    : "fr0", "fr1", "fr2", "fr3");
}

SHZ_INLINE void shz_xmtrx_rotate_x_sh4(float x) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    x *= SHZ_FSCA_RAD_FACTOR;

    asm volatile(R"(
        ftrc    %0, fpul

        fldi0   fr7
        fsca    fpul, dr4
        fldi0   fr8
        fldi0   fr11

        fmov    fr4, fr9
        fmov    fr5, fr10
        fneg    fr9

        fmov    fr4, fr6
        fldi0   fr4

        ftrv    xmtrx, fv8
        ftrv    xmtrx, fv4

        fschg
        fmov    dr8, xd8
        fmov    dr10, xd10
        fmov    dr4, xd4
        fmov    dr6, xd6
        fschg
    )"
    :
    : "f" (x)
    : "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "fr10", "fr11", "fpul");
}

SHZ_INLINE void shz_xmtrx_rotate_y_sh4(float y) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    y *= SHZ_FSCA_RAD_FACTOR;

    asm volatile(R"(
        ftrc    %0, fpul

        fldi0   fr9
        fsca    fpul, dr6
        fldi0   fr11
        fmov    fr6, fr8
        fmov    fr7, fr10
        fmov    fr7, fr4
        fldi0   fr5
        ftrv    xmtrx, fv8

        fneg    fr6
        fldi0   fr7
        ftrv    xmtrx, fv4

        fschg
        fmov    dr8, xd8
        fmov    dr10, xd10
        fmov    dr4, xd0
        fmov    dr6, xd2
        fschg
    )"
    :
    : "f" (y)
    : "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "fr10", "fr11", "fpul");
}

SHZ_INLINE void shz_xmtrx_rotate_z_sh4(float z) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    z *= SHZ_FSCA_RAD_FACTOR;

    asm volatile(R"(
        ftrc    %0, fpul

        fldi0   fr2
        fsca    fpul, dr4
        fldi0   fr3
        fmov    fr4, fr1
        fmov    fr5, fr0

        fneg    fr4
        fldi0   fr6
        fldi0   fr7

        ftrv    xmtrx, fv0
        ftrv    xmtrx, fv4

        fschg
        fmov    dr0, xd0
        fmov    dr2, xd2
        fmov    dr4, xd4
        fmov    dr6, xd6
        fschg
    )"
    :
    : "f" (z)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "fpul");
}

SHZ_INLINE void shz_xmtrx_rotate_x_u16_sh4(uint16_t radians16) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    asm volatile(R"(
        lds     %0, fpul

        fldi0   fr7
        fsca    fpul, dr4
        fldi0   fr8
        fldi0   fr11

        fmov    fr4, fr9
        fmov    fr5, fr10
        fneg    fr9

        fmov    fr4, fr6
        fldi0   fr4

        ftrv    xmtrx, fv8
        ftrv    xmtrx, fv4

        fschg
        fmov    dr8, xd8
        fmov    dr10, xd10
        fmov    dr4, xd4
        fmov    dr6, xd6
        fschg
    )"
    :
    : "r" (radians16)
    : "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "fr10", "fr11", "fpul");
}

SHZ_INLINE void shz_xmtrx_rotate_y_u16_sh4(uint16_t radians16) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    asm volatile(R"(
        lds     %0, fpul

        fldi0   fr9
        fsca    fpul, dr6
        fldi0   fr11
        fmov    fr6, fr8
        fmov    fr7, fr10
        fmov    fr7, fr4
        fldi0   fr5
        ftrv    xmtrx, fv8

        fneg    fr6
        fldi0   fr7
        ftrv    xmtrx, fv4

        fschg
        fmov    dr8, xd8
        fmov    dr10, xd10
        fmov    dr4, xd0
        fmov    dr6, xd2
        fschg
    )"
    :
    : "r" (radians16)
    : "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "fr10", "fr11", "fpul");
}

SHZ_INLINE void shz_xmtrx_rotate_z_u16_sh4(uint16_t radians16) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    asm volatile(R"(
        lds     %0, fpul

        fldi0   fr2
        fsca    fpul, dr4
        fldi0   fr3
        fmov    fr4, fr1
        fmov    fr5, fr0

        fneg    fr4
        fldi0   fr6
        fldi0   fr7

        ftrv    xmtrx, fv0
        ftrv    xmtrx, fv4

        fschg
        fmov    dr0, xd0
        fmov    dr2, xd2
        fmov    dr4, xd4
        fmov    dr6, xd6
        fschg
    )"
    :
    : "r" (radians16)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "fpul");
}


SHZ_INLINE void shz_xmtrx_rotate_x_yz_sh4(float y, float z) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float fr4  asm("fr4")  = 0.0f;
    register float fr5  asm("fr5")  = z;
    register float fr6  asm("fr6")  = -y;
    register float fr7  asm("fr7")  = 0.0f;
    register float fr8  asm("fr8")  = 0.0f;
    register float fr9  asm("fr9")  = y;
    register float fr10 asm("fr10") = z;
    register float fr11 asm("fr11") = 0.0f;

    asm volatile(R"(
        ftrv    xmtrx, fv4
        ftrv    xmtrx, fv8
        fschg
        fmov    dr4, xd4
        fmov    dr6, xd6
        fmov    dr8, xd8
        fmov    dr10, xd10
        fschg
    )"
    : "+f" (fr4), "+f" (fr5), "+f" (fr6), "+f" (fr7),
      "+f" (fr8), "+f" (fr9), "+f" (fr10), "+f" (fr11));
}

SHZ_INLINE void shz_xmtrx_rotate_y_xz_sh4(float x, float z) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float fr4  asm("fr4")  = z;
    register float fr5  asm("fr5")  = 0.0f;
    register float fr6  asm("fr6")  = -x;
    register float fr7  asm("fr7")  = 0.0f;
    register float fr8  asm("fr8")  = x;
    register float fr9  asm("fr9")  = 0.0f;
    register float fr10 asm("fr10") = z;
    register float fr11 asm("fr11") = 0.0f;

    asm volatile(R"(
        ftrv    xmtrx, fv4
        ftrv    xmtrx, fv8
        fschg
        fmov    dr4, xd0
        fmov    dr6, xd2
        fmov    dr8, xd8
        fmov    dr10, xd10
        fschg
    )"
    : "+f" (fr4), "+f" (fr5), "+f" (fr6), "+f" (fr7),
      "+f" (fr8), "+f" (fr9), "+f" (fr10), "+f" (fr11));
}

SHZ_INLINE void shz_xmtrx_rotate_z_xy_sh4(float x, float y) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float fr4  asm("fr4")  = x;
    register float fr5  asm("fr5")  = y;
    register float fr6  asm("fr6")  = 0.0f;
    register float fr7  asm("fr7")  = 0.0f;
    register float fr8  asm("fr8")  = -y;
    register float fr9  asm("fr9")  = x;
    register float fr10 asm("fr10") = 0.0f;
    register float fr11 asm("fr11") = 0.0f;

    asm volatile(R"(
        ftrv    xmtrx, fv4
        ftrv    xmtrx, fv8
        fschg
        fmov    dr4, xd0
        fmov    dr6, xd2
        fmov    dr8, xd4
        fmov    dr10, xd6
        fschg
    )"
    : "+f" (fr4), "+f" (fr5), "+f" (fr6), "+f" (fr7),
      "+f" (fr8), "+f" (fr9), "+f" (fr10), "+f" (fr11));
}

SHZ_INLINE void shz_xmtrx_add_4x4_sh4(const shz_mat4x4_t* mat) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    asm volatile(R"(
        fschg
        fmov    xd0, dr4
        fmov.d  @%[m]+, dr8
        add     #24, %[m]
        fmov    xd2, dr6
        pref    @%[m]
        fadd    fr8, fr4
        add     #-24, %[m]
        fadd    fr9, fr5
        fmov.d  @%[m]+, dr8
        fadd    fr8, fr6
        fadd    fr9, fr7
        frchg

        fmov.d  @%[m]+, dr0
        fmov.d  @%[m]+, dr2
        fadd    fr0, fr4
        fadd    fr1, fr5
        fmov.d  @%[m]+, dr0
        fadd    fr2, fr6
        fadd    fr3, fr7
        fmov.d  @%[m]+, dr2
        fadd    fr0, fr8
        fadd    fr1, fr9
        fmov.d  @%[m]+, dr0
        fadd    fr2, fr10
        fadd    fr3, fr11
        fmov.d  @%[m]+, dr2
        fadd    fr0, fr12
        fadd    fr1, fr13

        fadd    fr2, fr14
        fadd    fr3, fr15

        fmov    xd4, dr0
        fmov    xd6, dr2
        fschg
        frchg
    )"
    : [m] "+&r" (mat)
    : "m" (*mat)
    : "fr4", "fr5", "fr6", "fr7", "fr8", "fr9");
}

SHZ_INLINE void shz_xmtrx_sub_4x4_sh4(const shz_mat4x4_t* mat) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    asm volatile(R"(
        fschg
        fmov    xd0, dr4
        fmov.d  @%[m]+, dr8
        add     #24, %[m]
        fmov    xd2, dr6
        pref    @%[m]
        fsub    fr8, fr4
        add     #-24, %[m]
        fsub    fr9, fr5
        fmov.d  @%[m]+, dr8
        fsub    fr8, fr6
        fsub    fr9, fr7
        frchg

        fmov.d  @%[m]+, dr0
        fmov.d  @%[m]+, dr2
        fsub    fr0, fr4
        fsub    fr1, fr5
        fmov.d  @%[m]+, dr0
        fsub    fr2, fr6
        fsub    fr3, fr7
        fmov.d  @%[m]+, dr2
        fsub    fr0, fr8
        fsub    fr1, fr9
        fmov.d  @%[m]+, dr0
        fsub    fr2, fr10
        fsub    fr3, fr11
        fmov.d  @%[m]+, dr2
        fsub    fr0, fr12
        fsub    fr1, fr13

        fsub    fr2, fr14
        fsub    fr3, fr15

        fmov    xd4, dr0
        fmov    xd6, dr2
        fschg
        frchg
    )"
    : [m] "+&r" (mat)
    : "m" (*mat)
    : "fr4", "fr5", "fr6", "fr7", "fr8", "fr9");
}

SHZ_INLINE void shz_xmtrx_negate_sh4(void) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    asm volatile(R"(
        frchg
        flds    fr0, fpul
        fldi1   fr0
        fneg    fr1
        fneg    fr0
        fneg    fr3
        fmul    fr0, fr2
        fneg    fr5
        fmul    fr0, fr4
        fneg    fr7
        fmul    fr0, fr6
        fneg    fr9
        fmul    fr0, fr8
        fneg    fr11
        fmul    fr0, fr10
        fneg    fr13
        fmul    fr0, fr12
        fmul    fr0, fr14
        fsts    fpul, fr0
        fneg    fr15
        fneg    fr0
        frchg
    )"
    :
    :
    : "fpul");
}

SHZ_INLINE void shz_xmtrx_abs_sh4(void) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    asm volatile(R"(
        frchg
        fabs    fr0
        fabs    fr1
        fabs    fr2
        fabs    fr3
        fabs    fr4
        fabs    fr5
        fabs    fr6
        fabs    fr7
        fabs    fr8
        fabs    fr9
        fabs    fr10
        fabs    fr11
        fabs    fr12
        fabs    fr13
        fabs    fr14
        fabs    fr15
        frchg
    )");
}

/* Routine gifted from World Series Baseball 2k2.
   Credit to its lead technologist, John Brooks. */
SHZ_INLINE void shz_xmtrx_invert_rigid_sh4(void) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    asm volatile(R"(
        frchg
        fldi0   fr3                 ! Force affine bottom row.
        fsub    fr11, fr11
        fldi0   fr7
        fldi1   fr15

        flds    fr1, fpul           ! Save R10 for the first transpose swap.
        fipr    fv12, fv0           ! FR3  = dot(t, basis column 0).
        fmov    fr4, fr1
        fipr    fv12, fv4           ! FR7  = dot(t, basis column 1).
        fsts    fpul, fr4
        fipr    fv12, fv8           ! FR11 = dot(t, basis column 2).

        fldi0   fr12
        fsub    fr14, fr14
        fsub    fr3, fr12           ! Translation x = -dot(t, column 0).
        fldi0   fr13
        fsub    fr7, fr13           ! Translation y = -dot(t, column 1).
        flds    fr2, fpul           ! Swap R20 and R02.
        fsub    fr11, fr14          ! Translation z = -dot(t, column 2).
        fmov    fr8, fr2
        fsub    fr3, fr3            ! Restore affine bottom row after FIPRs.
        fsts    fpul, fr8
        fsub    fr7, fr7
        flds    fr6, fpul           ! Swap R21 and R12.
        fsub    fr11, fr11
        fmov    fr9, fr6
        fsts    fpul, fr9

        frchg
    )"
    :
    :
    : "fpul");
}

SHZ_FORCE_INLINE float shz_xmtrx_trace_2x2_sh4(void) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    float trace = 0.0f;

    asm volatile(R"(
        fschg
        fmov   xd0, dr4
        fadd   fr4, %[t]
        fmov   xd4, dr4
        fschg
        fadd   fr5, %[t]
    )"
    : [t] "+f" (trace)
    :
    : "fr4", "fr5");

    return trace;
}

SHZ_FORCE_INLINE float shz_xmtrx_trace_3x3_sh4(void) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    float trace = 0.0f;

    asm volatile(R"(
        fschg
        fmov   xd0, dr4
        fadd   fr4, %[t]
        fmov   xd4, dr4
        fadd   fr5, %[t]
        fmov   xd10, dr4
        fschg
        fadd   fr4, %[t]
    )"
    : [t] "+f" (trace)
    :
    : "fr4", "fr5");

    return trace;
}

SHZ_FORCE_INLINE float shz_xmtrx_trace_4x4_sh4(void) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    float trace = 0.0f;

    asm volatile(R"(
        fschg
        fmov   xd0, dr4
        fadd   fr4, %[t]
        fmov   xd4, dr4
        fadd   fr5, %[t]
        fmov   xd10, dr4
        fadd   fr4, %[t]
        fmov   xd14, dr4
        fschg
        fadd   fr5, %[t]
    )"
    : [t] "+f" (trace)
    :
    : "fr4", "fr5");

    return trace;
}


SHZ_INLINE void shz_xmtrx_blend_4x4_sh4(const shz_mat4x4_t* matrix, float weight) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float fr0 asm("fr0") = weight;

    asm volatile(R"(
        fschg
        fmov    xd0, dr2
        fmov    xd2, dr4
        fmov    xd4, dr6
        fmov    dr0, xd0
        fmov.d  @%[j]+, dr8
        add     #24, %[j]
        pref    @%[j]
        fmac    fr0, fr8, fr2
        add     #-24, %[j]
        fmov.d  @%[j]+, dr10
        fmac    fr0, fr9, fr3
        fmov.d  @%[j]+, dr8
        fmac    fr0, fr10, fr4
        fmac    fr0, fr11, fr5
        fmac    fr0, fr8, fr6
        fmac    fr0, fr9, fr7
        frchg
        fmov.d  @%[j]+, dr2
        fmov.d  @%[j]+, dr4
        fmac    fr0, fr2, fr6
        fmac    fr0, fr3, fr7
        fmov.d  @%[j]+, dr2
        fmac    fr0, fr4, fr8
        fmac    fr0, fr5, fr9
        fmov.d  @%[j]+, dr4
        fmac    fr0, fr2, fr10
        fmac    fr0, fr3, fr11
        fmov.d  @%[j]+, dr2
        fmac    fr0, fr4, fr12
        fmac    fr0, fr5, fr13
        fmov    xd6, dr4
        fmac    fr0, fr2, fr14
        fmac    fr0, fr3, fr15
        fmov    xd4, dr2
        fmov    xd2, dr0
        fschg
        frchg
    )"
    : [j] "+r" (matrix)
    : "f" (fr0), "m" (*matrix)
    : "fr2", "fr3", "fr4", "fr5", "fr6",
      "fr7", "fr8", "fr9", "fr10", "fr11");
}

SHZ_INLINE void shz_xmtrx_blend_3x4_sh4(const shz_mat3x4_t* matrix, float weight) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float fr0 asm("fr0") = weight;

    asm volatile(R"(
        fschg
        fmov    xd0, dr2
        fmov    xd2, dr4
        fmov    xd4, dr6
        fmov    dr0, xd0
        fschg
        fmov.s  @%[j]+, fr8
        add     #28, %[j]
        pref    @%[j]
        add     #-28, %[j]
        fmac    fr0, fr8, fr2
        fmov.s  @%[j]+, fr9
        fmov.s  @%[j]+, fr10
        fmac    fr0, fr9, fr3
        fmov.s  @%[j]+, fr11
        fmac    fr0, fr10, fr4
        fmov.s  @%[j]+, fr8
        fmac    fr0, fr11, fr6
        fmac    fr0, fr8, fr7
        frchg
        fmov.s  @%[j]+, fr2
        fmov.s  @%[j]+, fr3
        fmac    fr0, fr2, fr6
        fmov.s  @%[j]+, fr4
        fmac    fr0, fr3, fr8
        fmov.s  @%[j]+, fr5
        fmac    fr0, fr4, fr9
        fmov.s  @%[j]+, fr2
        fmac    fr0, fr5, fr10
        fmov.s  @%[j]+, fr3
        fmac    fr0, fr2, fr12
        fmov.s  @%[j]+, fr4
        fmac    fr0, fr3, fr13
        fmac    fr0, fr4, fr14
        fschg
        fmov    xd6, dr4
        fmov    xd4, dr2
        frchg
        fmov    dr2, xd0
        fschg
    )"
    : [j] "+r" (matrix)
    : "f" (fr0), "m" (*matrix)
    : "fr2", "fr3", "fr4", "fr5", "fr6",
      "fr7", "fr8", "fr9", "fr10", "fr11");
}

SHZ_INLINE void shz_xmtrx_blend_4x3_sh4(const shz_mat4x3_t* matrix, float weight) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float fr0 asm("fr0") = weight;

    asm volatile(R"(
        fschg
        fmov    xd0, dr2
        fmov    xd2, dr4
        fmov    xd4, dr6
        fmov    dr0, xd0
        fschg
        fmov.s  @%[j]+, fr8
        add     #28, %[j]
        pref    @%[j]
        add     #-28, %[j]
        fmac    fr0, fr8, fr2
        fmov.s  @%[j]+, fr9
        fmov.s  @%[j]+, fr10
        fmac    fr0, fr9, fr3
        fmov.s  @%[j]+, fr11
        fmac    fr0, fr10, fr4
        fmov.s  @%[j]+, fr8
        fmac    fr0, fr11, fr5
        fmov.s  @%[j]+, fr9
        fmac    fr0, fr8, fr6
        fmac    fr0, fr9, fr7
        frchg
        fmov.s  @%[j]+, fr2
        fmov.s  @%[j]+, fr3
        fmac    fr0, fr2, fr6
        fmov.s  @%[j]+, fr4
        fmac    fr0, fr3, fr7
        fmov.s  @%[j]+, fr5
        fmac    fr0, fr4, fr8
        fmov.s  @%[j]+, fr2
        fmac    fr0, fr5, fr9
        fmov.s  @%[j]+, fr3
        fmac    fr0, fr2, fr10
        fmac    fr0, fr3, fr11
        fschg
        fmov    xd6, dr4
        fmov    xd4, dr2
        fmov    xd2, dr0
        fschg
        frchg
    )"
    : [j] "+r" (matrix)
    : "f" (fr0), "m" (*matrix)
    : "fr2", "fr3", "fr4", "fr5", "fr6",
      "fr7", "fr8", "fr9", "fr10", "fr11");
}


SHZ_INLINE shz_quat_t shz_xmtrx_get_rotation_quat_sh4(void) SHZ_NOEXCEPT {
    SHZ_ALIGNAS(32) shz_mat4x4_t xmtrx;

    shz_xmtrx_store_4x4(&xmtrx);
    return shz_mat4x4_get_rotation_quat(&xmtrx);
}

SHZ_INLINE void shz_xmtrx_get_rotation_sh4(float* angle, shz_vec3_t* axis) SHZ_NOEXCEPT {
    SHZ_ALIGNAS(32) shz_mat4x4_t mat;

    shz_xmtrx_store_4x4(&mat);
    shz_mat4x4_get_rotation(&mat, angle, axis);
}

SHZ_INLINE float shz_xmtrx_determinant_sh4(void) SHZ_NOEXCEPT {
    SHZ_ALIGNAS(32) shz_mat4x4_t xmtrx;

    shz_xmtrx_store_4x4(&xmtrx);
    return shz_mat4x4_determinant(&xmtrx);
}

SHZ_INLINE void shz_xmtrx_invert_sh4(void) SHZ_NOEXCEPT {
    SHZ_ALIGNAS(32) shz_mat4x4_t mat, inv;

    shz_xmtrx_store_4x4(&mat);
    shz_mat4x4_inverse(&mat, &inv);
    shz_xmtrx_load_4x4(&inv);
}

SHZ_INLINE shz_vec3_t shz_xmtrx_get_rotation_xyz_sh4(void) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    shz_vec3_t angles;

    float sin_y = shz_clampf(shz_xmtrx_read(SHZ_XMTRX_XF8), -1.0f, 1.0f);
    angles.y    = shz_asinf(sin_y);

    {
        register float  fr8 asm("fr8");
        register float  fr9 asm("fr9");
        register float fr10 asm("fr10");
        register float fr11 asm("fr11");

        if(SHZ_LIKELY(shz_fabsf(sin_y) < 1.0f)) {
            register float  fr6 asm("fr6");
            register float  fr7 asm("fr7");

            asm volatile(R"(
                fschg
                fmov    xd8, dr8
                fmov    xd10, dr6
                frchg
                fmov    dr4, xd10
                fschg
                flds    fr0, fpul
                frchg
                fsts    fpul, fr11
            )"
            : "=f" (fr6), "=f" (fr7), "=f" (fr8), "=f" (fr9), "=f" (fr10), "=f" (fr11)
            :
            : "fpul");

            const float zy = -fr10, zx = fr11;
            angles.x = shz_atan2f(-fr9, fr6);
            angles.z = shz_atan2f(zy, zx);
        } else {
            asm volatile(R"(
                fschg
                fmov    xd4, dr8
                fmov    xd6, dr10
                fschg
            )"
            : "=f" (fr8), "=f" (fr9), "=f" (fr10), "=f" (fr11));

            angles.z = 0.0f;
            angles.x = shz_atan2f(fr10, fr9);
        }
    }

    return angles;
}

SHZ_INLINE shz_vec3_t shz_xmtrx_get_rotation_zyx_sh4(void) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    shz_vec3_t angles;

    float sin_y = shz_clampf(-shz_xmtrx_read(SHZ_XMTRX_XF2), -1.0f, 1.0f);
    angles.y    = shz_asinf(sin_y);

    {
        register float fr8 asm("fr8");
        register float fr9 asm("fr9");

        if(SHZ_LIKELY(shz_fabsf(sin_y) < 1.0f)) {
            register float fr10 asm("fr10");
            register float fr11 asm("fr11");

            asm volatile(R"(
                fschg
                fmov    xd0, dr8
                frchg
                fmov    dr10, xd10
                fschg
                flds    fr6, fpul
                frchg
                fsts    fpul, fr11
            )"
            : "=f" (fr8), "=f" (fr9), "=f" (fr10), "=f" (fr11)
            :
            : "fpul");

            const float zy = fr9, zx = fr8;
            angles.x = shz_atan2f(fr11, fr10);
            angles.z = shz_atan2f(zy, zx);
        } else {
            asm volatile(R"(
                fschg
                fmov    xd4, dr8
                fschg
            )"
            : "=f" (fr8), "=f" (fr9));

            angles.x = 0.0f;
            angles.z = shz_atan2f(-fr8, fr9);
        }
    }

    return angles;
}

SHZ_INLINE shz_vec3_t shz_xmtrx_get_rotation_zxy_sh4(void) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    shz_vec3_t angles;

    float sin_x = shz_clampf(shz_xmtrx_read(SHZ_XMTRX_XF6), -1.0f, 1.0f);
    angles.x    = shz_asinf(sin_x);

    {
        register float fr8 asm("fr8");
        register float fr9 asm("fr9");

        if(SHZ_LIKELY(shz_fabsf(sin_x) < 1.0f)) {
            register float fr10 asm("fr10");
            register float fr11 asm("fr11");

            asm volatile(R"(
                fschg
                fmov    xd4, dr8
                frchg
                fmov    dr2, xd10
                fschg
                flds    fr10, fpul
                frchg
                fsts    fpul, fr11
            )"
            : "=f" (fr8), "=f" (fr9), "=f" (fr10), "=f" (fr11)
            :
            : "fpul");

            const float zy = -fr8, zx = fr9;
            angles.y = shz_atan2f(-fr10, fr11);
            angles.z = shz_atan2f(zy, zx);
        } else {
            asm volatile(R"(
                fschg
                fmov    xd0, dr8
                fschg
            )"
            : "=f" (fr8), "=f" (fr9));

            angles.y = 0.0f;
            angles.z = shz_atan2f(fr9, fr8);
        }
    }

    return angles;
}

SHZ_INLINE shz_vec3_t shz_xmtrx_get_rotation_yxz_sh4(void) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    shz_vec3_t angles;

    float sin_x = shz_clampf(-shz_xmtrx_read(SHZ_XMTRX_XF9), -1.0f, 1.0f);
    angles.x    = shz_asinf(sin_x);

    {
        register float  fr8 asm("fr8");
        register float  fr9 asm("fr9");
        register float fr10 asm("fr10");
        register float fr11 asm("fr11");

        if(SHZ_LIKELY(shz_fabsf(sin_x) < 1.0f)) {
            register float fr6 asm("fr6");
            register float fr7 asm("fr7");

            asm volatile(R"(
                fschg
                fmov    xd8, dr8
                frchg
                fmov    dr10, xd10
                fmov    dr4, xd6
                fschg
                flds    fr1, fpul
                frchg
                fsts    fpul, fr11
            )"
            : "=f" (fr6), "=f" (fr7), "=f" (fr8), "=f" (fr9), "=f" (fr10), "=f" (fr11)
            :
            : "fpul");

            const float zy = fr11, zx = fr7;
            angles.y = shz_atan2f(fr8, fr10);
            angles.z = shz_atan2f(zy, zx);
        } else {
            asm volatile(R"(
                fschg
                fmov    xd0, dr8
                fmov    xd2, dr10
                fschg
            )"
            : "=f" (fr8), "=f" (fr9), "=f" (fr10), "=f" (fr11));

            angles.z = 0.0f;
            angles.y = shz_atan2f(-fr10, fr8);
        }
    }

    return angles;
}

SHZ_INLINE shz_vec3_t shz_xmtrx_get_rotation_yzx_sh4(void) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    shz_vec3_t angles;

    float sin_z = shz_clampf(shz_xmtrx_read(SHZ_XMTRX_XF1), -1.0f, 1.0f);
    angles.z    = shz_asinf(sin_z);

    {
        register float  fr8 asm("fr8");
        register float  fr9 asm("fr9");
        register float fr10 asm("fr10");
        register float fr11 asm("fr11");

        if(SHZ_LIKELY(shz_fabsf(sin_z) < 1.0f)) {
            register float fr6 asm("fr6");
            register float fr7 asm("fr7");

            asm volatile(R"(
                fschg
                fmov    xd8, dr8
                frchg
                fmov    dr4, xd10
                fmov    dr0, xd6
                fschg
                flds    fr2, fpul
                frchg
                fsts    fpul, fr10
            )"
            : "=f" (fr6), "=f" (fr7), "=f" (fr8), "=f" (fr9), "=f" (fr10), "=f" (fr11)
            :
            : "fpul");

            const float yy = -fr10, yx = fr6;
            angles.x = shz_atan2f(-fr9, fr11);
            angles.y = shz_atan2f(yy, yx);
        } else {
            asm volatile(R"(
                fschg
                fmov    xd8, dr8
                fmov    xd10, dr10
                fschg
            )"
            : "=f" (fr8), "=f" (fr9), "=f" (fr10), "=f" (fr11));

            angles.x = 0.0f;
            angles.y = shz_atan2f(fr8, fr10);
        }
    }

    return angles;
}

SHZ_FORCE_INLINE shz_vec4_t shz_xmtrx_transform_vec4_sh4(shz_vec4_t vec) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    register float rx asm("fr8")  = vec.x;
    register float ry asm("fr9")  = vec.y;
    register float rz asm("fr10") = vec.z;
    register float rw asm("fr11") = vec.w;

    asm volatile("ftrv xmtrx, fv8"
        : "+f" (rx), "+f" (ry), "+f" (rz), "+f" (rw));

    return shz_vec4_init(rx, ry, rz, rw);
}

SHZ_FORCE_INLINE shz_vec3_t shz_xmtrx_transform_vec3_transpose_sh4(shz_vec3_t vec) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float vx asm("fr0") = vec.x;
    register float vy asm("fr1") = vec.y;
    register float vz asm("fr2") = vec.z;
    register float vw asm("fr3") = 0.0f;

    register float rx asm("fr9");
    register float ry asm("fr11");
    register float rz asm("fr7");

    asm volatile(R"(
        fschg
        fmov    xd0, dr4
        fmov    xd2, dr6
        fmov    xd4, dr8
        fipr    fv0, fv4
        fmov    xd6, dr10
        fmov    xd8, dr4
        fipr    fv0, fv8
        fmov    dr6, dr8
        fmov    xd10, dr6
        fschg
        fipr    fv0, fv4
    )"
    : "=f" (rx), "=f" (ry), "=f" (rz)
    : "f" (vx), "f" (vy), "f" (vz), "f" (vw)
    : "fr4", "fr5", "fr6", "fr8", "fr10");

    return shz_vec3_init(rx, ry, rz);
}

SHZ_FORCE_INLINE shz_vec4_t shz_xmtrx_transform_vec4_transpose_sh4(shz_vec4_t vec) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    register float vx asm("fr0") = vec.x;
    register float vy asm("fr1") = vec.y;
    register float vz asm("fr2") = vec.z;
    register float vw asm("fr3") = vec.w;

    register float rx asm("fr9");
    register float ry asm("fr11");
    register float rz asm("fr8");
    register float rw asm("fr7");

    asm volatile(R"(
        fschg
        fmov    xd0, dr4
        fmov    xd2, dr6
        fmov    xd4, dr8
        fipr    fv0, fv4
        fmov    xd6, dr10
        fmov    xd8, dr4
        fipr    fv0, fv8
        fmov    dr6, dr8
        fmov    xd10, dr6
        fipr    fv0, fv4
        fmov    xd12, dr4
        flds    fr7, fpul
        fmov    xd14, dr6
        fschg
        fsts    fpul, fr8
        fipr    fv0, fv4
    )"
    : "=f" (rx), "=f" (ry), "=f" (rz), "=f" (rw)
    : "f" (vx), "f" (vy), "f" (vz), "f" (vw)
    : "fr4", "fr5", "fr6", "fr10", "fpul");

    return shz_vec4_init(rx, ry, rz, rw);
}

#endif

//! @}
