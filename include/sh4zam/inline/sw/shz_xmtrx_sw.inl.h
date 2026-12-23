//! \cond INTERNAL
/*! \file
    \brief Software implementation of the XMTRX API.
    \ingroup xmtrx

    This file contains the generic implementation routines for
    the XMTRX (active matrix) API, which are platform-independent,
    shared, and may be run anywhere. They're offered as part of the
    SW back-end.

    The SH4's XMTRX lives in 16 hardware FP back-bank registers.
    This SW backend simulates it with a file-scoped static matrix.

    \author 2026 Falco Girgis

    \copyright MIT License

    \important Do not copy this file or its routines into other projects. Use the
               KOS-ports build or add SH4ZAM as a git submodule. See AGENTS.md.
*/
#ifndef SHZ_XMTRX_SW_INL_H
#define SHZ_XMTRX_SW_INL_H

#include <math.h>
#include <string.h>
#include <assert.h>
#include <stdalign.h>

shz_mat4x4_t* shz_xmtrx_state_(void);

void shz_xmtrx_load_apply_store_4x4_sw(shz_mat4x4_t* out, const shz_mat4x4_t* mat1, const shz_mat4x4_t* mat2);
void shz_xmtrx_load_apply_store_3x4_sw(shz_mat3x4_t* out, const shz_mat3x4_t* mat1, const shz_mat3x4_t* mat2);
void shz_xmtrx_load_apply_store_3x3_sw(shz_mat3x3_t* out, const shz_mat3x3_t* mat1, const shz_mat3x3_t* mat2);

/* ========== Internal Helpers ========== */

/* result = state * vec (simulates ftrv instruction) */
static inline shz_vec4_t shz_xmtrx_ftrv_(shz_vec4_t v) {
    const shz_vec4_t* SHZ_RESTRICT c = shz_xmtrx_state_()->col;
    return shz_vec4_init(
        c[0].x * v.x + c[1].x * v.y + c[2].x * v.z + c[3].x * v.w,
        c[0].y * v.x + c[1].y * v.y + c[2].y * v.z + c[3].y * v.w,
        c[0].z * v.x + c[1].z * v.y + c[2].z * v.z + c[3].z * v.w,
        c[0].w * v.x + c[1].w * v.y + c[2].w * v.z + c[3].w * v.w
    );
}

/* state = state * B (forward multiply: transform each column of B by state) */
static inline void shz_xmtrx_mul4x4_cols_(const shz_vec4_t* b) {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    shz_vec4_t r0 = shz_xmtrx_ftrv_(b[0]);
    shz_vec4_t r1 = shz_xmtrx_ftrv_(b[1]);
    shz_vec4_t r2 = shz_xmtrx_ftrv_(b[2]);
    shz_vec4_t r3 = shz_xmtrx_ftrv_(b[3]);
    xmtrx_state_->col[0] = r0;
    xmtrx_state_->col[1] = r1;
    xmtrx_state_->col[2] = r2;
    xmtrx_state_->col[3] = r3;
}

static inline void shz_xmtrx_mul4x4_colsf_(const float b[16]) {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    shz_vec4_t r0 = shz_xmtrx_ftrv_(shz_vec4_init(b[ 0], b[ 1], b[ 2], b[ 3]));
    shz_vec4_t r1 = shz_xmtrx_ftrv_(shz_vec4_init(b[ 4], b[ 5], b[ 6], b[ 7]));
    shz_vec4_t r2 = shz_xmtrx_ftrv_(shz_vec4_init(b[ 8], b[ 9], b[10], b[11]));
    shz_vec4_t r3 = shz_xmtrx_ftrv_(shz_vec4_init(b[12], b[13], b[14], b[15]));
    xmtrx_state_->col[0] = r0;
    xmtrx_state_->col[1] = r1;
    xmtrx_state_->col[2] = r2;
    xmtrx_state_->col[3] = r3;
}

/* state = A * state (reverse multiply: load A, transform each column of old state) */
static inline void shz_xmtrx_rmul4x4_cols_(const shz_vec4_t* a) {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    shz_vec4_t old[4];
    old[0] = xmtrx_state_->col[0];
    old[1] = xmtrx_state_->col[1];
    old[2] = xmtrx_state_->col[2];
    old[3] = xmtrx_state_->col[3];

    xmtrx_state_->col[0] = a[0];
    xmtrx_state_->col[1] = a[1];
    xmtrx_state_->col[2] = a[2];
    xmtrx_state_->col[3] = a[3];

    shz_vec4_t r0 = shz_xmtrx_ftrv_(old[0]);
    shz_vec4_t r1 = shz_xmtrx_ftrv_(old[1]);
    shz_vec4_t r2 = shz_xmtrx_ftrv_(old[2]);
    shz_vec4_t r3 = shz_xmtrx_ftrv_(old[3]);
    xmtrx_state_->col[0] = r0;
    xmtrx_state_->col[1] = r1;
    xmtrx_state_->col[2] = r2;
    xmtrx_state_->col[3] = r3;
}

/* state = A * state (reverse multiply: load A from a raw float array, transform
   each column of old state). See shz_xmtrx_rmul4x4_cols_(). */
static inline void shz_xmtrx_rmul4x4_colsf_(const float b[16]) {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    shz_vec4_t old[4];
    old[0] = xmtrx_state_->col[0];
    old[1] = xmtrx_state_->col[1];
    old[2] = xmtrx_state_->col[2];
    old[3] = xmtrx_state_->col[3];

    xmtrx_state_->col[0] = shz_vec4_init(b[ 0], b[ 1], b[ 2], b[ 3]);
    xmtrx_state_->col[1] = shz_vec4_init(b[ 4], b[ 5], b[ 6], b[ 7]);
    xmtrx_state_->col[2] = shz_vec4_init(b[ 8], b[ 9], b[10], b[11]);
    xmtrx_state_->col[3] = shz_vec4_init(b[12], b[13], b[14], b[15]);

    shz_vec4_t r0 = shz_xmtrx_ftrv_(old[0]);
    shz_vec4_t r1 = shz_xmtrx_ftrv_(old[1]);
    shz_vec4_t r2 = shz_xmtrx_ftrv_(old[2]);
    shz_vec4_t r3 = shz_xmtrx_ftrv_(old[3]);
    xmtrx_state_->col[0] = r0;
    xmtrx_state_->col[1] = r1;
    xmtrx_state_->col[2] = r2;
    xmtrx_state_->col[3] = r3;
}

/* ========== Accessors ========== */

SHZ_FORCE_INLINE float shz_xmtrx_read_sw(shz_xmtrx_reg_t xf) SHZ_NOEXCEPT {
    return shz_xmtrx_state_()->elem[xf];
}

SHZ_FORCE_INLINE void shz_xmtrx_write_sw(shz_xmtrx_reg_t xf, float value) SHZ_NOEXCEPT {
    shz_xmtrx_state_()->elem[xf] = value;
}

SHZ_FORCE_INLINE shz_vec4_t shz_xmtrx_read_row_sw(unsigned int index) SHZ_NOEXCEPT {
    return shz_mat4x4_row(shz_xmtrx_state_(), index);
}

SHZ_FORCE_INLINE shz_vec4_t shz_xmtrx_read_col_sw(unsigned int index) SHZ_NOEXCEPT {
    return shz_mat4x4_col(shz_xmtrx_state_(), index);
}

SHZ_FORCE_INLINE void shz_xmtrx_write_row_sw(unsigned int index, shz_vec4_t value) SHZ_NOEXCEPT {
    shz_mat4x4_set_row(shz_xmtrx_state_(), index, value);
}

SHZ_FORCE_INLINE void shz_xmtrx_write_col_sw(unsigned int index, shz_vec4_t value) SHZ_NOEXCEPT {
    shz_mat4x4_set_col(shz_xmtrx_state_(), index, value);
}

SHZ_FORCE_INLINE void shz_xmtrx_swap_rows_sw(unsigned int index1, unsigned int index2) SHZ_NOEXCEPT {
    shz_mat4x4_swap_rows(shz_xmtrx_state_(), index1, index2);
}

SHZ_FORCE_INLINE void shz_xmtrx_swap_cols_sw(unsigned int index1, unsigned int index2) SHZ_NOEXCEPT {
    shz_mat4x4_swap_cols(shz_xmtrx_state_(), index1, index2);
}

/* ========== Loading ========== */

SHZ_FORCE_INLINE void shz_xmtrx_load_4x4_sw(const shz_mat4x4_t* matrix) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    const shz_vec4_t* cols = matrix->col;
    xmtrx_state_->col[0] = cols[0];
    xmtrx_state_->col[1] = cols[1];
    xmtrx_state_->col[2] = cols[2];
    xmtrx_state_->col[3] = cols[3];
}

SHZ_FORCE_INLINE void shz_xmtrx_load_quat_sw(const shz_quat_t* q) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    xmtrx_state_->col[0] = shz_vec4_init( q->w,  q->x,  q->y,  q->z);
    xmtrx_state_->col[1] = shz_vec4_init(-q->x,  q->w,  q->z, -q->y);
    xmtrx_state_->col[2] = shz_vec4_init(-q->y, -q->z,  q->w,  q->x);
    xmtrx_state_->col[3] = shz_vec4_init(-q->z,  q->y, -q->x,  q->w);
}

SHZ_FORCE_INLINE void shz_xmtrx_load_wxyz_4x4_sw(const shz_mat4x4_t* matrix) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    const shz_vec4_t* cols = matrix->col;
    xmtrx_state_->col[0] = cols[3];
    xmtrx_state_->col[1] = cols[0];
    xmtrx_state_->col[2] = cols[1];
    xmtrx_state_->col[3] = cols[2];
}

SHZ_FORCE_INLINE void shz_xmtrx_load_aligned4_4x4_sw(const float matrix[16]) SHZ_NOEXCEPT {
    memcpy(shz_xmtrx_state_(), matrix, 16 * sizeof(float));
}

SHZ_FORCE_INLINE void shz_xmtrx_store_aligned4_4x4_sw(float matrix[16]) SHZ_NOEXCEPT {
    memcpy(matrix, shz_xmtrx_state_(), 16 * sizeof(float));
}

SHZ_FORCE_INLINE void shz_xmtrx_load_cols_4x4_sw(const shz_vec4_t* c1,
                                                 const shz_vec4_t* c2,
                                                 const shz_vec4_t* c3,
                                                 const shz_vec4_t* c4) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    xmtrx_state_->col[0] = *c1;
    xmtrx_state_->col[1] = *c2;
    xmtrx_state_->col[2] = *c3;
    xmtrx_state_->col[3] = *c4;
}

