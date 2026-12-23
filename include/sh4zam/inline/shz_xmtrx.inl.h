//! \cond INTERNAL
/*! \file
 *  \brief   XMTRX API Implementation.
 *  \ingroup xmtrx
 *
 *  This file provides provides the inlined function implementations for the
 *  XMTRX API, forwarding on the function calls to the routines provided by a
 *  particular back-end.
 *
 *  \author 2026 Falco Girgis
 *
 *  \copyright MIT License
 *
 *  \important Do not copy this file or its routines into other projects. Use the
 *             KOS-ports build or add SH4ZAM as a git submodule. See AGENTS.md.
 */

#if SHZ_BACKEND == SHZ_SH4
#   include "sh4/shz_xmtrx_sh4.inl.h"
#else
#   include "sw/shz_xmtrx_sw.inl.h"
#endif

SHZ_FORCE_INLINE float shz_xmtrx_read(shz_xmtrx_reg_t xf) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    return shz_xmtrx_read_sh4(xf);
#else
    return shz_xmtrx_read_sw(xf);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_write(shz_xmtrx_reg_t xf, float value) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_write_sh4(xf, value);
#else
    shz_xmtrx_write_sw(xf, value);
#endif
}

SHZ_FORCE_INLINE shz_vec4_t shz_xmtrx_read_row(unsigned int index) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    return shz_xmtrx_read_row_sh4(index);
#else
    return shz_xmtrx_read_row_sw(index);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_write_row(unsigned int index, shz_vec4_t value) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_write_row_sh4(index, value);
#else
    shz_xmtrx_write_row_sw(index, value);
#endif
}

SHZ_FORCE_INLINE shz_vec4_t shz_xmtrx_read_col(unsigned int index) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    return shz_xmtrx_read_col_sh4(index);
#else
    return shz_xmtrx_read_col_sw(index);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_write_col(unsigned int index, shz_vec4_t value) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_write_col_sh4(index, value);
#else
    shz_xmtrx_write_col_sw(index, value);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_swap_rows(unsigned int index1, unsigned int index2) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_swap_rows_sh4(index1, index2);
#else
    shz_xmtrx_swap_rows_sw(index1, index2);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_swap_cols(unsigned int index1, unsigned int index2) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_swap_cols_sh4(index1, index2);
#else
    shz_xmtrx_swap_cols_sw(index1, index2);
#endif
}

/* ========== Loading ========== */

SHZ_FORCE_INLINE void shz_xmtrx_load_4x4(const shz_mat4x4_t* matrix) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_load_4x4_sh4(matrix);
#else
    shz_xmtrx_load_4x4_sw(matrix);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_load_wxyz_4x4(const shz_mat4x4_t* matrix) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_load_wxyz_4x4_sh4(matrix);
#else
    shz_xmtrx_load_wxyz_4x4_sw(matrix);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_load_aligned4_4x4(const float matrix[16]) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_load_aligned4_4x4_sh4(matrix);
#else
    shz_xmtrx_load_aligned4_4x4_sw(matrix);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_load_unaligned_4x4(const float matrix[16]) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    if(SHZ_IS_ALIGNED(matrix, 8))
        shz_xmtrx_load_4x4((const shz_mat4x4_t*)matrix);
    else
        shz_xmtrx_load_aligned4_4x4(matrix);
#else
    shz_xmtrx_load_aligned4_4x4(matrix);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_load_cols_4x4(const shz_vec4_t* c1,
                                              const shz_vec4_t* c2,
                                              const shz_vec4_t* c3,
                                              const shz_vec4_t* c4) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_load_cols_4x4_sh4(c1, c2, c3, c4);
#else
    shz_xmtrx_load_cols_4x4_sw(c1, c2, c3, c4);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_load_rows_4x4(const shz_vec4_t* r1,
                                              const shz_vec4_t* r2,
                                              const shz_vec4_t* r3,
                                              const shz_vec4_t* r4) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_load_rows_4x4_sh4(r1, r2, r3, r4);
#else
    shz_xmtrx_load_rows_4x4_sw(r1, r2, r3, r4);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_load_transpose_4x4(const shz_mat4x4_t* matrix) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_load_transpose_4x4_sh4(matrix);
#else
    shz_xmtrx_load_transpose_4x4_sw(matrix);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_load_transpose_unaligned_4x4(const float matrix[16]) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_load_transpose_4x4((const shz_mat4x4_t*)matrix);
#else
    shz_xmtrx_load_transpose_unaligned_4x4_sw(matrix);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_load_3x4(const shz_mat3x4_t* mat) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_load_3x4_sh4(mat);
#else
    shz_xmtrx_load_3x4_sw(mat);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_load_transpose_3x4(const shz_mat3x4_t* mat) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_load_transpose_3x4_sh4(mat);
#else
    shz_xmtrx_load_transpose_3x4_sw(mat);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_load_cols_4x3(const shz_vec4_t* c1,
                                              const shz_vec4_t* c2,
                                              const shz_vec4_t* c3) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_load_cols_4x3_sh4(c1, c2, c3);
#else
    shz_xmtrx_load_cols_4x3_sw(c1, c2, c3);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_load_rows_3x4(const shz_vec4_t* r1,
                                              const shz_vec4_t* r2,
                                              const shz_vec4_t* r3) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_load_rows_3x4_sh4(r1, r2, r3);
#else
    shz_xmtrx_load_rows_3x4_sw(r1, r2, r3);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_load_cols_3x4(const shz_vec3_t* c1,
                                              const shz_vec3_t* c2,
                                              const shz_vec3_t* c3,
                                              const shz_vec3_t* c4) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_load_cols_3x4_sh4(c1, c2, c3, c4);
#else
    shz_xmtrx_load_cols_3x4_sw(c1, c2, c3, c4);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_load_3x3(const shz_mat3x3_t* matrix) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_load_3x3_sh4(matrix);
#else
    shz_xmtrx_load_3x3_sw(matrix);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_load_transpose_3x3(const shz_mat3x3_t* matrix) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_load_transpose_3x3_sh4(matrix);
#else
    shz_xmtrx_load_transpose_3x3_sw(matrix);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_load_2x2(const shz_mat2x2_t* matrix) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_load_2x2_sh4(matrix);
#else
    shz_xmtrx_load_2x2_sw(matrix);
#endif
}

/* ========== Storing ========== */

SHZ_FORCE_INLINE void shz_xmtrx_store_4x4(shz_mat4x4_t* matrix) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_store_4x4_sh4(matrix);
#else
    shz_xmtrx_store_4x4_sw(matrix);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_store_aligned32_4x4(shz_mat4x4_t* matrix) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_store_aligned32_4x4_sh4(matrix);
#else
    shz_xmtrx_store_aligned32_4x4_sw(matrix);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_store_aligned4_4x4(float matrix[16]) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_store_aligned4_4x4_sh4(matrix);
#else
    shz_xmtrx_store_aligned4_4x4_sw(matrix);
#endif
}

