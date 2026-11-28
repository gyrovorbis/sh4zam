//! \cond INTERNAL
/*! \file
 *  \brief   Software Matrix API Implementation.
 *  \ingroup matrix
 *
 *  This file contains the generic SW implementation of the Matrix API.
 *
 *  \author 2026 Falco Girgis
 *
 *  \copyright MIT License
 *
 *  \important Do not copy this file or its routines into other projects. Use the
 *             KOS-ports build or add SH4ZAM as a git submodule. See AGENTS.md.
 */

#ifndef SHZ_MATRIX_SW_INL_H
#define SHZ_MATRIX_SW_INL_H

#if SHZ_TARGET == SHZ_IE64 // Other targets multiply through XMTRX.
void shz_mat4x4_mult_sw(shz_mat4x4_t* mat, const shz_mat4x4_t* lhs, const shz_mat4x4_t* rhs) SHZ_NOEXCEPT;
#endif

SHZ_INLINE shz_vec3_t shz_mat4x4_transform_vec3_sw(const shz_mat4x4_t* mat, shz_vec3_t v) SHZ_NOEXCEPT {
    return shz_vec3_add(shz_vec3_scale(mat->col[0].xyz, v.x),
           shz_vec3_add(shz_vec3_scale(mat->col[1].xyz, v.y),
                        shz_vec3_scale(mat->col[2].xyz, v.z)));
}

SHZ_INLINE shz_vec4_t shz_mat4x4_transform_vec4_sw(const shz_mat4x4_t* mat, shz_vec4_t in) SHZ_NOEXCEPT {
#if defined(SHZ_CPROC) && defined(__IE64_FPVEC__)
    /* FTRV transforms the copy in place and sums each row from left to right,
       as the software path below does. */
    shz_vec4_t r = in;
    __builtin_ie64_ftrv(mat->elem, r.e);
    return r;
#else
    shz_vec4_t r = shz_vec4_scale(mat->col[0], in.x);

    r = shz_vec4_add(r, shz_vec4_scale(mat->col[1], in.y));
    r = shz_vec4_add(r, shz_vec4_scale(mat->col[2], in.z));
    r = shz_vec4_add(r, shz_vec4_scale(mat->col[3], in.w));

    return r;
#endif
}

SHZ_INLINE shz_vec4_t shz_mat4x4_transform_vec4_transpose_sw(const shz_mat4x4_t* mat, shz_vec4_t in) SHZ_NOEXCEPT {
   return shz_vec4_init(
        shz_vec4_dot(in, mat->col[0]),
        shz_vec4_dot(in, mat->col[1]),
        shz_vec4_dot(in, mat->col[2]),
        shz_vec4_dot(in, mat->col[3])
    );
}

SHZ_INLINE shz_vec3_t shz_mat4x4_transform_vec3_transpose_sw(const shz_mat4x4_t* m, shz_vec3_t v) SHZ_NOEXCEPT {
    return shz_vec3_init(
        shz_vec3_dot(v, m->col[0].xyz),
        shz_vec3_dot(v, m->col[1].xyz),
        shz_vec3_dot(v, m->col[2].xyz)
    );
}

SHZ_INLINE void shz_mat4x4_copy_sw(shz_mat4x4_t* dst, const shz_mat4x4_t* src) SHZ_NOEXCEPT {
    *dst = *src;
}

SHZ_INLINE shz_vec3_t shz_mat4x4_get_scale_sw(const shz_mat4x4_t* mat) SHZ_NOEXCEPT {
    return shz_vec3_init(shz_sqrtf(shz_vec3_magnitude_sqr(mat->col[0].xyz)),
                         shz_sqrtf(shz_vec3_magnitude_sqr(mat->col[1].xyz)),
                         shz_sqrtf(shz_vec3_magnitude_sqr(mat->col[2].xyz)));
}

SHZ_INLINE void shz_mat4x4_swap_sw(shz_mat4x4_t* matA, shz_mat4x4_t* matB) SHZ_NOEXCEPT {
    alignas(32) shz_mat4x4_t tmp;

    shz_mat4x4_copy(&tmp, matA);
    shz_mat4x4_copy(matA, matB);
    shz_mat4x4_copy(matB, &tmp);
}

