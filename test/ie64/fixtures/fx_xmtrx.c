#include <sh4zam/shz_xmtrx.h>
#include <sh4zam/shz_matrix.h>
#include "fx_check.h"

static const volatile shz_mat4x4_t fx_a = { .elem = {
    2.0f, 0.5f, -1.0f, 0.0f,
    0.25f, 3.0f, 0.75f, 0.0f,
    -1.5f, 1.0f, 1.25f, 0.0f,
    7.0f, 8.0f, 9.0f, 1.0f
} };
static const volatile shz_mat4x4_t fx_b = { .elem = {
    1.0f, 2.0f, 0.0f, 0.0f,
    -1.0f, 1.0f, 0.5f, 0.0f,
    2.0f, -2.0f, 3.0f, 0.0f,
    -2.0f, 4.0f, 1.0f, 1.0f
} };

static void fx_mat4_check(const shz_mat4x4_t* got, const shz_mat4x4_t* want, float tol) {
    for(unsigned i = 0; i < 16; ++i)
        CHECK_NEAR(got->elem[i], want->elem[i], tol * fmaxf(1.0f, fabsf(want->elem[i])));
}

static void fx_vec4_check(shz_vec4_t got, shz_vec4_t want, float tol) {
    for(unsigned i = 0; i < 4; ++i)
        CHECK_NEAR(got.e[i], want.e[i], tol);
}

static void fx_check_accessors(void) {
    for(unsigned i = 0; i < 16; ++i)
        shz_xmtrx_write((shz_xmtrx_reg_t)i, (float)(i + 1));
    shz_mat4x4_t stored;
    shz_xmtrx_store_4x4(&stored);
    for(unsigned i = 0; i < 16; ++i)
        CHECK_BITS(stored.elem[i], fx_float_bits((float)(i + 1)));
    for(unsigned i = 0; i < 16; ++i)
        CHECK_BITS(shz_xmtrx_read((shz_xmtrx_reg_t)i), fx_float_bits((float)(i + 1)));
    const shz_vec4_t row = shz_xmtrx_read_row(1);
    fx_vec4_check(row, shz_vec4_init(2.0f, 6.0f, 10.0f, 14.0f), 0.0f);
    const shz_vec4_t col = shz_xmtrx_read_col(2);
    fx_vec4_check(col, shz_vec4_init(9.0f, 10.0f, 11.0f, 12.0f), 0.0f);
    shz_xmtrx_write_row(0, shz_vec4_init(2.0f, 4.0f, 6.0f, 8.0f));
    shz_xmtrx_write_col(3, shz_vec4_init(1.0f, 2.0f, 3.0f, 4.0f));
    shz_xmtrx_swap_rows(0, 3);
    shz_xmtrx_swap_cols(0, 3);
    shz_xmtrx_store_4x4(&stored);
    CHECK_BITS(stored.elem2D[0][0], fx_float_bits(4.0f));
    CHECK_BITS(shz_xmtrx_trace_2x2(), fx_float_bits(4.0f + stored.elem[5]));
    CHECK_NEAR(shz_xmtrx_trace_3x3(), stored.elem[0] + stored.elem[5] + stored.elem[10], 0.0001f);
    CHECK_NEAR(shz_xmtrx_trace_4x4(), stored.elem[0] + stored.elem[5] + stored.elem[10] + stored.elem[15], 0.0001f);
}

static void fx_check_load_store(const shz_mat4x4_t* a) {
    shz_mat4x4_t out;
    shz_xmtrx_load_4x4(a);
    shz_xmtrx_store_4x4(&out);
    fx_mat4_check(&out, a, 0.0f);
    shz_xmtrx_load_transpose_4x4(a);
    shz_xmtrx_store_4x4(&out);
    for(unsigned c = 0; c < 4; ++c)
        for(unsigned r = 0; r < 4; ++r)
            CHECK_BITS(out.elem2D[c][r], fx_float_bits(a->elem2D[r][c]));
    shz_xmtrx_store_transpose_4x4(&out);
    fx_mat4_check(&out, a, 0.0f);

    float raw[16];
    shz_xmtrx_load_unaligned_4x4(a->elem);
    shz_xmtrx_store_unaligned_4x4(raw);
    for(unsigned i = 0; i < 16; ++i)
        CHECK_BITS(raw[i], fx_float_bits(a->elem[i]));
    shz_xmtrx_load_transpose_unaligned_4x4(a->elem);
    shz_xmtrx_store_transpose_unaligned_4x4(raw);
    for(unsigned i = 0; i < 16; ++i)
        CHECK_BITS(raw[i], fx_float_bits(a->elem[i]));

    shz_xmtrx_load_cols_4x4(&a->col[0], &a->col[1], &a->col[2], &a->col[3]);
    shz_xmtrx_store_4x4(&out);
    fx_mat4_check(&out, a, 0.0f);
    shz_xmtrx_load_rows_4x4(&a->col[0], &a->col[1], &a->col[2], &a->col[3]);
    shz_xmtrx_store_transpose_4x4(&out);
    fx_mat4_check(&out, a, 0.0f);
    shz_xmtrx_load_wxyz_4x4(a);
    fx_vec4_check(shz_xmtrx_read_col(0), a->col[3], 0.0f);
}