SHZ_FORCE_INLINE void shz_xmtrx_load_rows_4x4_sw(const shz_vec4_t* r1,
                                                 const shz_vec4_t* r2,
                                                 const shz_vec4_t* r3,
                                                 const shz_vec4_t* r4) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    xmtrx_state_->col[0] = shz_vec4_init(r1->x, r2->x, r3->x, r4->x);
    xmtrx_state_->col[1] = shz_vec4_init(r1->y, r2->y, r3->y, r4->y);
    xmtrx_state_->col[2] = shz_vec4_init(r1->z, r2->z, r3->z, r4->z);
    xmtrx_state_->col[3] = shz_vec4_init(r1->w, r2->w, r3->w, r4->w);
}

SHZ_FORCE_INLINE void shz_xmtrx_load_transpose_4x4_sw(const shz_mat4x4_t* matrix) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    const shz_vec4_t* c = matrix->col;
    xmtrx_state_->col[0] = shz_vec4_init(c[0].x, c[1].x, c[2].x, c[3].x);
    xmtrx_state_->col[1] = shz_vec4_init(c[0].y, c[1].y, c[2].y, c[3].y);
    xmtrx_state_->col[2] = shz_vec4_init(c[0].z, c[1].z, c[2].z, c[3].z);
    xmtrx_state_->col[3] = shz_vec4_init(c[0].w, c[1].w, c[2].w, c[3].w);
}

SHZ_FORCE_INLINE void shz_xmtrx_load_transpose_unaligned_4x4_sw(const float matrix[16]) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    xmtrx_state_->col[0] = shz_vec4_init(matrix[0], matrix[4], matrix[ 8], matrix[12]);
    xmtrx_state_->col[1] = shz_vec4_init(matrix[1], matrix[5], matrix[ 9], matrix[13]);
    xmtrx_state_->col[2] = shz_vec4_init(matrix[2], matrix[6], matrix[10], matrix[14]);
    xmtrx_state_->col[3] = shz_vec4_init(matrix[3], matrix[7], matrix[11], matrix[15]);
}

SHZ_FORCE_INLINE void shz_xmtrx_load_3x4_sw(const shz_mat3x4_t* mat) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    const shz_vec3_t* c = mat->col;
    xmtrx_state_->col[0] = shz_vec4_init(c[0].x, c[0].y, c[0].z, 0.0f);
    xmtrx_state_->col[1] = shz_vec4_init(c[1].x, c[1].y, c[1].z, 0.0f);
    xmtrx_state_->col[2] = shz_vec4_init(c[2].x, c[2].y, c[2].z, 0.0f);
    xmtrx_state_->col[3] = shz_vec4_init(c[3].x, c[3].y, c[3].z, 1.0f);
}

SHZ_FORCE_INLINE void shz_xmtrx_load_transpose_3x4_sw(const shz_mat3x4_t* matrix) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    const float* m = matrix->elem;
    xmtrx_state_->col[0] = shz_vec4_init(m[0], m[4], m[ 8], 0.0f);
    xmtrx_state_->col[1] = shz_vec4_init(m[1], m[5], m[ 9], 0.0f);
    xmtrx_state_->col[2] = shz_vec4_init(m[2], m[6], m[10], 0.0f);
    xmtrx_state_->col[3] = shz_vec4_init(m[3], m[7], m[11], 1.0f);
}

SHZ_FORCE_INLINE void shz_xmtrx_load_cols_4x3_sw(const shz_vec4_t* c1,
                                                 const shz_vec4_t* c2,
                                                 const shz_vec4_t* c3) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    xmtrx_state_->col[0] = *c1;
    xmtrx_state_->col[1] = *c2;
    xmtrx_state_->col[2] = *c3;
    xmtrx_state_->col[3] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
}

SHZ_FORCE_INLINE void shz_xmtrx_load_rows_3x4_sw(const shz_vec4_t* r1,
                                                 const shz_vec4_t* r2,
                                                 const shz_vec4_t* r3) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    xmtrx_state_->col[0] = shz_vec4_init(r1->x, r2->x, r3->x, 0.0f);
    xmtrx_state_->col[1] = shz_vec4_init(r1->y, r2->y, r3->y, 0.0f);
    xmtrx_state_->col[2] = shz_vec4_init(r1->z, r2->z, r3->z, 0.0f);
    xmtrx_state_->col[3] = shz_vec4_init(r1->w, r2->w, r3->w, 1.0f);
}

SHZ_FORCE_INLINE void shz_xmtrx_load_cols_3x4_sw(const shz_vec3_t* c1,
                                                 const shz_vec3_t* c2,
                                                 const shz_vec3_t* c3,
                                                 const shz_vec3_t* c4) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    xmtrx_state_->col[0] = shz_vec3_vec4(*c1, 0.0f);
    xmtrx_state_->col[1] = shz_vec3_vec4(*c2, 0.0f);
    xmtrx_state_->col[2] = shz_vec3_vec4(*c3, 0.0f);
    xmtrx_state_->col[3] = shz_vec3_vec4(*c4, 1.0f);
}

SHZ_FORCE_INLINE void shz_xmtrx_load_3x3_sw(const shz_mat3x3_t* matrix) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    const shz_vec3_t* c = matrix->col;
    xmtrx_state_->col[0] = shz_vec4_init(c[0].x, c[0].y, c[0].z, 0.0f);
    xmtrx_state_->col[1] = shz_vec4_init(c[1].x, c[1].y, c[1].z, 0.0f);
    xmtrx_state_->col[2] = shz_vec4_init(c[2].x, c[2].y, c[2].z, 0.0f);
    xmtrx_state_->col[3] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
}

SHZ_FORCE_INLINE void shz_xmtrx_load_transpose_3x3_sw(const shz_mat3x3_t* mat) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    shz_alias_float_t* matrix = (shz_alias_float_t*)mat;
    xmtrx_state_->col[0] = shz_vec4_init(matrix[0], matrix[3], matrix[6], 0.0f);
    xmtrx_state_->col[1] = shz_vec4_init(matrix[1], matrix[4], matrix[7], 0.0f);
    xmtrx_state_->col[2] = shz_vec4_init(matrix[2], matrix[5], matrix[8], 0.0f);
    xmtrx_state_->col[3] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
}

SHZ_FORCE_INLINE void shz_xmtrx_load_2x2_sw(const shz_mat2x2_t* matrix) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    const shz_vec2_t* c = matrix->col;
    xmtrx_state_->col[0] = shz_vec4_init(c[0].x, c[0].y, 0.0f, 0.0f);
    xmtrx_state_->col[1] = shz_vec4_init(c[1].x, c[1].y, 0.0f, 0.0f);
    xmtrx_state_->col[2] = shz_vec4_init(0.0f, 0.0f, 1.0f, 0.0f);
    xmtrx_state_->col[3] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
}

/* ========== Storing ========== */

SHZ_FORCE_INLINE void shz_xmtrx_store_4x4_sw(shz_mat4x4_t* matrix) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    shz_vec4_t* cols = matrix->col;
    cols[0] = xmtrx_state_->col[0];
    cols[1] = xmtrx_state_->col[1];
    cols[2] = xmtrx_state_->col[2];
    cols[3] = xmtrx_state_->col[3];
}

SHZ_FORCE_INLINE void shz_xmtrx_store_aligned32_4x4_sw(shz_mat4x4_t* matrix) SHZ_NOEXCEPT {
    shz_xmtrx_store_4x4_sw(matrix);
}

SHZ_FORCE_INLINE void shz_xmtrx_store_unaligned_4x4_sw(float matrix[16]) SHZ_NOEXCEPT {
    memcpy(matrix, shz_xmtrx_state_(), 16 * sizeof(float));
}

SHZ_FORCE_INLINE void shz_xmtrx_store_transpose_4x4_sw(shz_mat4x4_t* matrix) SHZ_NOEXCEPT {
    shz_vec4_t* d = matrix->col;
    const shz_vec4_t* s = shz_xmtrx_state_()->col;
    d[0] = shz_vec4_init(s[0].x, s[1].x, s[2].x, s[3].x);
    d[1] = shz_vec4_init(s[0].y, s[1].y, s[2].y, s[3].y);
    d[2] = shz_vec4_init(s[0].z, s[1].z, s[2].z, s[3].z);
    d[3] = shz_vec4_init(s[0].w, s[1].w, s[2].w, s[3].w);
}

SHZ_FORCE_INLINE void shz_xmtrx_store_transpose_unaligned_4x4_sw(float matrix[16]) SHZ_NOEXCEPT {
    const shz_vec4_t* s = shz_xmtrx_state_()->col;
    matrix[ 0] = s[0].x; matrix[ 1] = s[1].x; matrix[ 2] = s[2].x; matrix[ 3] = s[3].x;
    matrix[ 4] = s[0].y; matrix[ 5] = s[1].y; matrix[ 6] = s[2].y; matrix[ 7] = s[3].y;
    matrix[ 8] = s[0].z; matrix[ 9] = s[1].z; matrix[10] = s[2].z; matrix[11] = s[3].z;
    matrix[12] = s[0].w; matrix[13] = s[1].w; matrix[14] = s[2].w; matrix[15] = s[3].w;
}

SHZ_FORCE_INLINE void shz_xmtrx_store_3x4_sw(shz_mat3x4_t* mat) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    shz_vec3_t* d = mat->col;
    d[0] = xmtrx_state_->col[0].xyz;
    d[1] = xmtrx_state_->col[1].xyz;
    d[2] = xmtrx_state_->col[2].xyz;
    d[3] = xmtrx_state_->col[3].xyz;
}

SHZ_FORCE_INLINE void shz_xmtrx_store_transpose_3x4_sw(shz_mat3x4_t* matrix) SHZ_NOEXCEPT {
    float* d = matrix->elem;
    const shz_vec4_t* s = shz_xmtrx_state_()->col;
    d[0] = s[0].x; d[1] = s[1].x; d[ 2] = s[2].x; d[ 3] = s[3].x;
    d[4] = s[0].y; d[5] = s[1].y; d[ 6] = s[2].y; d[ 7] = s[3].y;
    d[8] = s[0].z; d[9] = s[1].z; d[10] = s[2].z; d[11] = s[3].z;
}