SHZ_INLINE void shz_xmtrx_store_unaligned_4x4(float matrix[16]) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    if(SHZ_IS_ALIGNED(matrix, 8))
        shz_xmtrx_store_4x4((shz_mat4x4_t*)matrix);
    else
        shz_xmtrx_store_aligned4_4x4(matrix);
#else
    shz_xmtrx_store_aligned4_4x4(matrix);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_store_transpose_4x4(shz_mat4x4_t* matrix) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_store_transpose_4x4_sh4(matrix);
#else
    shz_xmtrx_store_transpose_4x4_sw(matrix);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_store_transpose_unaligned_4x4(float matrix[16]) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_store_transpose_4x4((shz_mat4x4_t*)matrix);
#else
    shz_xmtrx_store_transpose_unaligned_4x4_sw(matrix);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_store_3x4(shz_mat3x4_t* mat) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_store_3x4_sh4(mat);
#else
    shz_xmtrx_store_3x4_sw(mat);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_store_transpose_3x4(shz_mat3x4_t* mat) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_store_transpose_3x4_sh4(mat);
#else
    shz_xmtrx_store_transpose_3x4_sw(mat);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_store_3x3(shz_mat3x3_t* matrix) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_store_3x3_sh4(matrix);
#else
    shz_xmtrx_store_3x3_sw(matrix);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_store_transpose_3x3(shz_mat3x3_t* matrix) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_store_transpose_3x3_sh4(matrix);
#else
    shz_xmtrx_store_transpose_3x3_sw(matrix);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_store_2x2(shz_mat2x2_t* matrix) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_store_2x2_sh4(matrix);
#else
    shz_xmtrx_store_2x2_sw(matrix);
#endif
}

/* ========== Initialization ========== */

SHZ_FORCE_INLINE void shz_xmtrx_init_identity(void) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_identity_sh4();
#else
    shz_xmtrx_init_identity_sw();
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_identity_safe(void) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_identity_safe_sh4();
#else
    shz_xmtrx_init_identity_safe_sw();
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_zero(void) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_zero_sh4();
#else
    shz_xmtrx_init_zero_sw();
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_one(void) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_one_sh4();
#else
    shz_xmtrx_init_one_sw();
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_fill(float value) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_fill_sh4(value);
#else
    shz_xmtrx_init_fill_sw(value);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_diagonal(float x, float y, float z, float w) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_diagonal_sh4(x, y, z, w);
#else
    shz_xmtrx_init_diagonal_sw(x, y, z, w);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_upper_triangular(float col1, shz_vec2_t col2, shz_vec3_t col3, shz_vec4_t col4) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_upper_triangular_sh4(col1, col2, col3, col4);
#else
    shz_xmtrx_init_upper_triangular_sw(col1, col2, col3, col4);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_lower_triangular(shz_vec4_t col1, shz_vec3_t col2, shz_vec2_t col3, float col4) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_lower_triangular_sh4(col1, col2, col3, col4);