SHZ_INLINE void shz_mat4x4_init_identity_sw(shz_mat4x4_t* mat) SHZ_NOEXCEPT {
    mat->col[0] = shz_vec4_init(1.0f, 0.0f, 0.0f, 0.0f);
    mat->col[1] = shz_vec4_init(0.0f, 1.0f, 0.0f, 0.0f);
    mat->col[2] = shz_vec4_init(0.0f, 0.0f, 1.0f, 0.0f);
    mat->col[3] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
}

SHZ_INLINE void shz_mat4x4_init_fill_sw(shz_mat4x4_t* mat, float value) SHZ_NOEXCEPT {
    for(unsigned i = 0; i < 4; ++i)
        mat->col[i] = shz_vec4_init(value, value, value, value);
}

SHZ_INLINE void shz_mat4x4_init_diagonal_sw(shz_mat4x4_t* mat, float x, float y, float z, float w) SHZ_NOEXCEPT {
    mat->col[0] = shz_vec4_init(   x, 0.0f, 0.0f, 0.0f);
    mat->col[1] = shz_vec4_init(0.0f,    y, 0.0f, 0.0f);
    mat->col[2] = shz_vec4_init(0.0f, 0.0f,    z, 0.0f);
    mat->col[3] = shz_vec4_init(0.0f, 0.0f, 0.0f,    w);
}

SHZ_INLINE void shz_mat4x4_init_rotation_x_yz_sw(shz_mat4x4_t* mat, float y, float z) SHZ_NOEXCEPT {
    mat->col[0] = shz_vec4_init(1.0f, 0.0f, 0.0f, 0.0f);
    mat->col[1] = shz_vec4_init(0.0f,    z,   -y, 0.0f);
    mat->col[2] = shz_vec4_init(0.0f,    y,    z, 0.0f);
    mat->col[3] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
}

SHZ_INLINE void shz_mat4x4_init_rotation_y_xz_sw(shz_mat4x4_t* mat, float x, float z) SHZ_NOEXCEPT {
    mat->col[0] = shz_vec4_init(   z, 0.0f,   -x, 0.0f);
    mat->col[1] = shz_vec4_init(0.0f, 1.0f, 0.0f, 0.0f);
    mat->col[2] = shz_vec4_init(   x, 0.0f,    z, 0.0f);
    mat->col[3] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
}

SHZ_INLINE void shz_mat4x4_init_rotation_z_xy_sw(shz_mat4x4_t* mat, float x, float y) SHZ_NOEXCEPT {
    mat->col[0] = shz_vec4_init(   x,    y, 0.0f, 0.0f);
    mat->col[1] = shz_vec4_init(  -y,    x, 0.0f, 0.0f);
    mat->col[2] = shz_vec4_init(0.0f, 0.0f, 1.0f, 0.0f);
    mat->col[3] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
}

SHZ_INLINE shz_vec3_t shz_mat3x3_transform_vec3_sw(const shz_mat3x3_t* mat, shz_vec3_t v) SHZ_NOEXCEPT {
    return shz_vec3_add(shz_vec3_scale(mat->col[0], v.x),
           shz_vec3_add(shz_vec3_scale(mat->col[1], v.y),
                        shz_vec3_scale(mat->col[2], v.z)));
}

SHZ_INLINE shz_vec3_t shz_mat3x3_transform_vec3_transpose_sw(const shz_mat3x3_t* mat, shz_vec3_t v) SHZ_NOEXCEPT {
    return shz_vec3_add(shz_vec3_scale(shz_vec3_init(mat->elem2D[0][0], mat->elem2D[1][0], mat->elem2D[2][0]), v.x),
           shz_vec3_add(shz_vec3_scale(shz_vec3_init(mat->elem2D[0][1], mat->elem2D[1][1], mat->elem2D[2][1]), v.y),
                        shz_vec3_scale(shz_vec3_init(mat->elem2D[0][2], mat->elem2D[1][2], mat->elem2D[2][2]), v.z)));
}

#endif