SHZ_FORCE_INLINE void shz_xmtrx_store_3x3_sw(shz_mat3x3_t* matrix) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    shz_vec3_t* d = matrix->col;
    d[0] = xmtrx_state_->col[0].xyz;
    d[1] = xmtrx_state_->col[1].xyz;
    d[2] = xmtrx_state_->col[2].xyz;
}

SHZ_FORCE_INLINE void shz_xmtrx_store_transpose_3x3_sw(shz_mat3x3_t* matrix) SHZ_NOEXCEPT {
    shz_vec3_t* d = matrix->col;
    const shz_vec4_t* s = shz_xmtrx_state_()->col;
    d[0] = shz_vec3_init(s[0].x, s[1].x, s[2].x);
    d[1] = shz_vec3_init(s[0].y, s[1].y, s[2].y);
    d[2] = shz_vec3_init(s[0].z, s[1].z, s[2].z);
}

SHZ_FORCE_INLINE void shz_xmtrx_store_2x2_sw(shz_mat2x2_t* matrix) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    shz_vec2_t* d = matrix->col;
    d[0] = xmtrx_state_->col[0].xy;
    d[1] = xmtrx_state_->col[1].xy;
}

/* ========== Initialization ========== */

SHZ_FORCE_INLINE void shz_xmtrx_init_identity_sw(void) SHZ_NOEXCEPT {
    shz_mat4x4_init_identity(shz_xmtrx_state_());
}

SHZ_FORCE_INLINE void shz_xmtrx_init_identity_safe_sw(void) SHZ_NOEXCEPT {
    shz_xmtrx_init_identity_sw();
}

SHZ_FORCE_INLINE void shz_xmtrx_init_zero_sw(void) SHZ_NOEXCEPT {
    shz_mat4x4_init_zero(shz_xmtrx_state_());
}

SHZ_FORCE_INLINE void shz_xmtrx_init_one_sw(void) SHZ_NOEXCEPT {
    shz_mat4x4_init_one(shz_xmtrx_state_());
}