static void fx_check_apply_sequences(const shz_mat4x4_t* a, const shz_mat4x4_t* b) {
    shz_mat4x4_t expected, out;
    shz_mat4x4_mult(&expected, a, b);
    shz_xmtrx_load_4x4(a);
    shz_xmtrx_apply_4x4(b);
    shz_xmtrx_store_4x4(&out);
    fx_mat4_check(&out, &expected, 0.0001f);

    shz_xmtrx_load_apply_4x4(a, b);
    shz_xmtrx_store_4x4(&out);
    fx_mat4_check(&out, &expected, 0.0001f);
    shz_xmtrx_load_apply_store_4x4(&out, a, b);
    fx_mat4_check(&out, &expected, 0.0001f);

    shz_mat4x4_t alias = *a;
    shz_xmtrx_load_apply_store_4x4(&alias, &alias, b);
    fx_mat4_check(&alias, &expected, 0.0001f);
    alias = *b;
    shz_xmtrx_load_apply_store_4x4(&alias, a, &alias);
    fx_mat4_check(&alias, &expected, 0.0001f);

    shz_xmtrx_load_4x4(a);
    shz_xmtrx_apply_store_4x4(&out, b);
    fx_mat4_check(&out, &expected, 0.0001f);
    alias = *b;
    shz_xmtrx_load_4x4(a);
    shz_xmtrx_apply_store_4x4(&alias, &alias);
    fx_mat4_check(&alias, &expected, 0.0001f);

    shz_xmtrx_load_apply_store_unaligned_4x4(out.elem, a->elem, b->elem);
    fx_mat4_check(&out, &expected, 0.0001f);
    shz_xmtrx_load_4x4(a);
    shz_xmtrx_apply_unaligned_4x4(b->elem);
    shz_xmtrx_store_unaligned_4x4(out.elem);
    fx_mat4_check(&out, &expected, 0.0001f);
    shz_xmtrx_load_4x4(a);
    shz_xmtrx_apply_store_unaligned_4x4(out.elem, b->elem);
    fx_mat4_check(&out, &expected, 0.0001f);

    shz_mat4x4_mult(&expected, b, a);
    shz_xmtrx_load_4x4(a);
    shz_xmtrx_apply_reverse_4x4(b);
    shz_xmtrx_store_4x4(&out);
    fx_mat4_check(&out, &expected, 0.0001f);
    shz_xmtrx_load_4x4(a);
    shz_xmtrx_apply_reverse_unaligned_4x4(b->elem);
    shz_xmtrx_store_4x4(&out);
    fx_mat4_check(&out, &expected, 0.0001f);

    shz_mat4x4_t transpose, transposed_product;
    shz_mat4x4_transpose(b, &transpose);
    shz_mat4x4_mult(&transposed_product, a, &transpose);
    shz_xmtrx_load_4x4(a);
    shz_xmtrx_apply_transpose_4x4(b);
    shz_xmtrx_store_4x4(&out);
    fx_mat4_check(&out, &transposed_product, 0.0001f);
}