#else
    shz_xmtrx_init_lower_triangular_sw(col1, col2, col3, col4);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_scale(float x, float y, float z) SHZ_NOEXCEPT {
    shz_xmtrx_init_diagonal(x, y, z, 1.0f);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_x(float x) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_rotation_x_sh4(x);
#else
    shz_xmtrx_init_rotation_x_sw(x);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_y(float y) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_rotation_y_sh4(y);
#else
    shz_xmtrx_init_rotation_y_sw(y);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_z(float z) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_rotation_z_sh4(z);
#else
    shz_xmtrx_init_rotation_z_sw(z);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_x_yz(float y, float z) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_rotation_x_yz_sh4(y, z);
#else
    shz_xmtrx_init_rotation_x_yz_sw(y, z);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_y_xz(float x, float z) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_rotation_y_xz_sh4(x, z);
#else
    shz_xmtrx_init_rotation_y_xz_sw(x, z);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_z_xy(float x, float y) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_rotation_z_xy_sh4(x, y);
#else
    shz_xmtrx_init_rotation_z_xy_sw(x, y);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_billboard_x(shz_vec3_t pos, shz_vec3_t eye) SHZ_NOEXCEPT {
    const shz_vec2_t d =
        shz_vec2_normalize_or(shz_vec2_sub(shz_vec2_init(eye.y, eye.z),
                                           shz_vec2_init(pos.y, pos.z)),
                              shz_vec2_init(0.0f, 1.0f));

    shz_xmtrx_init_rotation_x_yz(d.x, d.y);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_billboard_y(shz_vec3_t pos, shz_vec3_t eye) SHZ_NOEXCEPT {
    const shz_vec2_t d =
        shz_vec2_normalize_or(shz_vec2_sub(shz_vec2_init(eye.x, eye.z),
                                           shz_vec2_init(pos.x, pos.z)),
                              shz_vec2_init(0.0f, 1.0f));

    shz_xmtrx_init_rotation_y_xz(d.x, d.y);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_billboard_z(shz_vec3_t pos, shz_vec3_t eye) SHZ_NOEXCEPT {
    const shz_vec2_t d =
        shz_vec2_normalize_or(shz_vec2_sub(shz_vec2_init(eye.x, eye.y),
                                           shz_vec2_init(pos.x, pos.y)),
                              shz_vec2_init(1.0f, 0.0f));

    shz_xmtrx_init_rotation_z_xy(d.x, d.y);
}

SHZ_FORCE_INLINE void shz_xmtrx_billboard_x(shz_vec3_t pos, shz_vec3_t eye) SHZ_NOEXCEPT {
    const shz_vec2_t d =
        shz_vec2_normalize_or(shz_vec2_sub(shz_vec2_init(eye.y, eye.z),
                                           shz_vec2_init(pos.y, pos.z)),
                              shz_vec2_init(0.0f, 1.0f));

    shz_xmtrx_rotate_x_yz(d.x, d.y);
}

SHZ_FORCE_INLINE void shz_xmtrx_billboard_y(shz_vec3_t pos, shz_vec3_t eye) SHZ_NOEXCEPT {
    const shz_vec2_t d =
        shz_vec2_normalize_or(shz_vec2_sub(shz_vec2_init(eye.x, eye.z),
                                           shz_vec2_init(pos.x, pos.z)),
                              shz_vec2_init(0.0f, 1.0f));

    shz_xmtrx_rotate_y_xz(d.x, d.y);
}

SHZ_FORCE_INLINE void shz_xmtrx_billboard_z(shz_vec3_t pos, shz_vec3_t eye) SHZ_NOEXCEPT {
    const shz_vec2_t d =
        shz_vec2_normalize_or(shz_vec2_sub(shz_vec2_init(eye.x, eye.y),
                                           shz_vec2_init(pos.x, pos.y)),
                              shz_vec2_init(1.0f, 0.0f));

    shz_xmtrx_rotate_z_xy(d.x, d.y);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation(float angle, float x, float y, float z) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_rotation_sh4(angle, x, y, z);
#else
    shz_xmtrx_init_rotation_sw(angle, x, y, z);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_dir(float angle, float x, float y, float z) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_rotation_dir_sh4(angle, x, y, z);
#else
    shz_xmtrx_init_rotation_dir_sw(angle, x, y, z);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_translation(float x, float y, float z) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_translation_sh4(x, y, z);
#else
    shz_xmtrx_init_translation_sw(x, y, z);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_symmetric_skew(float x, float y, float z) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_symmetric_skew_sh4(x, y, z);
#else
    shz_xmtrx_init_symmetric_skew_sw(x, y, z);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_outer_product(shz_vec4_t a, shz_vec4_t b) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_outer_product_sh4(a, b);
#else
    shz_xmtrx_init_outer_product_sw(a, b);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_permutation_wxyz(void) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_permutation_wxyz_sh4();
#else
    shz_xmtrx_init_permutation_wxyz_sw();
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_permutation_yzwx(void) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_permutation_yzwx_sh4();
#else
    shz_xmtrx_init_permutation_yzwx_sw();
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_permutation_wzyx(void) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_permutation_wzyx_sh4();
#else
    shz_xmtrx_init_permutation_wzyx_sw();
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_screen(float width, float height) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_screen_sh4(width, height);
#else
    shz_xmtrx_init_screen_sw(width, height);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_xyz(float xAngle, float yAngle, float zAngle) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_rotation_xyz_sh4(xAngle, yAngle, zAngle);
#else
    shz_xmtrx_init_rotation_xyz_sw(xAngle, yAngle, zAngle);
#endif
}

// Same as yaw, pitch, roll
SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_zyx(float zAngle, float yAngle, float xAngle) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_rotation_zyx_sh4(zAngle, yAngle, xAngle);
#else
    shz_xmtrx_init_rotation_zyx_sw(zAngle, yAngle, xAngle);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_zxy(float zAngle, float xAngle, float yAngle) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_rotation_zxy_sh4(zAngle, xAngle, yAngle);
#else
    shz_xmtrx_init_rotation_zxy_sw(zAngle, xAngle, yAngle);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_yxz(float yAngle, float xAngle, float zAngle) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_rotation_yxz_sh4(yAngle, xAngle, zAngle);
#else
    shz_xmtrx_init_rotation_yxz_sw(yAngle, xAngle, zAngle);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_yzx(float yAngle, float zAngle, float xAngle) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_rotation_yzx_sh4(yAngle, zAngle, xAngle);
#else
    shz_xmtrx_init_rotation_yzx_sw(yAngle, zAngle, xAngle);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_x_u16(uint16_t radians16) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_rotation_x_u16_sh4(radians16);
#else
    shz_xmtrx_init_rotation_x_u16_sw(radians16);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_y_u16(uint16_t radians16) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_rotation_y_u16_sh4(radians16);
#else
    shz_xmtrx_init_rotation_y_u16_sw(radians16);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_z_u16(uint16_t radians16) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_rotation_z_u16_sh4(radians16);
#else
    shz_xmtrx_init_rotation_z_u16_sw(radians16);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_xyz_u16(uint16_t xAngle, uint16_t yAngle, uint16_t zAngle) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_rotation_xyz_u16_sh4(xAngle, yAngle, zAngle);
#else
    shz_xmtrx_init_rotation_xyz_u16_sw(xAngle, yAngle, zAngle);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_zyx_u16(uint16_t zAngle, uint16_t yAngle, uint16_t xAngle) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_rotation_zyx_u16_sh4(zAngle, yAngle, xAngle);
#else
    shz_xmtrx_init_rotation_zyx_u16_sw(zAngle, yAngle, xAngle);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_zxy_u16(uint16_t zAngle, uint16_t xAngle, uint16_t yAngle) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_rotation_zxy_u16_sh4(zAngle, xAngle, yAngle);
#else
    shz_xmtrx_init_rotation_zxy_u16_sw(zAngle, xAngle, yAngle);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_yxz_u16(uint16_t yAngle, uint16_t xAngle, uint16_t zAngle) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_rotation_yxz_u16_sh4(yAngle, xAngle, zAngle);
#else
    shz_xmtrx_init_rotation_yxz_u16_sw(yAngle, xAngle, zAngle);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_yzx_u16(uint16_t yAngle, uint16_t zAngle, uint16_t xAngle) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_rotation_yzx_u16_sh4(yAngle, zAngle, xAngle);
#else
    shz_xmtrx_init_rotation_yzx_u16_sw(yAngle, zAngle, xAngle);
#endif
}

SHZ_INLINE void shz_xmtrx_init_rotation_quat(shz_quat_t q) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_rotation_quat_sh4(q);
#else
    shz_mat4x4_t mat;
    shz_mat4x4_init_rotation_quat(&mat, q);
    shz_xmtrx_load_4x4(&mat);
#endif
}

/* ========== Apply Operations ========== */

SHZ_FORCE_INLINE void shz_xmtrx_apply_4x4(const shz_mat4x4_t* matrix) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_apply_4x4_sh4(matrix);
#else
    shz_xmtrx_apply_4x4_sw(matrix);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_aligned4_4x4(const float matrix[16]) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_apply_aligned4_4x4_sh4(matrix);
#else
    shz_xmtrx_apply_aligned4_4x4_sw(matrix);
#endif
}

SHZ_INLINE void shz_xmtrx_apply_unaligned_4x4(const float matrix[16]) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    if(SHZ_IS_ALIGNED(matrix, 8))
        shz_xmtrx_apply_4x4((const shz_mat4x4_t*)matrix);
    else
        shz_xmtrx_apply_aligned4_4x4(matrix);
#else
    shz_xmtrx_apply_aligned4_4x4(matrix);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_transpose_4x4(const shz_mat4x4_t* matrix) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_apply_transpose_4x4_sh4(matrix);
#else
    shz_xmtrx_apply_transpose_4x4_sw(matrix);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_transpose_unaligned_4x4(const float matrix[16]) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_apply_transpose_4x4((const shz_mat4x4_t*)matrix);
#else
    shz_xmtrx_apply_transpose_unaligned_4x4_sw(matrix);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_reverse_4x4(const shz_mat4x4_t* matrix) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_apply_reverse_4x4_sh4(matrix);
#else
    shz_xmtrx_apply_reverse_4x4_sw(matrix);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_reverse_aligned4_4x4(const float matrix[16]) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_apply_reverse_aligned4_4x4_sh4(matrix);
#else
    shz_xmtrx_apply_reverse_aligned4_4x4_sw(matrix);
#endif
}

SHZ_INLINE void shz_xmtrx_apply_reverse_unaligned_4x4(const float matrix[16]) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    if(SHZ_IS_ALIGNED(matrix, 8))
        shz_xmtrx_apply_reverse_4x4((const shz_mat4x4_t*)matrix);
    else
        shz_xmtrx_apply_reverse_aligned4_4x4(matrix);
#else
    shz_xmtrx_apply_reverse_aligned4_4x4(matrix);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_reverse_transpose_4x4(const shz_mat4x4_t* matrix) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_apply_reverse_transpose_4x4_sh4(matrix);
#else
    shz_xmtrx_apply_reverse_transpose_4x4_sw(matrix);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_reverse_transpose_unaligned_4x4(const float matrix[16]) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_apply_reverse_transpose_4x4((const shz_mat4x4_t*)matrix);