SHZ_FORCE_INLINE void shz_xmtrx_init_fill_sw(float value) SHZ_NOEXCEPT {
    shz_mat4x4_init_fill(shz_xmtrx_state_(), value);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_diagonal_sw(float x, float y, float z, float w) SHZ_NOEXCEPT {
    shz_mat4x4_init_diagonal(shz_xmtrx_state_(), x, y, z, w);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_upper_triangular_sw(float col1, shz_vec2_t col2, shz_vec3_t col3, shz_vec4_t col4) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    xmtrx_state_->col[0] = shz_vec4_init(col1,  0.0f,  0.0f,  0.0f);
    xmtrx_state_->col[1] = shz_vec4_init(col2.x, col2.y, 0.0f, 0.0f);
    xmtrx_state_->col[2] = shz_vec4_init(col3.x, col3.y, col3.z, 0.0f);
    xmtrx_state_->col[3] = col4;
}

SHZ_FORCE_INLINE void shz_xmtrx_init_lower_triangular_sw(shz_vec4_t col1, shz_vec3_t col2, shz_vec2_t col3, float col4) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    xmtrx_state_->col[0] = col1;
    xmtrx_state_->col[1] = shz_vec4_init(0.0f, col2.x, col2.y, col2.z);
    xmtrx_state_->col[2] = shz_vec4_init(0.0f, 0.0f, col3.x, col3.y);
    xmtrx_state_->col[3] = shz_vec4_init(0.0f, 0.0f, 0.0f, col4);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_scale_sw(float x, float y, float z) SHZ_NOEXCEPT {
    shz_xmtrx_init_diagonal_sw(x, y, z, 1.0f);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_translation_sw(float x, float y, float z) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    xmtrx_state_->col[0] = shz_vec4_init(1.0f, 0.0f, 0.0f, 0.0f);
    xmtrx_state_->col[1] = shz_vec4_init(0.0f, 1.0f, 0.0f, 0.0f);
    xmtrx_state_->col[2] = shz_vec4_init(0.0f, 0.0f, 1.0f, 0.0f);
    xmtrx_state_->col[3] = shz_vec4_init(x,    y,    z,    1.0f);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_x_sw(float x) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    const float s = shz_sinf(x);
    const float c = shz_cosf(x);
    xmtrx_state_->col[0] = shz_vec4_init(1.0f, 0.0f, 0.0f, 0.0f);
    xmtrx_state_->col[1] = shz_vec4_init(0.0f, c,    s,    0.0f);
    xmtrx_state_->col[2] = shz_vec4_init(0.0f, -s,   c,    0.0f);
    xmtrx_state_->col[3] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_y_sw(float y) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    const float s = shz_sinf(y);
    const float c = shz_cosf(y);
    xmtrx_state_->col[0] = shz_vec4_init(c,    0.0f, -s,   0.0f);
    xmtrx_state_->col[1] = shz_vec4_init(0.0f, 1.0f, 0.0f, 0.0f);
    xmtrx_state_->col[2] = shz_vec4_init(s,    0.0f, c,    0.0f);
    xmtrx_state_->col[3] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_z_sw(float z) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    const float s = shz_sinf(z);
    const float c = shz_cosf(z);
    xmtrx_state_->col[0] = shz_vec4_init(c,    s,    0.0f, 0.0f);
    xmtrx_state_->col[1] = shz_vec4_init(-s,   c,    0.0f, 0.0f);
    xmtrx_state_->col[2] = shz_vec4_init(0.0f, 0.0f, 1.0f, 0.0f);
    xmtrx_state_->col[3] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_x_u16_sw(uint16_t x) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    const shz_sincos_t sc = shz_sincosu16(x);
    const float s = sc.sin;
    const float c = sc.cos;
    xmtrx_state_->col[0] = shz_vec4_init(1.0f, 0.0f, 0.0f, 0.0f);
    xmtrx_state_->col[1] = shz_vec4_init(0.0f, c,    s,    0.0f);
    xmtrx_state_->col[2] = shz_vec4_init(0.0f, -s,   c,    0.0f);
    xmtrx_state_->col[3] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_x_yz_sw(float y, float z) SHZ_NOEXCEPT {
    shz_mat4x4_init_rotation_x_yz(shz_xmtrx_state_(), y, z);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_y_u16_sw(uint16_t y) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    const shz_sincos_t sc = shz_sincosu16(y);
    const float s = sc.sin;
    const float c = sc.cos;
    xmtrx_state_->col[0] = shz_vec4_init(c,    0.0f, -s,   0.0f);
    xmtrx_state_->col[1] = shz_vec4_init(0.0f, 1.0f, 0.0f, 0.0f);
    xmtrx_state_->col[2] = shz_vec4_init(s,    0.0f, c,    0.0f);
    xmtrx_state_->col[3] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_y_xz_sw(float x, float z) SHZ_NOEXCEPT {
    shz_mat4x4_init_rotation_y_xz(shz_xmtrx_state_(), x, z);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_z_u16_sw(uint16_t z) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    const shz_sincos_t sc = shz_sincosu16(z);
    const float s = sc.sin;
    const float c = sc.cos;
    xmtrx_state_->col[0] = shz_vec4_init(c,    s,    0.0f, 0.0f);
    xmtrx_state_->col[1] = shz_vec4_init(-s,   c,    0.0f, 0.0f);
    xmtrx_state_->col[2] = shz_vec4_init(0.0f, 0.0f, 1.0f, 0.0f);
    xmtrx_state_->col[3] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_z_xy_sw(float x, float y) SHZ_NOEXCEPT {
    shz_mat4x4_init_rotation_z_xy(shz_xmtrx_state_(), x, y);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_sw(float angle, float xAxis, float yAxis, float zAxis) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    float len2 = xAxis * xAxis + yAxis * yAxis + zAxis * zAxis;
    float inv_len = shz_inv_sqrtf(len2);
    xAxis *= inv_len;
    yAxis *= inv_len;
    zAxis *= inv_len;

    const float s = shz_sinf(angle);
    const float c = shz_cosf(angle);
    const float t = 1.0f - c;

    const float xs = xAxis * s, ys = yAxis * s, zs = zAxis * s;
    const float xyt = xAxis * yAxis * t;
    const float xzt = xAxis * zAxis * t;
    const float yzt = yAxis * zAxis * t;

    xmtrx_state_->col[0] = shz_vec4_init(xAxis * xAxis * t + c,  xyt + zs,  xzt - ys,  0.0f);
    xmtrx_state_->col[1] = shz_vec4_init(xyt - zs,  yAxis * yAxis * t + c,  yzt + xs,  0.0f);
    xmtrx_state_->col[2] = shz_vec4_init(xzt + ys,  yzt - xs,  zAxis * zAxis * t + c,  0.0f);
    xmtrx_state_->col[3] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_dir_sw(float angle, float x, float y, float z) SHZ_NOEXCEPT {
    shz_xmtrx_init_rotation_sw(angle, x, y, z);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_symmetric_skew_sw(float x, float y, float z) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    xmtrx_state_->col[0] = shz_vec4_init(0.0f, -z,    y,   0.0f);
    xmtrx_state_->col[1] = shz_vec4_init(z,    0.0f, -x,   0.0f);
    xmtrx_state_->col[2] = shz_vec4_init(-y,   x,    0.0f, 0.0f);
    xmtrx_state_->col[3] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_outer_product_sw(shz_vec4_t a, shz_vec4_t b) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    xmtrx_state_->col[0] = shz_vec4_init(a.x * b.x, a.y * b.x, a.z * b.x, a.w * b.x);
    xmtrx_state_->col[1] = shz_vec4_init(a.x * b.y, a.y * b.y, a.z * b.y, a.w * b.y);
    xmtrx_state_->col[2] = shz_vec4_init(a.x * b.z, a.y * b.z, a.z * b.z, a.w * b.z);
    xmtrx_state_->col[3] = shz_vec4_init(a.x * b.w, a.y * b.w, a.z * b.w, a.w * b.w);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_permutation_wxyz_sw(void) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    xmtrx_state_->col[0] = shz_vec4_init(0.0f, 1.0f, 0.0f, 0.0f);
    xmtrx_state_->col[1] = shz_vec4_init(0.0f, 0.0f, 1.0f, 0.0f);
    xmtrx_state_->col[2] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
    xmtrx_state_->col[3] = shz_vec4_init(1.0f, 0.0f, 0.0f, 0.0f);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_permutation_yzwx_sw(void) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    xmtrx_state_->col[0] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
    xmtrx_state_->col[1] = shz_vec4_init(1.0f, 0.0f, 0.0f, 0.0f);
    xmtrx_state_->col[2] = shz_vec4_init(0.0f, 1.0f, 0.0f, 0.0f);
    xmtrx_state_->col[3] = shz_vec4_init(0.0f, 0.0f, 1.0f, 0.0f);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_permutation_wzyx_sw(void) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    xmtrx_state_->col[0] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
    xmtrx_state_->col[1] = shz_vec4_init(0.0f, 0.0f, 1.0f, 0.0f);
    xmtrx_state_->col[2] = shz_vec4_init(0.0f, 1.0f, 0.0f, 0.0f);
    xmtrx_state_->col[3] = shz_vec4_init(1.0f, 0.0f, 0.0f, 0.0f);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_screen_sw(float width, float height) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    const float hw = width * 0.5f;
    const float hh = height * 0.5f;
    xmtrx_state_->col[0] = shz_vec4_init(hw,   0.0f, 0.0f, 0.0f);
    xmtrx_state_->col[1] = shz_vec4_init(0.0f, -hh,  0.0f, 0.0f);
    xmtrx_state_->col[2] = shz_vec4_init(0.0f, 0.0f, 1.0f, 0.0f);
    xmtrx_state_->col[3] = shz_vec4_init(hw,   hh,   0.0f, 1.0f);
}

/* ========== Apply Operations ========== */

SHZ_FORCE_INLINE void shz_xmtrx_apply_4x4_sw(const shz_mat4x4_t* matrix) SHZ_NOEXCEPT {
    shz_xmtrx_mul4x4_cols_(matrix->col);
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_aligned4_4x4_sw(const float matrix[16]) SHZ_NOEXCEPT {
    shz_xmtrx_mul4x4_colsf_(matrix);
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_transpose_4x4_sw(const shz_mat4x4_t* matrix) SHZ_NOEXCEPT {
    const shz_vec4_t* c = matrix->col;
    shz_vec4_t transposed[4];
    transposed[0] = shz_vec4_init(c[0].x, c[1].x, c[2].x, c[3].x);
    transposed[1] = shz_vec4_init(c[0].y, c[1].y, c[2].y, c[3].y);
    transposed[2] = shz_vec4_init(c[0].z, c[1].z, c[2].z, c[3].z);
    transposed[3] = shz_vec4_init(c[0].w, c[1].w, c[2].w, c[3].w);
    shz_xmtrx_mul4x4_cols_(transposed);
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_transpose_unaligned_4x4_sw(const float matrix[16]) SHZ_NOEXCEPT {
    shz_vec4_t transposed[4];
    transposed[0] = shz_vec4_init(matrix[0], matrix[4], matrix[ 8], matrix[12]);
    transposed[1] = shz_vec4_init(matrix[1], matrix[5], matrix[ 9], matrix[13]);
    transposed[2] = shz_vec4_init(matrix[2], matrix[6], matrix[10], matrix[14]);
    transposed[3] = shz_vec4_init(matrix[3], matrix[7], matrix[11], matrix[15]);
    shz_xmtrx_mul4x4_cols_(transposed);
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_reverse_4x4_sw(const shz_mat4x4_t* matrix) SHZ_NOEXCEPT {
    shz_xmtrx_rmul4x4_cols_(matrix->col);
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_reverse_aligned4_4x4_sw(const float matrix[16]) SHZ_NOEXCEPT {
    shz_xmtrx_rmul4x4_colsf_(matrix);
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_reverse_transpose_4x4_sw(const shz_mat4x4_t* matrix) SHZ_NOEXCEPT {
    const shz_vec4_t* c = matrix->col;
    shz_vec4_t transposed[4];
    transposed[0] = shz_vec4_init(c[0].x, c[1].x, c[2].x, c[3].x);
    transposed[1] = shz_vec4_init(c[0].y, c[1].y, c[2].y, c[3].y);
    transposed[2] = shz_vec4_init(c[0].z, c[1].z, c[2].z, c[3].z);
    transposed[3] = shz_vec4_init(c[0].w, c[1].w, c[2].w, c[3].w);
    shz_xmtrx_rmul4x4_cols_(transposed);
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_reverse_transpose_aligned4_4x4_sw(const float matrix[16]) SHZ_NOEXCEPT {
    shz_vec4_t transposed[4];
    transposed[0] = shz_vec4_init(matrix[0], matrix[4], matrix[ 8], matrix[12]);
    transposed[1] = shz_vec4_init(matrix[1], matrix[5], matrix[ 9], matrix[13]);
    transposed[2] = shz_vec4_init(matrix[2], matrix[6], matrix[10], matrix[14]);
    transposed[3] = shz_vec4_init(matrix[3], matrix[7], matrix[11], matrix[15]);
    shz_xmtrx_rmul4x4_cols_(transposed);
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_3x4_sw(const shz_mat3x4_t* mat) SHZ_NOEXCEPT {
    const shz_vec3_t* c = mat->col;
    shz_vec4_t m[4];
    m[0] = shz_vec4_init(c[0].x, c[0].y, c[0].z, 0.0f);
    m[1] = shz_vec4_init(c[1].x, c[1].y, c[1].z, 0.0f);
    m[2] = shz_vec4_init(c[2].x, c[2].y, c[2].z, 0.0f);
    m[3] = shz_vec4_init(c[3].x, c[3].y, c[3].z, 1.0f);
    shz_xmtrx_mul4x4_cols_(m);
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_transpose_3x4_sw(const shz_mat3x4_t* mat) SHZ_NOEXCEPT {
    const float* m = mat->elem;
    shz_vec4_t t[4];
    t[0] = shz_vec4_init(m[0], m[4], m[ 8], 0.0f);
    t[1] = shz_vec4_init(m[1], m[5], m[ 9], 0.0f);
    t[2] = shz_vec4_init(m[2], m[6], m[10], 0.0f);
    t[3] = shz_vec4_init(m[3], m[7], m[11], 1.0f);
    shz_xmtrx_mul4x4_cols_(t);
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_reverse_3x4_sw(const shz_mat3x4_t* mat) SHZ_NOEXCEPT {
    const shz_vec3_t* c = mat->col;
    shz_vec4_t m[4];
    m[0] = shz_vec4_init(c[0].x, c[0].y, c[0].z, 0.0f);
    m[1] = shz_vec4_init(c[1].x, c[1].y, c[1].z, 0.0f);
    m[2] = shz_vec4_init(c[2].x, c[2].y, c[2].z, 0.0f);
    m[3] = shz_vec4_init(c[3].x, c[3].y, c[3].z, 1.0f);
    shz_xmtrx_rmul4x4_cols_(m);
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_reverse_transpose_3x4_sw(const shz_mat3x4_t* mat) SHZ_NOEXCEPT {
    const float* m = mat->elem;
    shz_vec4_t t[4];
    t[0] = shz_vec4_init(m[0], m[4], m[ 8], 0.0f);
    t[1] = shz_vec4_init(m[1], m[5], m[ 9], 0.0f);
    t[2] = shz_vec4_init(m[2], m[6], m[10], 0.0f);
    t[3] = shz_vec4_init(m[3], m[7], m[11], 1.0f);
    shz_xmtrx_rmul4x4_cols_(t);
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_3x3_sw(const shz_mat3x3_t* matrix) SHZ_NOEXCEPT {
    const shz_vec3_t* c = matrix->col;
    shz_vec4_t m[4];
    m[0] = shz_vec4_init(c[0].x, c[0].y, c[0].z, 0.0f);
    m[1] = shz_vec4_init(c[1].x, c[1].y, c[1].z, 0.0f);
    m[2] = shz_vec4_init(c[2].x, c[2].y, c[2].z, 0.0f);
    m[3] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
    shz_xmtrx_mul4x4_cols_(m);
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_transpose_3x3_sw(const shz_mat3x3_t* matrix) SHZ_NOEXCEPT {
    const shz_vec3_t* c = matrix->col;
    shz_vec4_t m[4];
    m[0] = shz_vec4_init(c[0].x, c[1].x, c[2].x, 0.0f);
    m[1] = shz_vec4_init(c[0].y, c[1].y, c[2].y, 0.0f);
    m[2] = shz_vec4_init(c[0].z, c[1].z, c[2].z, 0.0f);
    m[3] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
    shz_xmtrx_mul4x4_cols_(m);
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_2x2_sw(const shz_mat2x2_t* matrix) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    const shz_vec2_t* c = matrix->col;
    shz_vec4_t m[4];
    m[0] = shz_vec4_init(c[0].x, c[0].y, 0.0f, 0.0f);
    m[1] = shz_vec4_init(c[1].x, c[1].y, 0.0f, 0.0f);
    m[2] = xmtrx_state_->col[2];
    m[3] = xmtrx_state_->col[3];

    shz_vec4_t r0 = shz_xmtrx_ftrv_(m[0]);
    shz_vec4_t r1 = shz_xmtrx_ftrv_(m[1]);
    xmtrx_state_->col[0] = r0;
    xmtrx_state_->col[1] = r1;
}

SHZ_FORCE_INLINE void shz_xmtrx_set_translation_sw(float x, float y, float z) SHZ_NOEXCEPT {
    shz_mat4x4_set_translation(shz_xmtrx_state_(), x, y, z);
}

SHZ_FORCE_INLINE void shz_xmtrx_set_scale_sw(float x, float y, float z) SHZ_NOEXCEPT {
    shz_mat4x4_set_scale(shz_xmtrx_state_(), x, y, z);
}

SHZ_FORCE_INLINE shz_vec3_t shz_xmtrx_get_translation_sw(void) SHZ_NOEXCEPT {
    return shz_mat4x4_get_translation(shz_xmtrx_state_());
}

SHZ_FORCE_INLINE shz_vec3_t shz_xmtrx_get_scale_sw(void) SHZ_NOEXCEPT {
    return shz_mat4x4_get_scale(shz_xmtrx_state_());
}

SHZ_FORCE_INLINE void shz_xmtrx_add_translation_sw(float x, float y, float z) SHZ_NOEXCEPT {
    shz_mat4x4_add_translation(shz_xmtrx_state_(), x, y, z);
}

SHZ_FORCE_INLINE void shz_xmtrx_scale_3x3_sw(float x, float y, float z) SHZ_NOEXCEPT {
    shz_mat4x4_scale_3x3(shz_xmtrx_state_(), x, y, z);
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_quat_sw(shz_quat_t q) SHZ_NOEXCEPT {
    const float xx = q.x * q.x, yy = q.y * q.y, zz = q.z * q.z;
    const float xy = q.x * q.y, xz = q.x * q.z, yz = q.y * q.z;
    const float wx = q.w * q.x, wy = q.w * q.y, wz = q.w * q.z;

    shz_vec4_t rot[4];
    rot[0] = shz_vec4_init(1.0f - 2.0f * (yy + zz), 2.0f * (xy + wz), 2.0f * (xz - wy), 0.0f);
    rot[1] = shz_vec4_init(2.0f * (xy - wz), 1.0f - 2.0f * (xx + zz), 2.0f * (yz + wx), 0.0f);
    rot[2] = shz_vec4_init(2.0f * (xz + wy), 2.0f * (yz - wx), 1.0f - 2.0f * (xx + yy), 0.0f);
    rot[3] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
    shz_xmtrx_mul4x4_cols_(rot);
}

SHZ_FORCE_INLINE void shz_xmtrx_skew_symmetric_sw(float x, float y, float z) SHZ_NOEXCEPT {
    shz_vec4_t m[4];
    m[0] = shz_vec4_init(0.0f, -z,    y,   0.0f);
    m[1] = shz_vec4_init(z,    0.0f, -x,   0.0f);
    m[2] = shz_vec4_init(-y,    x,   0.0f, 0.0f);
    m[3] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
    shz_xmtrx_mul4x4_cols_(m);
}

SHZ_FORCE_INLINE void shz_xmtrx_lookat_sw(shz_vec3_t eye,
                                                shz_vec3_t center,
                                                shz_vec3_t up) SHZ_NOEXCEPT {
    /* f = normalize(eye - center) (camera looks down -z, so f points from target to eye) */
    shz_vec3_t f = shz_vec3_init(eye.x - center.x, eye.y - center.y, eye.z - center.z);
    float flen2 = f.x * f.x + f.y * f.y + f.z * f.z;
    float finv = shz_inv_sqrtf(flen2);
    f.x *= finv; f.y *= finv; f.z *= finv;

    /* s = normalize(cross(up, f)) */
    shz_vec3_t s = shz_vec3_init(
        up.y * f.z - up.z * f.y,
        up.z * f.x - up.x * f.z,
        up.x * f.y - up.y * f.x
    );
    float slen2 = s.x * s.x + s.y * s.y + s.z * s.z;
    float sinv = shz_inv_sqrtf(slen2);
    s.x *= sinv; s.y *= sinv; s.z *= sinv;

    /* u = cross(f, s) */
    shz_vec3_t u = shz_vec3_init(
        f.y * s.z - f.z * s.y,
        f.z * s.x - f.x * s.z,
        f.x * s.y - f.y * s.x
    );

    float tx = -(s.x * eye.x + s.y * eye.y + s.z * eye.z);
    float ty = -(u.x * eye.x + u.y * eye.y + u.z * eye.z);
    float tz = -(f.x * eye.x + f.y * eye.y + f.z * eye.z);

    shz_vec4_t look[4];
    look[0] = shz_vec4_init(s.x, u.x, f.x, 0.0f);
    look[1] = shz_vec4_init(s.y, u.y, f.y, 0.0f);
    look[2] = shz_vec4_init(s.z, u.z, f.z, 0.0f);
    look[3] = shz_vec4_init(tx,  ty,  tz,  1.0f);
    shz_xmtrx_mul4x4_cols_(look);
}

SHZ_FORCE_INLINE void shz_xmtrx_ortho_sw(float left, float right, float bottom, float top, float znear, float zfar) SHZ_NOEXCEPT {
    shz_vec3_t box   = shz_vec3_inv(shz_vec3_init(right - left, top - bottom, zfar - znear));
    shz_vec3_t sc    = shz_vec3_mul(shz_vec3_init(2.0f, 2.0f, -2.0f), box);
    shz_vec3_t trans = shz_vec3_mul(shz_vec3_init(-(right + left), -(top + bottom), -(zfar + znear)), box);

    shz_vec4_t m[4];
    m[0] = shz_vec4_init(sc.x,    0.0f,    0.0f,    0.0f);
    m[1] = shz_vec4_init(0.0f,    sc.y,    0.0f,    0.0f);
    m[2] = shz_vec4_init(0.0f,    0.0f,    sc.z,    0.0f);
    m[3] = shz_vec4_init(trans.x, trans.y, trans.z, 1.0f);
    shz_xmtrx_mul4x4_cols_(m);
}

SHZ_FORCE_INLINE void shz_xmtrx_frustum_sw(float left, float right, float bottom, float top, float znear, float zfar) SHZ_NOEXCEPT {
    const float a = 2.0f * znear / (right - left);
    const float b = 2.0f * znear / (top - bottom);
    const float c = (right + left) / (right - left);
    const float d = (top + bottom) / (top - bottom);
    const float e = -(zfar + znear) / (zfar - znear);
    const float ff = -(2.0f * zfar * znear) / (zfar - znear);

    shz_vec4_t m[4];
    m[0] = shz_vec4_init(a,    0.0f, 0.0f, 0.0f);
    m[1] = shz_vec4_init(0.0f, b,    0.0f, 0.0f);
    m[2] = shz_vec4_init(c,    d,    e,    -1.0f);
    m[3] = shz_vec4_init(0.0f, 0.0f, ff,   0.0f);
    shz_xmtrx_mul4x4_cols_(m);
}

SHZ_FORCE_INLINE void shz_xmtrx_perspective_sw(float fov, float aspect, float znear) SHZ_NOEXCEPT {
    const float half = fov * 0.5f;
    const float c = shz_cosf(half);
    const float s = shz_sinf(half);
    const float cot = c / s;
    const float cot_a = cot / aspect;

    shz_vec4_t m[4];
    m[0] = shz_vec4_init(cot_a, 0.0f, 0.0f,  0.0f);
    m[1] = shz_vec4_init(0.0f,  cot,  0.0f,  0.0f);
    m[2] = shz_vec4_init(0.0f,  0.0f, 0.0f,  -1.0f);
    m[3] = shz_vec4_init(0.0f,  0.0f, znear, 0.0f);
    shz_xmtrx_mul4x4_cols_(m);
}

SHZ_FORCE_INLINE void shz_xmtrx_screen_sw(float width, float height) SHZ_NOEXCEPT {
    const float hw = width * 0.5f;
    const float hh = height * 0.5f;

    shz_vec4_t m[4];
    m[0] = shz_vec4_init(hw,   0.0f, 0.0f, 0.0f);
    m[1] = shz_vec4_init(0.0f, -hh,  0.0f, 0.0f);
    m[2] = shz_vec4_init(0.0f, 0.0f, 1.0f, 0.0f);
    m[3] = shz_vec4_init(hw,   hh,   0.0f, 1.0f);
    shz_xmtrx_mul4x4_cols_(m);
}

SHZ_FORCE_INLINE void shz_xmtrx_permute_wxyz_sw(void) SHZ_NOEXCEPT {
    shz_vec4_t m[4];
    m[0] = shz_vec4_init(0.0f, 1.0f, 0.0f, 0.0f);
    m[1] = shz_vec4_init(0.0f, 0.0f, 1.0f, 0.0f);
    m[2] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
    m[3] = shz_vec4_init(1.0f, 0.0f, 0.0f, 0.0f);
    shz_xmtrx_mul4x4_cols_(m);
}

SHZ_FORCE_INLINE void shz_xmtrx_permute_yzwx_sw(void) SHZ_NOEXCEPT {
    shz_vec4_t m[4];
    m[0] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
    m[1] = shz_vec4_init(1.0f, 0.0f, 0.0f, 0.0f);
    m[2] = shz_vec4_init(0.0f, 1.0f, 0.0f, 0.0f);
    m[3] = shz_vec4_init(0.0f, 0.0f, 1.0f, 0.0f);
    shz_xmtrx_mul4x4_cols_(m);
}

SHZ_FORCE_INLINE void shz_xmtrx_permute_wzyx_sw(void) SHZ_NOEXCEPT {
    shz_vec4_t m[4];
    m[0] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
    m[1] = shz_vec4_init(0.0f, 0.0f, 1.0f, 0.0f);
    m[2] = shz_vec4_init(0.0f, 1.0f, 0.0f, 0.0f);
    m[3] = shz_vec4_init(1.0f, 0.0f, 0.0f, 0.0f);
    shz_xmtrx_mul4x4_cols_(m);
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_self_sw(void) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    shz_vec4_t copy[4];
    copy[0] = xmtrx_state_->col[0];
    copy[1] = xmtrx_state_->col[1];
    copy[2] = xmtrx_state_->col[2];
    copy[3] = xmtrx_state_->col[3];
    shz_xmtrx_mul4x4_cols_(copy);
}

/* ========== GL-style API ========== */

SHZ_FORCE_INLINE void shz_xmtrx_translate_sw(float x, float y, float z) SHZ_NOEXCEPT {
    shz_mat4x4_translate(shz_xmtrx_state_(), x, y, z);
}

SHZ_FORCE_INLINE void shz_xmtrx_scale_sw(float x, float y, float z) SHZ_NOEXCEPT {
    shz_mat4x4_scale(shz_xmtrx_state_(), x, y, z);
}

// XMTRX holds the local rotation. Complete T * R * S before applying the
// parent so a projected translation gets its full homogeneous coordinate.
SHZ_FORCE_INLINE void shz_xmtrx_init_trs_sw_(const shz_vec3_t* pos, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    shz_xmtrx_set_translation_sw(pos->x, pos->y, pos->z);
    shz_xmtrx_scale_sw(scale->x, scale->y, scale->z);
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_x_sw(float radians) SHZ_NOEXCEPT {
    const float s = shz_sinf(radians);
    const float c = shz_cosf(radians);
    shz_vec4_t rot[4];
    rot[0] = shz_vec4_init(1.0f, 0.0f, 0.0f, 0.0f);
    rot[1] = shz_vec4_init(0.0f, c,    s,    0.0f);
    rot[2] = shz_vec4_init(0.0f, -s,   c,    0.0f);
    rot[3] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
    shz_xmtrx_mul4x4_cols_(rot);
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_x_u16_sw(uint16_t radians16) SHZ_NOEXCEPT {
    const shz_sincos_t sc = shz_sincosu16(radians16);
    const float s = sc.sin;
    const float c = sc.cos;
    shz_vec4_t rot[4];
    rot[0] = shz_vec4_init(1.0f, 0.0f, 0.0f, 0.0f);
    rot[1] = shz_vec4_init(0.0f, c,    s,    0.0f);
    rot[2] = shz_vec4_init(0.0f, -s,   c,    0.0f);
    rot[3] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
    shz_xmtrx_mul4x4_cols_(rot);
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_y_sw(float radians) SHZ_NOEXCEPT {
    const float s = shz_sinf(radians);
    const float c = shz_cosf(radians);
    shz_vec4_t rot[4];
    rot[0] = shz_vec4_init(c,    0.0f, -s,   0.0f);
    rot[1] = shz_vec4_init(0.0f, 1.0f, 0.0f, 0.0f);
    rot[2] = shz_vec4_init(s,    0.0f, c,    0.0f);
    rot[3] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
    shz_xmtrx_mul4x4_cols_(rot);
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_y_u16_sw(uint16_t radians16) SHZ_NOEXCEPT {
    const shz_sincos_t sc = shz_sincosu16(radians16);
    const float s = sc.sin;
    const float c = sc.cos;
    shz_vec4_t rot[4];
    rot[0] = shz_vec4_init(c,    0.0f, -s,   0.0f);
    rot[1] = shz_vec4_init(0.0f, 1.0f, 0.0f, 0.0f);
    rot[2] = shz_vec4_init(s,    0.0f, c,    0.0f);
    rot[3] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
    shz_xmtrx_mul4x4_cols_(rot);
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_z_sw(float radians) SHZ_NOEXCEPT {
    const float s = shz_sinf(radians);
    const float c = shz_cosf(radians);
    shz_vec4_t rot[4];
    rot[0] = shz_vec4_init(c,    s,    0.0f, 0.0f);
    rot[1] = shz_vec4_init(-s,   c,    0.0f, 0.0f);
    rot[2] = shz_vec4_init(0.0f, 0.0f, 1.0f, 0.0f);
    rot[3] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
    shz_xmtrx_mul4x4_cols_(rot);
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_z_u16_sw(uint16_t radians16) SHZ_NOEXCEPT {
    const shz_sincos_t sc = shz_sincosu16(radians16);
    const float s = sc.sin;
    const float c = sc.cos;
    shz_vec4_t rot[4];
    rot[0] = shz_vec4_init(c,    s,    0.0f, 0.0f);
    rot[1] = shz_vec4_init(-s,   c,    0.0f, 0.0f);
    rot[2] = shz_vec4_init(0.0f, 0.0f, 1.0f, 0.0f);
    rot[3] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
    shz_xmtrx_mul4x4_cols_(rot);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_xyz_sw(float xAngle, float yAngle, float zAngle) SHZ_NOEXCEPT {
    shz_xmtrx_init_rotation_x_sw(xAngle);
    shz_xmtrx_rotate_y_sw(yAngle);
    shz_xmtrx_rotate_z_sw(zAngle);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_zyx_sw(float zAngle, float yAngle, float xAngle) SHZ_NOEXCEPT {
    shz_xmtrx_init_rotation_z_sw(zAngle);
    shz_xmtrx_rotate_y_sw(yAngle);
    shz_xmtrx_rotate_x_sw(xAngle);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_zxy_sw(float zAngle, float xAngle, float yAngle) SHZ_NOEXCEPT {
    shz_xmtrx_init_rotation_z_sw(zAngle);
    shz_xmtrx_rotate_x_sw(xAngle);
    shz_xmtrx_rotate_y_sw(yAngle);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_yxz_sw(float yAngle, float xAngle, float zAngle) SHZ_NOEXCEPT {
    shz_xmtrx_init_rotation_y_sw(yAngle);
    shz_xmtrx_rotate_x_sw(xAngle);
    shz_xmtrx_rotate_z_sw(zAngle);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_yzx_sw(float yAngle, float zAngle, float xAngle) SHZ_NOEXCEPT {
    shz_xmtrx_init_rotation_y_sw(yAngle);
    shz_xmtrx_rotate_z_sw(zAngle);
    shz_xmtrx_rotate_x_sw(xAngle);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_xyz_u16_sw(uint16_t xAngle, uint16_t yAngle, uint16_t zAngle) SHZ_NOEXCEPT {
    shz_xmtrx_init_rotation_x_u16_sw(xAngle);
    shz_xmtrx_rotate_y_u16_sw(yAngle);
    shz_xmtrx_rotate_z_u16_sw(zAngle);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_zyx_u16_sw(uint16_t zAngle, uint16_t yAngle, uint16_t xAngle) SHZ_NOEXCEPT {
    shz_xmtrx_init_rotation_z_u16_sw(zAngle);
    shz_xmtrx_rotate_y_u16_sw(yAngle);
    shz_xmtrx_rotate_x_u16_sw(xAngle);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_zxy_u16_sw(uint16_t zAngle, uint16_t xAngle, uint16_t yAngle) SHZ_NOEXCEPT {
    shz_xmtrx_init_rotation_z_u16_sw(zAngle);
    shz_xmtrx_rotate_x_u16_sw(xAngle);
    shz_xmtrx_rotate_y_u16_sw(yAngle);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_yxz_u16_sw(uint16_t yAngle, uint16_t xAngle, uint16_t zAngle) SHZ_NOEXCEPT {
    shz_xmtrx_init_rotation_y_u16_sw(yAngle);
    shz_xmtrx_rotate_x_u16_sw(xAngle);
    shz_xmtrx_rotate_z_u16_sw(zAngle);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_rotation_yzx_u16_sw(uint16_t yAngle, uint16_t zAngle, uint16_t xAngle) SHZ_NOEXCEPT {
    shz_xmtrx_init_rotation_y_u16_sw(yAngle);
    shz_xmtrx_rotate_z_u16_sw(zAngle);
    shz_xmtrx_rotate_x_u16_sw(xAngle);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_trs_xyz_sw(const shz_vec3_t* pos, float xAngle, float yAngle, float zAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    shz_xmtrx_init_rotation_xyz_sw(xAngle, yAngle, zAngle);
    shz_xmtrx_init_trs_sw_(pos, scale);
}

SHZ_FORCE_INLINE void shz_xmtrx_trs_xyz_sw(const shz_vec3_t* pos, float xAngle, float yAngle, float zAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    shz_mat4x4_t parent;
    shz_xmtrx_store_4x4_sw(&parent);
    shz_xmtrx_init_trs_xyz_sw(pos, xAngle, yAngle, zAngle, scale);
    shz_xmtrx_apply_reverse_4x4_sw(&parent);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_trs_zyx_sw(const shz_vec3_t* pos, float zAngle, float yAngle, float xAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    shz_xmtrx_init_rotation_zyx_sw(zAngle, yAngle, xAngle);
    shz_xmtrx_init_trs_sw_(pos, scale);
}

SHZ_FORCE_INLINE void shz_xmtrx_trs_zyx_sw(const shz_vec3_t* pos, float zAngle, float yAngle, float xAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    shz_mat4x4_t parent;
    shz_xmtrx_store_4x4_sw(&parent);
    shz_xmtrx_init_trs_zyx_sw(pos, zAngle, yAngle, xAngle, scale);
    shz_xmtrx_apply_reverse_4x4_sw(&parent);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_trs_zxy_sw(const shz_vec3_t* pos, float zAngle, float xAngle, float yAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    shz_xmtrx_init_rotation_zxy_sw(zAngle, xAngle, yAngle);
    shz_xmtrx_init_trs_sw_(pos, scale);
}

SHZ_FORCE_INLINE void shz_xmtrx_trs_zxy_sw(const shz_vec3_t* pos, float zAngle, float xAngle, float yAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    shz_mat4x4_t parent;
    shz_xmtrx_store_4x4_sw(&parent);
    shz_xmtrx_init_trs_zxy_sw(pos, zAngle, xAngle, yAngle, scale);
    shz_xmtrx_apply_reverse_4x4_sw(&parent);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_trs_yxz_sw(const shz_vec3_t* pos, float yAngle, float xAngle, float zAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    shz_xmtrx_init_rotation_yxz_sw(yAngle, xAngle, zAngle);
    shz_xmtrx_init_trs_sw_(pos, scale);
}

SHZ_FORCE_INLINE void shz_xmtrx_trs_yxz_sw(const shz_vec3_t* pos, float yAngle, float xAngle, float zAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    shz_mat4x4_t parent;
    shz_xmtrx_store_4x4_sw(&parent);
    shz_xmtrx_init_trs_yxz_sw(pos, yAngle, xAngle, zAngle, scale);
    shz_xmtrx_apply_reverse_4x4_sw(&parent);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_trs_yzx_sw(const shz_vec3_t* pos, float yAngle, float zAngle, float xAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    shz_xmtrx_init_rotation_yzx_sw(yAngle, zAngle, xAngle);
    shz_xmtrx_init_trs_sw_(pos, scale);
}

SHZ_FORCE_INLINE void shz_xmtrx_trs_yzx_sw(const shz_vec3_t* pos, float yAngle, float zAngle, float xAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    shz_mat4x4_t parent;
    shz_xmtrx_store_4x4_sw(&parent);
    shz_xmtrx_init_trs_yzx_sw(pos, yAngle, zAngle, xAngle, scale);
    shz_xmtrx_apply_reverse_4x4_sw(&parent);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_trs_xyz_u16_sw(const shz_vec3_t* pos, uint16_t xAngle, uint16_t yAngle, uint16_t zAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    shz_xmtrx_init_rotation_xyz_u16_sw(xAngle, yAngle, zAngle);
    shz_xmtrx_init_trs_sw_(pos, scale);
}

SHZ_FORCE_INLINE void shz_xmtrx_trs_xyz_u16_sw(const shz_vec3_t* pos, uint16_t xAngle, uint16_t yAngle, uint16_t zAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    shz_mat4x4_t parent;
    shz_xmtrx_store_4x4_sw(&parent);
    shz_xmtrx_init_trs_xyz_u16_sw(pos, xAngle, yAngle, zAngle, scale);
    shz_xmtrx_apply_reverse_4x4_sw(&parent);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_trs_zyx_u16_sw(const shz_vec3_t* pos, uint16_t zAngle, uint16_t yAngle, uint16_t xAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    shz_xmtrx_init_rotation_zyx_u16_sw(zAngle, yAngle, xAngle);
    shz_xmtrx_init_trs_sw_(pos, scale);
}

SHZ_FORCE_INLINE void shz_xmtrx_trs_zyx_u16_sw(const shz_vec3_t* pos, uint16_t zAngle, uint16_t yAngle, uint16_t xAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    shz_mat4x4_t parent;
    shz_xmtrx_store_4x4_sw(&parent);
    shz_xmtrx_init_trs_zyx_u16_sw(pos, zAngle, yAngle, xAngle, scale);
    shz_xmtrx_apply_reverse_4x4_sw(&parent);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_trs_zxy_u16_sw(const shz_vec3_t* pos, uint16_t zAngle, uint16_t xAngle, uint16_t yAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    shz_xmtrx_init_rotation_zxy_u16_sw(zAngle, xAngle, yAngle);
    shz_xmtrx_init_trs_sw_(pos, scale);
}

SHZ_FORCE_INLINE void shz_xmtrx_trs_zxy_u16_sw(const shz_vec3_t* pos, uint16_t zAngle, uint16_t xAngle, uint16_t yAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    shz_mat4x4_t parent;
    shz_xmtrx_store_4x4_sw(&parent);
    shz_xmtrx_init_trs_zxy_u16_sw(pos, zAngle, xAngle, yAngle, scale);
    shz_xmtrx_apply_reverse_4x4_sw(&parent);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_trs_yxz_u16_sw(const shz_vec3_t* pos, uint16_t yAngle, uint16_t xAngle, uint16_t zAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    shz_xmtrx_init_rotation_yxz_u16_sw(yAngle, xAngle, zAngle);
    shz_xmtrx_init_trs_sw_(pos, scale);
}

SHZ_FORCE_INLINE void shz_xmtrx_trs_yxz_u16_sw(const shz_vec3_t* pos, uint16_t yAngle, uint16_t xAngle, uint16_t zAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    shz_mat4x4_t parent;
    shz_xmtrx_store_4x4_sw(&parent);
    shz_xmtrx_init_trs_yxz_u16_sw(pos, yAngle, xAngle, zAngle, scale);
    shz_xmtrx_apply_reverse_4x4_sw(&parent);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_trs_yzx_u16_sw(const shz_vec3_t* pos, uint16_t yAngle, uint16_t zAngle, uint16_t xAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    shz_xmtrx_init_rotation_yzx_u16_sw(yAngle, zAngle, xAngle);
    shz_xmtrx_init_trs_sw_(pos, scale);
}

SHZ_FORCE_INLINE void shz_xmtrx_trs_yzx_u16_sw(const shz_vec3_t* pos, uint16_t yAngle, uint16_t zAngle, uint16_t xAngle, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    shz_mat4x4_t parent;
    shz_xmtrx_store_4x4_sw(&parent);
    shz_xmtrx_init_trs_yzx_u16_sw(pos, yAngle, zAngle, xAngle, scale);
    shz_xmtrx_apply_reverse_4x4_sw(&parent);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_trs_dir_sw(const shz_vec3_t* pos, float angle, shz_vec3_t dir, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    shz_xmtrx_init_rotation_dir_sw(angle, dir.x, dir.y, dir.z);
    shz_xmtrx_init_trs_sw_(pos, scale);
}

SHZ_FORCE_INLINE void shz_xmtrx_trs_dir_sw(const shz_vec3_t* pos, float angle, shz_vec3_t dir, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    shz_mat4x4_t parent;
    shz_xmtrx_store_4x4_sw(&parent);
    shz_xmtrx_init_trs_dir_sw(pos, angle, dir, scale);
    shz_xmtrx_apply_reverse_4x4_sw(&parent);
}

SHZ_FORCE_INLINE void shz_xmtrx_init_trs_quat_sw(const shz_vec3_t* pos, shz_quat_t q, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    shz_mat4x4_init_rotation_quat(shz_xmtrx_state_(), q);
    shz_xmtrx_init_trs_sw_(pos, scale);
}

SHZ_FORCE_INLINE void shz_xmtrx_trs_quat_sw(const shz_vec3_t* pos, shz_quat_t q, const shz_vec3_t* scale) SHZ_NOEXCEPT {
    shz_mat4x4_t parent;
    shz_xmtrx_store_4x4_sw(&parent);
    shz_xmtrx_init_trs_quat_sw(pos, q, scale);
    shz_xmtrx_apply_reverse_4x4_sw(&parent);
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_x_yz_sw(float y, float z) SHZ_NOEXCEPT {
    const float s = -y;
    const float c = z;
    shz_vec4_t rot[4];
    rot[0] = shz_vec4_init(1.0f, 0.0f, 0.0f, 0.0f);
    rot[1] = shz_vec4_init(0.0f, c,    s,    0.0f);
    rot[2] = shz_vec4_init(0.0f, -s,   c,    0.0f);
    rot[3] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
    shz_xmtrx_mul4x4_cols_(rot);
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_y_xz_sw(float x, float z) SHZ_NOEXCEPT {
    const float s = x;
    const float c = z;
    shz_vec4_t rot[4];
    rot[0] = shz_vec4_init(c,    0.0f, -s,   0.0f);
    rot[1] = shz_vec4_init(0.0f, 1.0f, 0.0f, 0.0f);
    rot[2] = shz_vec4_init(s,    0.0f, c,    0.0f);
    rot[3] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
    shz_xmtrx_mul4x4_cols_(rot);
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_z_xy_sw(float x, float y) SHZ_NOEXCEPT {
    const float s = y;
    const float c = x;
    shz_vec4_t rot[4];
    rot[0] = shz_vec4_init(c,    s,    0.0f, 0.0f);
    rot[1] = shz_vec4_init(-s,   c,    0.0f, 0.0f);
    rot[2] = shz_vec4_init(0.0f, 0.0f, 1.0f, 0.0f);
    rot[3] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
    shz_xmtrx_mul4x4_cols_(rot);
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_dir_sw_(shz_sincos_t sc, float x, float y, float z) SHZ_NOEXCEPT {
    const float s = sc.sin;
    const float c = sc.cos;
    const float t = 1.0f - c;

    const float xs = x * s, ys = y * s, zs = z * s;
    const float xyt = x * y * t;
    const float xzt = x * z * t;
    const float yzt = y * z * t;

    shz_vec4_t rot[4];
    rot[0] = shz_vec4_init(x * x * t + c,  xyt + zs,  xzt - ys,  0.0f);
    rot[1] = shz_vec4_init(xyt - zs,  y * y * t + c,  yzt + xs,  0.0f);
    rot[2] = shz_vec4_init(xzt + ys,  yzt - xs,  z * z * t + c,  0.0f);
    rot[3] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
    shz_xmtrx_mul4x4_cols_(rot);
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_dir_sw(float angle, float x, float y, float z) SHZ_NOEXCEPT {
    shz_xmtrx_rotate_dir_sw_(shz_sincosf(angle), x, y, z);
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_dir_u16_sw(uint16_t radians16, float x, float y, float z) SHZ_NOEXCEPT {
    shz_xmtrx_rotate_dir_sw_(shz_sincosu16(radians16), x, y, z);
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_sw(float angle, float x, float y, float z) SHZ_NOEXCEPT {
    float len2 = x * x + y * y + z * z;
    float inv_len = shz_inv_sqrtf(len2);

    shz_xmtrx_rotate_dir_sw(angle, x * inv_len, y * inv_len, z * inv_len);
}

SHZ_FORCE_INLINE void shz_xmtrx_rotate_u16_sw(uint16_t radians16, float x, float y, float z) SHZ_NOEXCEPT {
    float len2 = x * x + y * y + z * z;
    float inv_len = shz_inv_sqrtf(len2);

    shz_xmtrx_rotate_dir_u16_sw(radians16, x * inv_len, y * inv_len, z * inv_len);
}

/* ========== Reverse GL-style API ========== */

SHZ_FORCE_INLINE void shz_xmtrx_translate_reverse_sw(float x, float y, float z) SHZ_NOEXCEPT {
    shz_vec4_t t[4];
    t[0] = shz_vec4_init(1.0f, 0.0f, 0.0f, 0.0f);
    t[1] = shz_vec4_init(0.0f, 1.0f, 0.0f, 0.0f);
    t[2] = shz_vec4_init(0.0f, 0.0f, 1.0f, 0.0f);
    t[3] = shz_vec4_init(x,    y,    z,    1.0f);
    shz_xmtrx_rmul4x4_cols_(t);
}

SHZ_FORCE_INLINE void shz_xmtrx_scale_reverse_sw(float x, float y, float z) SHZ_NOEXCEPT {
    shz_vec4_t s[4];
    s[0] = shz_vec4_init(x,    0.0f, 0.0f, 0.0f);
    s[1] = shz_vec4_init(0.0f, y,    0.0f, 0.0f);
    s[2] = shz_vec4_init(0.0f, 0.0f, z,    0.0f);
    s[3] = shz_vec4_init(0.0f, 0.0f, 0.0f, 1.0f);
    shz_xmtrx_rmul4x4_cols_(s);
}

/* ========== Compound Operations ========== */

SHZ_FORCE_INLINE void shz_xmtrx_load_apply_4x4_sw(const shz_mat4x4_t* matrix1,
                                                  const shz_mat4x4_t* matrix2) SHZ_NOEXCEPT {
    shz_xmtrx_load_4x4_sw(matrix1);
    shz_xmtrx_apply_4x4_sw(matrix2);
}

SHZ_FORCE_INLINE void shz_xmtrx_load_apply_unaligned_4x4_sw(const float matrix1[16],
                                                            const float matrix2[16]) SHZ_NOEXCEPT {
    shz_xmtrx_load_unaligned_4x4(matrix1);
    shz_xmtrx_apply_unaligned_4x4(matrix2);
}

SHZ_FORCE_INLINE void shz_xmtrx_load_add_4x4_sw(const shz_mat4x4_t* matrix1,
                                                const shz_mat4x4_t* matrix2) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    for(int i = 0; i < 16; ++i)
        xmtrx_state_->elem[i] = matrix1->elem[i] + matrix2->elem[i];
}

SHZ_FORCE_INLINE void shz_xmtrx_load_apply_3x4_sw(const shz_mat3x4_t* matrix1,
                                                  const shz_mat3x4_t* matrix2) SHZ_NOEXCEPT {
    shz_xmtrx_load_3x4_sw(matrix1);
    shz_xmtrx_apply_3x4_sw(matrix2);
}

SHZ_INLINE void shz_xmtrx_apply_store_4x4_sw(shz_mat4x4_t* out,
                                             const shz_mat4x4_t* in) SHZ_NOEXCEPT {
    out->col[0] = shz_xmtrx_ftrv_(in->col[0]);
    out->col[1] = shz_xmtrx_ftrv_(in->col[1]);
    out->col[2] = shz_xmtrx_ftrv_(in->col[2]);
    out->col[3] = shz_xmtrx_ftrv_(in->col[3]);
}

SHZ_FORCE_INLINE void shz_xmtrx_apply_store_aligned4_4x4_sw(float out[16], const float in[16]) SHZ_NOEXCEPT {
    shz_vec4_t r0 = shz_xmtrx_ftrv_(shz_vec4_init(in[ 0], in[ 1], in[ 2], in[ 3]));
    shz_vec4_t r1 = shz_xmtrx_ftrv_(shz_vec4_init(in[ 4], in[ 5], in[ 6], in[ 7]));
    shz_vec4_t r2 = shz_xmtrx_ftrv_(shz_vec4_init(in[ 8], in[ 9], in[10], in[11]));
    shz_vec4_t r3 = shz_xmtrx_ftrv_(shz_vec4_init(in[12], in[13], in[14], in[15]));

    out[ 0] = r0.x; out[ 1] = r0.y; out[ 2] = r0.z; out[ 3] = r0.w;
    out[ 4] = r1.x; out[ 5] = r1.y; out[ 6] = r1.z; out[ 7] = r1.w;
    out[ 8] = r2.x; out[ 9] = r2.y; out[10] = r2.z; out[11] = r2.w;
    out[12] = r3.x; out[13] = r3.y; out[14] = r3.z; out[15] = r3.w;
}

SHZ_FORCE_INLINE void shz_xmtrx_load_apply_store_unaligned_4x4_sw(float out[16],
                                                                  const float mat1[16],
                                                                  const float mat2[16]) SHZ_NOEXCEPT {
    shz_xmtrx_load_apply_unaligned_4x4_sw(mat1, mat2);
    shz_xmtrx_store_unaligned_4x4_sw(out);
}

/* ========== Miscellaneous ========== */

SHZ_FORCE_INLINE void shz_xmtrx_add_4x4_sw(const shz_mat4x4_t* mat) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    const float* e = mat->elem;
    for(int i = 0; i < 16; ++i)
        xmtrx_state_->elem[i] += e[i];
}

SHZ_FORCE_INLINE void shz_xmtrx_sub_4x4_sw(const shz_mat4x4_t* mat) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    const float* e = mat->elem;
    for(int i = 0; i < 16; ++i)
        xmtrx_state_->elem[i] -= e[i];
}

SHZ_FORCE_INLINE void shz_xmtrx_add_symmetric_skew_sw(float x, float y, float z) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    xmtrx_state_->col[0].y += z;
    xmtrx_state_->col[0].z -= y;
    xmtrx_state_->col[1].x -= z;
    xmtrx_state_->col[1].z += x;
    xmtrx_state_->col[2].x += y;
    xmtrx_state_->col[2].y -= x;
}

SHZ_FORCE_INLINE void shz_xmtrx_add_diagonal_sw(float x, float y, float z, float w) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    xmtrx_state_->col[0].x += x;
    xmtrx_state_->col[1].y += y;
    xmtrx_state_->col[2].z += z;
    xmtrx_state_->col[3].w += w;
}

SHZ_FORCE_INLINE void shz_xmtrx_transpose_sw(void) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    float tmp;
    tmp = xmtrx_state_->col[0].y; xmtrx_state_->col[0].y = xmtrx_state_->col[1].x; xmtrx_state_->col[1].x = tmp;
    tmp = xmtrx_state_->col[0].z; xmtrx_state_->col[0].z = xmtrx_state_->col[2].x; xmtrx_state_->col[2].x = tmp;
    tmp = xmtrx_state_->col[0].w; xmtrx_state_->col[0].w = xmtrx_state_->col[3].x; xmtrx_state_->col[3].x = tmp;
    tmp = xmtrx_state_->col[1].z; xmtrx_state_->col[1].z = xmtrx_state_->col[2].y; xmtrx_state_->col[2].y = tmp;
    tmp = xmtrx_state_->col[1].w; xmtrx_state_->col[1].w = xmtrx_state_->col[3].y; xmtrx_state_->col[3].y = tmp;
    tmp = xmtrx_state_->col[2].w; xmtrx_state_->col[2].w = xmtrx_state_->col[3].z; xmtrx_state_->col[3].z = tmp;
}

SHZ_FORCE_INLINE void shz_xmtrx_negate_sw(void) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    for(int i = 0; i < 16; ++i)
        xmtrx_state_->elem[i] = -xmtrx_state_->elem[i];
}

SHZ_FORCE_INLINE void shz_xmtrx_abs_sw(void) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    for(int i = 0; i < 16; ++i)
        xmtrx_state_->elem[i] = shz_fabsf(xmtrx_state_->elem[i]);
}

SHZ_FORCE_INLINE float shz_xmtrx_trace_2x2_sw(void) SHZ_NOEXCEPT {
    const float* e = shz_xmtrx_state_()->elem;
    return e[0] + e[5];
}

SHZ_FORCE_INLINE float shz_xmtrx_trace_3x3_sw(void) SHZ_NOEXCEPT {
    const float* e = shz_xmtrx_state_()->elem;
    return e[0] + e[5] + e[10];
}

SHZ_FORCE_INLINE float shz_xmtrx_trace_4x4_sw(void) SHZ_NOEXCEPT {
    return shz_mat4x4_trace(shz_xmtrx_state_());
}

SHZ_FORCE_INLINE void shz_xmtrx_invert_rigid_sw(void) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();
    float*        e = xmtrx_state_->elem;
    const float   tx = e[12], ty = e[13], tz = e[14];
    float         tmp;

    e[12] = -((e[0] * tx) + (e[1] * ty) + (e[2]  * tz));
    e[13] = -((e[4] * tx) + (e[5] * ty) + (e[6]  * tz));
    e[14] = -((e[8] * tx) + (e[9] * ty) + (e[10] * tz));

    tmp = e[1]; e[1] = e[4]; e[4] = tmp;
    tmp = e[2]; e[2] = e[8]; e[8] = tmp;
    tmp = e[6]; e[6] = e[9]; e[9] = tmp;

    e[3] = e[7] = e[11] = 0.0f;
    e[15] = 1.0f;
}

void shz_xmtrx_blend_4x4_sw(const shz_mat4x4_t* matrix, float weight) SHZ_NOEXCEPT;
void shz_xmtrx_blend_3x4_sw(const shz_mat3x4_t* matrix, float weight) SHZ_NOEXCEPT;
void shz_xmtrx_blend_4x3_sw(const shz_mat4x3_t* matrix, float weight) SHZ_NOEXCEPT;

/* ========== Transformations ========== */

SHZ_FORCE_INLINE shz_vec4_t shz_xmtrx_transform_vec4_sw(shz_vec4_t vec) SHZ_NOEXCEPT {
    return shz_mat4x4_transform_vec4(shz_xmtrx_state_(), vec);
}

SHZ_INLINE void shz_xmtrx_transform_points3_sw(shz_vec3_t* dst, const shz_vec3_t* src, size_t count) SHZ_NOEXCEPT {
    const shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();

    for(size_t i = 0; i < count; ++i)
        dst[i] = shz_mat4x4_transform_point3(xmtrx_state_, src[i]);
}

/* Each result component is the dot product of vec with a column of XMTRX. */
SHZ_FORCE_INLINE shz_vec4_t shz_xmtrx_transform_vec4_transpose_sw(shz_vec4_t vec) SHZ_NOEXCEPT {
    return shz_mat4x4_transform_vec4_transpose(shz_xmtrx_state_(), vec);
}

/* Multiply by the transpose of the upper-left 3x3 block. */
SHZ_FORCE_INLINE shz_vec3_t shz_xmtrx_transform_vec3_transpose_sw(shz_vec3_t vec) SHZ_NOEXCEPT {
    return shz_mat4x4_transform_vec3_transpose(shz_xmtrx_state_(), vec);
}

SHZ_FORCE_INLINE shz_vec3_t shz_xmtrx_get_rotation_xyz_sw(void) SHZ_NOEXCEPT {
    return shz_mat4x4_get_rotation_xyz(shz_xmtrx_state_());
}

SHZ_FORCE_INLINE shz_vec3_t shz_xmtrx_get_rotation_zyx_sw(void) SHZ_NOEXCEPT {
    return shz_mat4x4_get_rotation_zyx(shz_xmtrx_state_());
}

SHZ_FORCE_INLINE shz_vec3_t shz_xmtrx_get_rotation_zxy_sw(void) SHZ_NOEXCEPT {
    return shz_mat4x4_get_rotation_zxy(shz_xmtrx_state_());
}

SHZ_FORCE_INLINE shz_vec3_t shz_xmtrx_get_rotation_yxz_sw(void) SHZ_NOEXCEPT {
    return shz_mat4x4_get_rotation_yxz(shz_xmtrx_state_());
}

SHZ_FORCE_INLINE shz_vec3_t shz_xmtrx_get_rotation_yzx_sw(void) SHZ_NOEXCEPT {
    return shz_mat4x4_get_rotation_yzx(shz_xmtrx_state_());
}

SHZ_FORCE_INLINE shz_quat_t shz_xmtrx_get_rotation_quat_sw(void) SHZ_NOEXCEPT {
    return shz_mat4x4_get_rotation_quat(shz_xmtrx_state_());
}

SHZ_FORCE_INLINE void shz_xmtrx_get_rotation_sw(float* angle, shz_vec3_t* axis) SHZ_NOEXCEPT {
    shz_mat4x4_get_rotation(shz_xmtrx_state_(), angle, axis);
}

SHZ_FORCE_INLINE float shz_xmtrx_determinant_sw(void) SHZ_NOEXCEPT {
    return shz_mat4x4_determinant(shz_xmtrx_state_());
}

SHZ_INLINE void shz_xmtrx_invert_sw(void) SHZ_NOEXCEPT {
    shz_mat4x4_t* xmtrx = shz_xmtrx_state_();
    shz_mat4x4_t  inv;

    shz_mat4x4_inverse(xmtrx, &inv);
    *xmtrx = inv;
}

//! \endcond

#endif