static void fx_check_transforms(const shz_mat4x4_t* a) {
    const shz_vec4_t v = shz_vec4_init(1.0f, -2.0f, 3.0f, 4.0f);
    shz_xmtrx_load_4x4(a);
    fx_vec4_check(shz_xmtrx_transform_vec4(v), shz_mat4x4_transform_vec4(a, v), 0.0001f);
    fx_vec4_check(shz_xmtrx_transform_vec4_transpose(v), shz_mat4x4_transform_vec4_transpose(a, v), 0.0001f);
    const shz_vec3_t x3 = shz_xmtrx_transform_vec3(v.xyz);
    const shz_vec3_t m3 = shz_mat4x4_transform_vec3(a, v.xyz);
    CHECK_NEAR(x3.x, m3.x, 0.0001f);
    CHECK_NEAR(x3.y, m3.y, 0.0001f);
    CHECK_NEAR(x3.z, m3.z, 0.0001f);
    const shz_vec3_t p3 = shz_xmtrx_transform_point3(v.xyz);
    const shz_vec3_t pm3 = shz_mat4x4_transform_point3(a, v.xyz);
    CHECK_NEAR(p3.x, pm3.x, 0.0001f);
    CHECK_NEAR(p3.y, pm3.y, 0.0001f);
    CHECK_NEAR(p3.z, pm3.z, 0.0001f);
    const shz_vec3_t pt3 = shz_xmtrx_transform_vec3_transpose(v.xyz);
    const shz_vec3_t pmt3 = shz_mat4x4_transform_vec3_transpose(a, v.xyz);
    CHECK_NEAR(pt3.x, pmt3.x, 0.0001f);
    CHECK_NEAR(pt3.y, pmt3.y, 0.0001f);
    CHECK_NEAR(pt3.z, pmt3.z, 0.0001f);
    const shz_vec3_t ppt3 = shz_xmtrx_transform_point3_transpose(v.xyz);
    const shz_vec3_t ppmt3 = shz_mat4x4_transform_point3_transpose(a, v.xyz);
    CHECK_NEAR(ppt3.x, ppmt3.x, 0.0001f);
    CHECK_NEAR(ppt3.y, ppmt3.y, 0.0001f);
    CHECK_NEAR(ppt3.z, ppmt3.z, 0.0001f);
    const shz_vec2_t x2 = shz_xmtrx_transform_vec2(v.xy);
    const shz_vec2_t m2 = shz_mat4x4_transform_vec2(a, v.xy);
    CHECK_NEAR(x2.x, m2.x, 0.0001f);
    CHECK_NEAR(x2.y, m2.y, 0.0001f);
    const shz_vec2_t p2 = shz_xmtrx_transform_point2(v.xy);
    const shz_vec2_t pm2 = shz_mat4x4_transform_point2(a, v.xy);
    CHECK_NEAR(p2.x, pm2.x, 0.0001f);
    CHECK_NEAR(p2.y, pm2.y, 0.0001f);
    const shz_vec2_t ppt2 = shz_xmtrx_transform_point2_transpose(v.xy);
    const shz_vec2_t ppm2 = shz_mat4x4_transform_point2_transpose(a, v.xy);
    CHECK_NEAR(ppt2.x, ppm2.x, 0.0001f);
    CHECK_NEAR(ppt2.y, ppm2.y, 0.0001f);
}

static void fx_check_small(void) {
    static const volatile shz_mat3x3_t input = { .elem = {
        1.0f, 2.0f, 3.0f,
        4.0f, 5.0f, 6.0f,
        7.0f, 8.0f, 10.0f
    } };
    const shz_mat3x3_t m = input;
    shz_xmtrx_load_transpose_3x3(&m);
    shz_mat3x3_t out;
    shz_xmtrx_store_3x3(&out);
    for(unsigned c = 0; c < 3; ++c)
        for(unsigned r = 0; r < 3; ++r)
            CHECK_BITS(out.elem2D[c][r], fx_float_bits(m.elem2D[r][c]));
    CHECK_BITS(shz_xmtrx_read(SHZ_XMTRX_XF15), fx_float_bits(1.0f));
    shz_xmtrx_store_transpose_3x3(&out);
    for(unsigned i = 0; i < 9; ++i)
        CHECK_BITS(out.elem[i], fx_float_bits(m.elem[i]));

    shz_xmtrx_load_3x3(&m);
    shz_xmtrx_apply_3x3(&m);
    shz_xmtrx_store_3x3(&out);
    for(unsigned c = 0; c < 3; ++c)
        for(unsigned r = 0; r < 3; ++r) {
            float want = 0.0f;
            for(unsigned k = 0; k < 3; ++k)
                want += m.elem2D[k][r] * m.elem2D[c][k];
            CHECK_NEAR(out.elem2D[c][r], want, 0.0001f);
        }
    shz_xmtrx_load_apply_store_3x3(&out, &m, &m);
    for(unsigned c = 0; c < 3; ++c)
        for(unsigned r = 0; r < 3; ++r) {
            float want = 0.0f;
            for(unsigned k = 0; k < 3; ++k)
                want += m.elem2D[k][r] * m.elem2D[c][k];
            CHECK_NEAR(out.elem2D[c][r], want, 0.0001f);
        }

    const shz_mat3x4_t a = { .elem = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 } };
    shz_xmtrx_load_3x4(&a);
    shz_mat3x4_t out34;
    shz_xmtrx_store_3x4(&out34);
    for(unsigned i = 0; i < 12; ++i)
        CHECK_BITS(out34.elem[i], fx_float_bits(a.elem[i]));
}

int main(void) {
    shz_guest_require_features();
    const shz_mat4x4_t a = fx_a, b = fx_b;
    fx_check_accessors();
    fx_check_load_store(&a);
    fx_check_apply_sequences(&a, &b);
    fx_check_transforms(&a);
    fx_check_small();
    FX_CANARY(shz_xmtrx_transform_vec4(shz_vec4_fill(0.0f)).w == 0.0f);
    fx_finish();
    return 0;
}

#define FX_UNITY_MATRIX
#include "fx_unity.h"