#else
    shz_xmtrx_apply_reverse_transpose_aligned4_4x4_sw(matrix);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_3x4(const shz_mat3x4_t* mat) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_apply_3x4_sh4(mat);
#else
    shz_xmtrx_apply_3x4_sw(mat);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_transpose_3x4(const shz_mat3x4_t* mat) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_apply_transpose_3x4_sh4(mat);
#else
    shz_xmtrx_apply_transpose_3x4_sw(mat);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_reverse_3x4(const shz_mat3x4_t* mat) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_apply_reverse_3x4_sh4(mat);
#else
    shz_xmtrx_apply_reverse_3x4_sw(mat);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_reverse_transpose_3x4(const shz_mat3x4_t* mat) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_apply_reverse_transpose_3x4_sh4(mat);
#else
    shz_xmtrx_apply_reverse_transpose_3x4_sw(mat);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_3x3(const shz_mat3x3_t* matrix) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_apply_3x3_sh4(matrix);
#else
    shz_xmtrx_apply_3x3_sw(matrix);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_transpose_3x3(const shz_mat3x3_t* matrix) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_apply_transpose_3x3_sh4(matrix);
#else
    shz_xmtrx_apply_transpose_3x3_sw(matrix);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_2x2(const shz_mat2x2_t* matrix) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_apply_2x2_sh4(matrix);
#else
    shz_xmtrx_apply_2x2_sw(matrix);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_set_translation(float x, float y, float z) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_set_translation_sh4(x, y, z);
#else
    shz_xmtrx_set_translation_sw(x, y, z);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_set_scale(float x, float y, float z) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_set_scale_sh4(x, y, z);
#else
    shz_xmtrx_set_scale_sw(x, y, z);
#endif
}

SHZ_FORCE_INLINE shz_vec3_t shz_xmtrx_get_translation(void) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    return shz_xmtrx_get_translation_sh4();
#else
    return shz_xmtrx_get_translation_sw();
#endif
}

SHZ_FORCE_INLINE shz_vec3_t shz_xmtrx_get_scale(void) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    return shz_xmtrx_get_scale_sh4();
#else
    return shz_xmtrx_get_scale_sw();
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_add_translation(float x, float y, float z) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_add_translation_sh4(x, y, z);
#else
    shz_xmtrx_add_translation_sw(x, y, z);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_translation(float x, float y, float z) SHZ_NOEXCEPT {
    shz_xmtrx_add_translation(x, y, z);
}

SHZ_FORCE_INLINE void shz_xmtrx_scale_3x3(float x, float y, float z) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_scale_3x3_sh4(x, y, z);
#else
    shz_xmtrx_scale_3x3_sw(x, y, z);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_scale(float x, float y, float z) SHZ_NOEXCEPT {
    shz_xmtrx_scale_3x3(x, y, z);
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_rotation_x(float x) SHZ_NOEXCEPT {
    shz_xmtrx_rotate_x(x);
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_rotation_y(float y) SHZ_NOEXCEPT {
    shz_xmtrx_rotate_y(y);
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_rotation_z(float z) SHZ_NOEXCEPT {
    shz_xmtrx_rotate_z(z);
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_rotation(float angle, float x, float y, float z) SHZ_NOEXCEPT {
    shz_xmtrx_rotate(angle, x, y, z);
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_quat(shz_quat_t q) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_rotate_quat_sh4(q);
#else
    shz_xmtrx_rotate_quat_sw(q);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_rotation_quat(shz_quat_t q) SHZ_NOEXCEPT {
    shz_xmtrx_rotate_quat(q);
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_rotation_xyz(float xAngle, float yAngle, float zAngle) SHZ_NOEXCEPT {
    shz_xmtrx_rotate_xyz(xAngle, yAngle, zAngle);
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_rotation_zyx(float zAngle, float yAngle, float xAngle) SHZ_NOEXCEPT {
    shz_xmtrx_rotate_zyx(zAngle, yAngle, xAngle);
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_rotation_zxy(float zAngle, float xAngle, float yAngle) SHZ_NOEXCEPT {
    shz_xmtrx_rotate_zxy(zAngle, xAngle, yAngle);
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_rotation_yxz(float yAngle, float xAngle, float zAngle) SHZ_NOEXCEPT {
    shz_xmtrx_rotate_yxz(yAngle, xAngle, zAngle);
}

SHZ_FORCE_INLINE void shz_xmtrx_skew_symmetric(float x, float y, float z) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_skew_symmetric_sh4(x, y, z);
#else
    shz_xmtrx_skew_symmetric_sw(x, y, z);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_symmetric_skew(float x, float y, float z) SHZ_NOEXCEPT {
    shz_xmtrx_skew_symmetric(x, y, z);
}

SHZ_FORCE_INLINE void shz_xmtrx_lookat(shz_vec3_t eye,
                                             shz_vec3_t center,
                                             shz_vec3_t up) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_lookat_sh4(eye, center, up);
#else
    shz_xmtrx_lookat_sw(eye, center, up);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_lookat(shz_vec3_t eye,
                                             shz_vec3_t center,
                                             shz_vec3_t up) SHZ_NOEXCEPT {
    shz_xmtrx_lookat(eye, center, up);
}

SHZ_FORCE_INLINE void shz_xmtrx_ortho(float left, float right, float bottom, float top, float znear, float zfar) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_ortho_sh4(left, right, bottom, top, znear, zfar);
#else
    shz_xmtrx_ortho_sw(left, right, bottom, top, znear, zfar);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_ortho(float left, float right, float bottom, float top, float znear, float zfar) SHZ_NOEXCEPT {
    shz_xmtrx_ortho(left, right, bottom, top, znear, zfar);
}

SHZ_FORCE_INLINE void shz_xmtrx_frustum(float left, float right, float bottom, float top, float znear, float zfar) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_frustum_sh4(left, right, bottom, top, znear, zfar);
#else
    shz_xmtrx_frustum_sw(left, right, bottom, top, znear, zfar);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_frustum(float left, float right, float bottom, float top, float znear, float zfar) SHZ_NOEXCEPT {
    shz_xmtrx_frustum(left, right, bottom, top, znear, zfar);
}

SHZ_FORCE_INLINE void shz_xmtrx_perspective(float fov, float aspect, float znear) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_perspective_sh4(fov, aspect, znear);
#else
    shz_xmtrx_perspective_sw(fov, aspect, znear);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_perspective(float fov, float aspect, float znear) SHZ_NOEXCEPT {
    shz_xmtrx_perspective(fov, aspect, znear);
}

SHZ_FORCE_INLINE void shz_xmtrx_screen(float width, float height) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_screen_sh4(width, height);
#else
    shz_xmtrx_screen_sw(width, height);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_screen(float width, float height) SHZ_NOEXCEPT {
    shz_xmtrx_screen(width, height);
}

SHZ_FORCE_INLINE void shz_xmtrx_permute_wxyz(void) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_permute_wxyz_sh4();
#else
    shz_xmtrx_permute_wxyz_sw();
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_permutation_wxyz(void) SHZ_NOEXCEPT {
    shz_xmtrx_permute_wxyz();
}

SHZ_FORCE_INLINE void shz_xmtrx_permute_yzwx(void) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_permute_yzwx_sh4();
#else
    shz_xmtrx_permute_yzwx_sw();
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_permutation_yzwx(void) SHZ_NOEXCEPT {
    shz_xmtrx_permute_yzwx();
}

SHZ_FORCE_INLINE void shz_xmtrx_permute_wzyx(void) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_permute_wzyx_sh4();
#else
    shz_xmtrx_permute_wzyx_sw();
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_permutation_wzyx(void) SHZ_NOEXCEPT {
    shz_xmtrx_permute_wzyx();
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_self(void) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_apply_self_sh4();
#else
    shz_xmtrx_apply_self_sw();
#endif
}

/* ========== GL Transformations ========== */

SHZ_FORCE_INLINE void shz_xmtrx_translate(float x, float y, float z) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_translate_sh4(x, y, z);
#else
    shz_xmtrx_translate_sw(x, y, z);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_scale(float x, float y, float z) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_scale_sh4(x, y, z);
#else
    shz_xmtrx_scale_sw(x, y, z);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_x(float radians) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_rotate_x_sh4(radians);
#else
    shz_xmtrx_rotate_x_sw(radians);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_y(float radians) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_rotate_y_sh4(radians);
#else
    shz_xmtrx_rotate_y_sw(radians);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_z(float radians) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_rotate_z_sh4(radians);
#else
    shz_xmtrx_rotate_z_sw(radians);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_x_u16(uint16_t radians16) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_rotate_x_u16_sh4(radians16);
#else
    shz_xmtrx_rotate_x_u16_sw(radians16);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_y_u16(uint16_t radians16) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_rotate_y_u16_sh4(radians16);
#else
    shz_xmtrx_rotate_y_u16_sw(radians16);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_z_u16(uint16_t radians16) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_rotate_z_u16_sh4(radians16);
#else
    shz_xmtrx_rotate_z_u16_sw(radians16);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_x_yz(float y, float z) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_rotate_x_yz_sh4(y, z);
#else
    shz_xmtrx_rotate_x_yz_sw(y, z);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_y_xz(float x, float z) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_rotate_y_xz_sh4(x, z);
#else
    shz_xmtrx_rotate_y_xz_sw(x, z);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_z_xy(float x, float y) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_rotate_z_xy_sh4(x, y);
#else
    shz_xmtrx_rotate_z_xy_sw(x, y);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_xyz(float xAngle, float yAngle, float zAngle) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_rotate_xyz_sh4(xAngle, yAngle, zAngle);
#else
    shz_xmtrx_rotate_x(xAngle);
    shz_xmtrx_rotate_y(yAngle);
    shz_xmtrx_rotate_z(zAngle);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_zyx(float zAngle, float yAngle, float xAngle) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_rotate_zyx_sh4(zAngle, yAngle, xAngle);
#else
    shz_xmtrx_rotate_z(zAngle);
    shz_xmtrx_rotate_y(yAngle);
    shz_xmtrx_rotate_x(xAngle);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_zxy(float zAngle, float xAngle, float yAngle) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_rotate_zxy_sh4(zAngle, xAngle, yAngle);
#else
    shz_xmtrx_rotate_z(zAngle);
    shz_xmtrx_rotate_x(xAngle);
    shz_xmtrx_rotate_y(yAngle);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_yxz(float yAngle, float xAngle, float zAngle) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_rotate_yxz_sh4(yAngle, xAngle, zAngle);
#else
    shz_xmtrx_rotate_y(yAngle);
    shz_xmtrx_rotate_x(xAngle);
    shz_xmtrx_rotate_z(zAngle);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_yzx(float yAngle, float zAngle, float xAngle) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_rotate_yzx_sh4(yAngle, zAngle, xAngle);
#else
    shz_xmtrx_rotate_y(yAngle);
    shz_xmtrx_rotate_z(zAngle);
    shz_xmtrx_rotate_x(xAngle);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_xyz_u16(uint16_t xAngle, uint16_t yAngle, uint16_t zAngle) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_rotate_xyz_u16_sh4(xAngle, yAngle, zAngle);
#else
    shz_xmtrx_rotate_x_u16(xAngle);
    shz_xmtrx_rotate_y_u16(yAngle);
    shz_xmtrx_rotate_z_u16(zAngle);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_zyx_u16(uint16_t zAngle, uint16_t yAngle, uint16_t xAngle) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_rotate_zyx_u16_sh4(zAngle, yAngle, xAngle);
#else
    shz_xmtrx_rotate_z_u16(zAngle);
    shz_xmtrx_rotate_y_u16(yAngle);
    shz_xmtrx_rotate_x_u16(xAngle);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_zxy_u16(uint16_t zAngle, uint16_t xAngle, uint16_t yAngle) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_rotate_zxy_u16_sh4(zAngle, xAngle, yAngle);
#else
    shz_xmtrx_rotate_z_u16(zAngle);
    shz_xmtrx_rotate_x_u16(xAngle);
    shz_xmtrx_rotate_y_u16(yAngle);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_yxz_u16(uint16_t yAngle, uint16_t xAngle, uint16_t zAngle) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_rotate_yxz_u16_sh4(yAngle, xAngle, zAngle);
#else
    shz_xmtrx_rotate_y_u16(yAngle);
    shz_xmtrx_rotate_x_u16(xAngle);
    shz_xmtrx_rotate_z_u16(zAngle);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_yzx_u16(uint16_t yAngle, uint16_t zAngle, uint16_t xAngle) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_rotate_yzx_u16_sh4(yAngle, zAngle, xAngle);
#else
    shz_xmtrx_rotate_y_u16(yAngle);
    shz_xmtrx_rotate_z_u16(zAngle);
    shz_xmtrx_rotate_x_u16(xAngle);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_trs_xyz(const shz_vec3_t* pos, float xAngle, float yAngle, float zAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_trs_xyz_sh4(pos, xAngle, yAngle, zAngle, scale);
#else
    shz_xmtrx_trs_xyz_sw(pos, xAngle, yAngle, zAngle, scale);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_trs_zyx(const shz_vec3_t* pos, float zAngle, float yAngle, float xAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_trs_zyx_sh4(pos, zAngle, yAngle, xAngle, scale);
#else
    shz_xmtrx_trs_zyx_sw(pos, zAngle, yAngle, xAngle, scale);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_trs_zxy(const shz_vec3_t* pos, float zAngle, float xAngle, float yAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_trs_zxy_sh4(pos, zAngle, xAngle, yAngle, scale);
#else
    shz_xmtrx_trs_zxy_sw(pos, zAngle, xAngle, yAngle, scale);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_trs_yxz(const shz_vec3_t* pos, float yAngle, float xAngle, float zAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_trs_yxz_sh4(pos, yAngle, xAngle, zAngle, scale);
#else
    shz_xmtrx_trs_yxz_sw(pos, yAngle, xAngle, zAngle, scale);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_trs_yzx(const shz_vec3_t* pos, float yAngle, float zAngle, float xAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_trs_yzx_sh4(pos, yAngle, zAngle, xAngle, scale);
#else
    shz_xmtrx_trs_yzx_sw(pos, yAngle, zAngle, xAngle, scale);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_trs_xyz_u16(const shz_vec3_t* pos, uint16_t xAngle, uint16_t yAngle, uint16_t zAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_trs_xyz_u16_sh4(pos, xAngle, yAngle, zAngle, scale);
#else
    shz_xmtrx_trs_xyz_u16_sw(pos, xAngle, yAngle, zAngle, scale);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_trs_zyx_u16(const shz_vec3_t* pos, uint16_t zAngle, uint16_t yAngle, uint16_t xAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_trs_zyx_u16_sh4(pos, zAngle, yAngle, xAngle, scale);
#else
    shz_xmtrx_trs_zyx_u16_sw(pos, zAngle, yAngle, xAngle, scale);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_trs_zxy_u16(const shz_vec3_t* pos, uint16_t zAngle, uint16_t xAngle, uint16_t yAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_trs_zxy_u16_sh4(pos, zAngle, xAngle, yAngle, scale);
#else
    shz_xmtrx_trs_zxy_u16_sw(pos, zAngle, xAngle, yAngle, scale);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_trs_yxz_u16(const shz_vec3_t* pos, uint16_t yAngle, uint16_t xAngle, uint16_t zAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_trs_yxz_u16_sh4(pos, yAngle, xAngle, zAngle, scale);
#else
    shz_xmtrx_trs_yxz_u16_sw(pos, yAngle, xAngle, zAngle, scale);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_trs_yzx_u16(const shz_vec3_t* pos, uint16_t yAngle, uint16_t zAngle, uint16_t xAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_trs_yzx_u16_sh4(pos, yAngle, zAngle, xAngle, scale);
#else
    shz_xmtrx_trs_yzx_u16_sw(pos, yAngle, zAngle, xAngle, scale);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_trs_dir(const shz_vec3_t* pos, float radians, shz_vec3_t dir, const shz_vec3_t* scale) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_trs_dir_sh4(pos, radians, dir, scale);
#else
    shz_xmtrx_trs_dir_sw(pos, radians, dir, scale);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_trs(const shz_vec3_t* pos, float radians, shz_vec3_t axis, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    shz_xmtrx_trs_dir(pos, radians, shz_vec3_normalize(axis), scale);
}

SHZ_FORCE_INLINE void shz_xmtrx_trs_quat(const shz_vec3_t* pos, shz_quat_t quat, const shz_vec3_t* scale) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_trs_quat_sh4(pos, quat, scale);
#else
    shz_xmtrx_trs_quat_sw(pos, quat, scale);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_trs_xyz(const shz_vec3_t* pos, float xAngle, float yAngle, float zAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_trs_xyz_sh4(pos, xAngle, yAngle, zAngle, scale);
#else
    shz_xmtrx_init_trs_xyz_sw(pos, xAngle, yAngle, zAngle, scale);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_trs_zyx(const shz_vec3_t* pos, float zAngle, float yAngle, float xAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_trs_zyx_sh4(pos, zAngle, yAngle, xAngle, scale);
#else
    shz_xmtrx_init_trs_zyx_sw(pos, zAngle, yAngle, xAngle, scale);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_trs_zxy(const shz_vec3_t* pos, float zAngle, float xAngle, float yAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_trs_zxy_sh4(pos, zAngle, xAngle, yAngle, scale);
#else
    shz_xmtrx_init_trs_zxy_sw(pos, zAngle, xAngle, yAngle, scale);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_trs_yxz(const shz_vec3_t* pos, float yAngle, float xAngle, float zAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_trs_yxz_sh4(pos, yAngle, xAngle, zAngle, scale);
#else
    shz_xmtrx_init_trs_yxz_sw(pos, yAngle, xAngle, zAngle, scale);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_trs_yzx(const shz_vec3_t* pos, float yAngle, float zAngle, float xAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_trs_yzx_sh4(pos, yAngle, zAngle, xAngle, scale);
#else
    shz_xmtrx_init_trs_yzx_sw(pos, yAngle, zAngle, xAngle, scale);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_trs_xyz_u16(const shz_vec3_t* pos, uint16_t xAngle, uint16_t yAngle, uint16_t zAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_trs_xyz_u16_sh4(pos, xAngle, yAngle, zAngle, scale);
#else
    shz_xmtrx_init_trs_xyz_u16_sw(pos, xAngle, yAngle, zAngle, scale);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_trs_zyx_u16(const shz_vec3_t* pos, uint16_t zAngle, uint16_t yAngle, uint16_t xAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_trs_zyx_u16_sh4(pos, zAngle, yAngle, xAngle, scale);
#else
    shz_xmtrx_init_trs_zyx_u16_sw(pos, zAngle, yAngle, xAngle, scale);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_trs_zxy_u16(const shz_vec3_t* pos, uint16_t zAngle, uint16_t xAngle, uint16_t yAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_trs_zxy_u16_sh4(pos, zAngle, xAngle, yAngle, scale);
#else
    shz_xmtrx_init_trs_zxy_u16_sw(pos, zAngle, xAngle, yAngle, scale);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_trs_yxz_u16(const shz_vec3_t* pos, uint16_t yAngle, uint16_t xAngle, uint16_t zAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_trs_yxz_u16_sh4(pos, yAngle, xAngle, zAngle, scale);
#else
    shz_xmtrx_init_trs_yxz_u16_sw(pos, yAngle, xAngle, zAngle, scale);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_trs_yzx_u16(const shz_vec3_t* pos, uint16_t yAngle, uint16_t zAngle, uint16_t xAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_trs_yzx_u16_sh4(pos, yAngle, zAngle, xAngle, scale);
#else
    shz_xmtrx_init_trs_yzx_u16_sw(pos, yAngle, zAngle, xAngle, scale);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_trs_dir(const shz_vec3_t* pos, float radians, shz_vec3_t dir, const shz_vec3_t* scale) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_trs_dir_sh4(pos, radians, dir, scale);
#else
    shz_xmtrx_init_trs_dir_sw(pos, radians, dir, scale);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_init_trs(const shz_vec3_t* pos, float radians, shz_vec3_t axis, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    shz_xmtrx_init_trs_dir(pos, radians, shz_vec3_normalize(axis), scale);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_trs_quat(const shz_vec3_t* pos, shz_quat_t quat, const shz_vec3_t* scale) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_init_trs_quat_sh4(pos, quat, scale);
#else
    shz_xmtrx_init_trs_quat_sw(pos, quat, scale);
#endif
}

SHZ_INLINE void shz_xmtrx_rotate(float angle, float x, float y, float z) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_rotate_sh4(angle, x, y, z);
#else
    shz_xmtrx_rotate_sw(angle, x, y, z);
#endif
}

SHZ_INLINE void shz_xmtrx_rotate_dir(float angle, float x, float y, float z) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_rotate_dir_sh4(angle, x, y, z);
#else
    shz_xmtrx_rotate_dir_sw(angle, x, y, z);
#endif
}

SHZ_INLINE void shz_xmtrx_rotate_u16(uint16_t radians16, float x, float y, float z) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_rotate_u16_sh4(radians16, x, y, z);
#else
    shz_xmtrx_rotate_u16_sw(radians16, x, y, z);
#endif
}

SHZ_INLINE void shz_xmtrx_rotate_dir_u16(uint16_t radians16, float x, float y, float z) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_rotate_dir_u16_sh4(radians16, x, y, z);
#else
    shz_xmtrx_rotate_dir_u16_sw(radians16, x, y, z);
#endif
}

/* ========== Reverse GL Transformations ========== */

SHZ_FORCE_INLINE void shz_xmtrx_translate_reverse(float x, float y, float z) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_translate_reverse_sh4(x, y, z);
#else
    shz_xmtrx_translate_reverse_sw(x, y, z);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_scale_reverse(float x, float y, float z) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_scale_reverse_sh4(x, y, z);
#else
    shz_xmtrx_scale_reverse_sw(x, y, z);
#endif
}

/* ========== Compound Operations ========== */

SHZ_FORCE_INLINE void shz_xmtrx_load_apply_4x4(const shz_mat4x4_t* matrix1,
                                               const shz_mat4x4_t* matrix2) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_load_apply_4x4_sh4(matrix1, matrix2);
#else
    shz_xmtrx_load_apply_4x4_sw(matrix1, matrix2);
#endif
}

SHZ_INLINE void shz_xmtrx_load_apply_unaligned_4x4(const float matrix1[16],
                                                   const float matrix2[16]) SHZ_NOEXCEPT {
    shz_xmtrx_load_unaligned_4x4(matrix1);
    shz_xmtrx_apply_unaligned_4x4(matrix2);
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_store_4x4(shz_mat4x4_t* out,
                                                const shz_mat4x4_t* in) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_apply_store_4x4_sh4(out, in);
#else
    shz_xmtrx_apply_store_4x4_sw(out, in);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_store_unaligned_4x4(float out[16], const float in[16]) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_apply_store_aligned4_4x4_sh4(out, in);
#else
    shz_xmtrx_apply_store_aligned4_4x4_sw(out, in);
#endif
}

SHZ_INLINE void shz_xmtrx_load_apply_store_unaligned_4x4(float out[16],
                                                        const float mat1[16],
                                                        const float mat2[16]) SHZ_NOEXCEPT {
    shz_xmtrx_load_apply_unaligned_4x4(mat1, mat2);
    shz_xmtrx_store_unaligned_4x4(out);
}

SHZ_INLINE void shz_xmtrx_load_apply_store_4x4(shz_mat4x4_t* out,
                                               const shz_mat4x4_t* mat1,
                                               const shz_mat4x4_t* mat2) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    SHZ_ASSERT_FPSCR_SZ_(0);
    shz_xmtrx_load_apply_store_4x4_sh4(out, mat1, mat2);
#else
    shz_xmtrx_load_apply_store_4x4_sw(out, mat1, mat2);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_load_add_4x4(const shz_mat4x4_t* matrix1,
                                             const shz_mat4x4_t* matrix2) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_load_add_4x4_sh4(matrix1, matrix2);
#else
    shz_xmtrx_load_add_4x4_sw(matrix1, matrix2);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_load_apply_3x4(const shz_mat3x4_t* matrix1,
                                               const shz_mat3x4_t* matrix2) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_load_apply_3x4_sh4(matrix1, matrix2);
#else
    shz_xmtrx_load_apply_3x4_sw(matrix1, matrix2);
#endif
}

SHZ_INLINE void shz_xmtrx_load_apply_store_3x4(shz_mat3x4_t* out,
                                               const shz_mat3x4_t* mat1,
                                               const shz_mat3x4_t* mat2) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_load_apply_store_3x4_sh4(out, mat1, mat2);
#else
    shz_xmtrx_load_apply_store_3x4_sw(out, mat1, mat2);
#endif
}

SHZ_INLINE void shz_xmtrx_load_apply_store_3x3(shz_mat3x3_t* out,
                                               const shz_mat3x3_t* mat1,
                                               const shz_mat3x3_t* mat2) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_load_apply_store_3x3_sh4(out, mat1, mat2);
#else
    shz_xmtrx_load_apply_store_3x3_sw(out, mat1, mat2);
#endif
}

/* ========== Miscellaneous ========== */

SHZ_FORCE_INLINE void shz_xmtrx_add_4x4(const shz_mat4x4_t* mat) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_add_4x4_sh4(mat);
#else
    shz_xmtrx_add_4x4_sw(mat);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_sub_4x4(const shz_mat4x4_t* mat) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_sub_4x4_sh4(mat);
#else
    shz_xmtrx_sub_4x4_sw(mat);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_transpose(void) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_transpose_sh4();
#else
    shz_xmtrx_transpose_sw();
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_negate(void) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_negate_sh4();
#else
    shz_xmtrx_negate_sw();
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_abs(void) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_abs_sh4();
#else
    shz_xmtrx_abs_sw();
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_invert_rigid(void) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_invert_rigid_sh4();
#else
    shz_xmtrx_invert_rigid_sw();
#endif
}

SHZ_FORCE_INLINE float shz_xmtrx_trace_2x2(void) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    return shz_xmtrx_trace_2x2_sh4();
#else
    return shz_xmtrx_trace_2x2_sw();
#endif
}

SHZ_FORCE_INLINE float shz_xmtrx_trace_3x3(void) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    return shz_xmtrx_trace_3x3_sh4();
#else
    return shz_xmtrx_trace_3x3_sw();
#endif
}

SHZ_FORCE_INLINE float shz_xmtrx_trace_4x4(void) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    return shz_xmtrx_trace_4x4_sh4();
#else
    return shz_xmtrx_trace_4x4_sw();
#endif
}

SHZ_FORCE_INLINE shz_quat_t shz_xmtrx_to_quat(void) SHZ_NOEXCEPT {
    return shz_xmtrx_get_rotation_quat();
}

SHZ_FORCE_INLINE void shz_xmtrx_blend(const shz_mat4x4_t* matrix, float weight) SHZ_NOEXCEPT {
    shz_xmtrx_blend_4x4(matrix, weight);
}

SHZ_FORCE_INLINE void shz_xmtrx_blend_4x4(const shz_mat4x4_t* matrix, float weight) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_blend_4x4_sh4(matrix, weight);
#else
    shz_xmtrx_blend_4x4_sw(matrix, weight);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_blend_3x4(const shz_mat3x4_t* matrix, float weight) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_blend_3x4_sh4(matrix, weight);
#else
    shz_xmtrx_blend_3x4_sw(matrix, weight);
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_blend_4x3(const shz_mat4x3_t* matrix, float weight) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_blend_4x3_sh4(matrix, weight);
#else
    shz_xmtrx_blend_4x3_sw(matrix, weight);
#endif
}

SHZ_FORCE_INLINE shz_quat_t shz_xmtrx_get_rotation_quat(void) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    return shz_xmtrx_get_rotation_quat_sh4();
#else
    return shz_xmtrx_get_rotation_quat_sw();
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_get_rotation(float* angle, shz_vec3_t* axis) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_get_rotation_sh4(angle, axis);
#else
    shz_xmtrx_get_rotation_sw(angle, axis);
#endif
}

SHZ_FORCE_INLINE shz_vec3_t shz_xmtrx_get_rotation_xyz(void) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    return shz_xmtrx_get_rotation_xyz_sh4();
#else
    return shz_xmtrx_get_rotation_xyz_sw();
#endif
}

SHZ_FORCE_INLINE shz_vec3_t shz_xmtrx_get_rotation_zyx(void) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    return shz_xmtrx_get_rotation_zyx_sh4();
#else
    return shz_xmtrx_get_rotation_zyx_sw();
#endif
}

SHZ_FORCE_INLINE shz_vec3_t shz_xmtrx_get_rotation_zxy(void) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    return shz_xmtrx_get_rotation_zxy_sh4();
#else
    return shz_xmtrx_get_rotation_zxy_sw();
#endif
}

SHZ_FORCE_INLINE shz_vec3_t shz_xmtrx_get_rotation_yxz(void) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    return shz_xmtrx_get_rotation_yxz_sh4();
#else
    return shz_xmtrx_get_rotation_yxz_sw();
#endif
}

SHZ_FORCE_INLINE shz_vec3_t shz_xmtrx_get_rotation_yzx(void) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    return shz_xmtrx_get_rotation_yzx_sh4();
#else
    return shz_xmtrx_get_rotation_yzx_sw();
#endif
}

SHZ_FORCE_INLINE float shz_xmtrx_determinant(void) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    return shz_xmtrx_determinant_sh4();
#else
    return shz_xmtrx_determinant_sw();
#endif
}

SHZ_FORCE_INLINE void shz_xmtrx_invert(void) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_invert_sh4();
#else
    shz_xmtrx_invert_sw();
#endif
}

/* ========== Hamilton Products ========== */

SHZ_FORCE_INLINE void shz_xmtrx_load_quat(const shz_quat_t* q) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    shz_xmtrx_load_quat_sh4(q);
#else
    shz_xmtrx_load_quat_sw(q);
#endif
}

SHZ_FORCE_INLINE shz_quat_t shz_xmtrx_transform_quat(shz_quat_t p) SHZ_NOEXCEPT {
    const shz_vec4_t o = shz_xmtrx_transform_vec4(shz_vec4_init(p.w, p.x, p.y, p.z));

    return shz_quat_init(o.x, o.y, o.z, o.w);
}

SHZ_FORCE_INLINE void shz_xmtrx_load_apply_store_quat(      shz_quat_t* o,
                                                      const shz_quat_t* q,
                                                      const shz_quat_t* p) SHZ_NOEXCEPT {
    shz_xmtrx_load_quat(q);
    *o = shz_xmtrx_transform_quat(*p);
}

/* ========== Transformations ========== */

SHZ_FORCE_INLINE shz_vec4_t shz_xmtrx_transform_vec4(shz_vec4_t vec) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    return shz_xmtrx_transform_vec4_sh4(vec);
#else
    return shz_xmtrx_transform_vec4_sw(vec);
#endif
}

SHZ_FORCE_INLINE shz_vec3_t shz_xmtrx_transform_vec3(shz_vec3_t vec) SHZ_NOEXCEPT {
    return shz_xmtrx_transform_vec4(shz_vec3_vec4(vec, 0.0f)).xyz;
}

SHZ_FORCE_INLINE shz_vec2_t shz_xmtrx_transform_vec2(shz_vec2_t vec) SHZ_NOEXCEPT {
    return shz_xmtrx_transform_vec3(shz_vec2_vec3(vec, 0.0f)).xy;
}

SHZ_FORCE_INLINE shz_vec2_t shz_xmtrx_transform_point2(shz_vec2_t pt) SHZ_NOEXCEPT {
    return shz_xmtrx_transform_vec4(shz_vec2_vec4(pt, 0.0f, 1.0f)).xy;
}

SHZ_FORCE_INLINE shz_vec3_t shz_xmtrx_transform_point3(shz_vec3_t pt) SHZ_NOEXCEPT {
    return shz_xmtrx_transform_vec4(shz_vec3_vec4(pt, 1.0f)).xyz;
}

SHZ_FORCE_INLINE void shz_xmtrx_transform_points3(shz_vec3_t* dst, const shz_vec3_t* src, size_t count) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    if(count > 0) // The routine prefetches src before it looks at count.
        shz_xmtrx_transform_points3_sh4(dst, src, count);
#else
    shz_xmtrx_transform_points3_sw(dst, src, count);
#endif
}

SHZ_FORCE_INLINE shz_vec4_t shz_xmtrx_transform_vec4_transpose(shz_vec4_t vec) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    return shz_xmtrx_transform_vec4_transpose_sh4(vec);
#else
    return shz_xmtrx_transform_vec4_transpose_sw(vec);
#endif
}

SHZ_FORCE_INLINE shz_vec3_t shz_xmtrx_transform_vec3_transpose(shz_vec3_t vec) SHZ_NOEXCEPT {
#if SHZ_BACKEND == SHZ_SH4
    return shz_xmtrx_transform_vec3_transpose_sh4(vec);
#else
    return shz_xmtrx_transform_vec3_transpose_sw(vec);
#endif
}

SHZ_FORCE_INLINE shz_vec2_t shz_xmtrx_transform_point2_transpose(shz_vec2_t pt) SHZ_NOEXCEPT {
    return shz_xmtrx_transform_vec4_transpose(shz_vec2_vec4(pt, 0.0f, 1.0f)).xy;
}

SHZ_FORCE_INLINE shz_vec3_t shz_xmtrx_transform_point3_transpose(shz_vec3_t pt) SHZ_NOEXCEPT {
    return shz_xmtrx_transform_vec4_transpose(shz_vec3_vec4(pt, 1.0f)).xyz;
}

/* ========== Init Compositions ========== */

SHZ_FORCE_INLINE void shz_xmtrx_init_lookat(shz_vec3_t eye, shz_vec3_t center, shz_vec3_t up) SHZ_NOEXCEPT {
    shz_xmtrx_init_identity();
    shz_xmtrx_lookat(eye, center, up);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_ortho(float left, float right, float bottom, float top, float znear, float zfar) SHZ_NOEXCEPT {
    shz_xmtrx_init_identity();
    shz_xmtrx_ortho(left, right, bottom, top, znear, zfar);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_frustum(float left, float right, float bottom, float top, float znear, float zfar) SHZ_NOEXCEPT {
    shz_xmtrx_init_identity();
    shz_xmtrx_frustum(left, right, bottom, top, znear, zfar);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_perspective(float fov, float aspect, float znear) SHZ_NOEXCEPT {
    shz_xmtrx_init_identity();
    shz_xmtrx_perspective(fov, aspect, znear);
}

