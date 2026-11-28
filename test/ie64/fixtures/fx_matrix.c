#include <sh4zam/shz_matrix.h>
#include "fx_check.h"

#if defined(__ie64__)
#   define FX_MATRIX_8_ALIGNED 0
#else
#   define FX_MATRIX_8_ALIGNED 1
#endif

static const volatile float fx_a_data[16] = {
    2.0f, 0.5f, -1.0f, 0.0f,
    0.25f, 3.0f, 0.75f, 0.0f,
    -1.5f, 1.0f, 1.25f, 0.0f,
    7.0f, 8.0f, 9.0f, 1.0f
};
static const volatile float fx_b_data[16] = {
    1.0f, 2.0f, 0.0f, 0.0f,
    -1.0f, 1.0f, 0.5f, 0.0f,
    2.0f, -2.0f, 3.0f, 0.0f,
    -2.0f, 4.0f, 1.0f, 1.0f
};

static void fx_mat4_check(const shz_mat4x4_t* got, const shz_mat4x4_t* want, float tol) {
    for(unsigned i = 0; i < 16; ++i)
        CHECK_NEAR(got->elem[i], want->elem[i], tol * fmaxf(1.0f, fabsf(want->elem[i])));
}

static void fx_vec4_check(shz_vec4_t got, shz_vec4_t want, float tol) {
    for(unsigned i = 0; i < 4; ++i)
        CHECK_NEAR(got.e[i], want.e[i], tol);
}

static void fx_vec3_check(shz_vec3_t got, shz_vec4_t want, float tol) {
    for(unsigned i = 0; i < 3; ++i)
        CHECK_NEAR(got.e[i], want.e[i], tol);
}

static void fx_vec2_check(shz_vec2_t got, shz_vec4_t want, float tol) {
    for(unsigned i = 0; i < 2; ++i)
        CHECK_NEAR(got.e[i], want.e[i], tol);
}

static shz_vec4_t fx_transform_ref(const float* m, shz_vec4_t v) {
    float out[4];
    for(unsigned r = 0; r < 4; ++r)
        out[r] = m[r] * v.x + m[4 + r] * v.y + m[8 + r] * v.z + m[12 + r] * v.w;
    return shz_vec4_init(out[0], out[1], out[2], out[3]);
}

static shz_vec4_t fx_transform_transpose_ref(const float* m, shz_vec4_t v) {
    float out[4];
    for(unsigned c = 0; c < 4; ++c)
        out[c] = m[c * 4] * v.x + m[c * 4 + 1] * v.y + m[c * 4 + 2] * v.z + m[c * 4 + 3] * v.w;
    return shz_vec4_init(out[0], out[1], out[2], out[3]);
}

static void fx_mult_ref(shz_mat4x4_t* out, const float* a, const float* b) {
    for(unsigned c = 0; c < 4; ++c)
        for(unsigned r = 0; r < 4; ++r)
            out->elem[c * 4 + r] = a[r] * b[c * 4] +
                                   a[4 + r] * b[c * 4 + 1] +
                                   a[8 + r] * b[c * 4 + 2] +
                                   a[12 + r] * b[c * 4 + 3];
}

static double fx_det_ref(const float* input) {
    double m[4][4];
    double det = 1.0;
    for(unsigned c = 0; c < 4; ++c)
        for(unsigned r = 0; r < 4; ++r)
            m[r][c] = input[c * 4 + r];
    for(unsigned c = 0; c < 4; ++c) {
        unsigned pivot = c;
        for(unsigned r = c + 1; r < 4; ++r)
            if(fabs(m[r][c]) > fabs(m[pivot][c]))
                pivot = r;
        if(pivot != c) {
            for(unsigned k = c; k < 4; ++k) {
                const double tmp = m[c][k];
                m[c][k] = m[pivot][k];
                m[pivot][k] = tmp;
            }
            det = -det;
        }
        det *= m[c][c];
        for(unsigned r = c + 1; r < 4; ++r) {
            const double scale = m[r][c] / m[c][c];
            for(unsigned k = c + 1; k < 4; ++k)
                m[r][k] -= scale * m[c][k];
        }
    }
    return det;
}

static void fx_check_transforms(shz_mat4x4_t* a) {
    static const volatile float values[] = { 1.0f, -2.0f, 3.0f, 4.0f };
    const shz_vec4_t v = shz_vec4_init(values[0], values[1], values[2], values[3]);
    fx_vec4_check(shz_mat4x4_transform_vec4(a, v), fx_transform_ref(a->elem, v), 0.0001f);
    fx_vec4_check(shz_mat4x4_transform_vec4_transpose(a, v), fx_transform_transpose_ref(a->elem, v), 0.0001f);
    fx_vec3_check(shz_mat4x4_transform_point3(a, v.xyz),
                  fx_transform_ref(a->elem, shz_vec4_init(v.x, v.y, v.z, 1.0f)), 0.0001f);
    fx_vec3_check(shz_mat4x4_transform_vec3(a, v.xyz),
                  fx_transform_ref(a->elem, shz_vec4_init(v.x, v.y, v.z, 0.0f)), 0.0001f);
    fx_vec2_check(shz_mat4x4_transform_point2(a, v.xy),
                  fx_transform_ref(a->elem, shz_vec4_init(v.x, v.y, 0.0f, 1.0f)), 0.0001f);
    fx_vec2_check(shz_mat4x4_transform_vec2(a, v.xy),
                  fx_transform_ref(a->elem, shz_vec4_init(v.x, v.y, 0.0f, 0.0f)), 0.0001f);
    fx_vec3_check(shz_mat4x4_transform_point3_transpose(a, v.xyz),
                  fx_transform_transpose_ref(a->elem, shz_vec4_init(v.x, v.y, v.z, 1.0f)), 0.0001f);
    fx_vec3_check(shz_mat4x4_transform_vec3_transpose(a, v.xyz),
                  fx_transform_transpose_ref(a->elem, shz_vec4_init(v.x, v.y, v.z, 0.0f)), 0.0001f);
    fx_vec2_check(shz_mat4x4_transform_point2_transpose(a, v.xy),
                  fx_transform_transpose_ref(a->elem, shz_vec4_init(v.x, v.y, 0.0f, 1.0f)), 0.0001f);
    fx_vec2_check(shz_mat4x4_transform_vec2_transpose(a, v.xy),
                  fx_transform_transpose_ref(a->elem, shz_vec4_init(v.x, v.y, 0.0f, 0.0f)), 0.0f);
}

static void fx_check_composition(shz_mat4x4_t* a, shz_mat4x4_t* b) {
    shz_mat4x4_t ab, ba, ab_ref, ba_ref;
    shz_mat4x4_mult(&ab, a, b);
    shz_mat4x4_mult(&ba, b, a);
    fx_mult_ref(&ab_ref, a->elem, b->elem);
    fx_mult_ref(&ba_ref, b->elem, a->elem);
    fx_mat4_check(&ab, &ab_ref, 0.0f);
    fx_mat4_check(&ba, &ba_ref, 0.0f);
    CHECK(ab.elem[0] != ba.elem[0]);

    shz_mat4x4_t alias = *a;
    shz_mat4x4_mult(&alias, &alias, b);
    fx_mat4_check(&alias, &ab_ref, 0.0001f);
    alias = *b;
    shz_mat4x4_mult(&alias, a, &alias);
    fx_mat4_check(&alias, &ab_ref, 0.0001f);
    alias = *a;
    shz_mat4x4_apply(&alias, b);
    fx_mat4_check(&alias, &ab_ref, 0.0001f);
    alias = *a;
    shz_mat4x4_apply_unaligned(&alias, b->elem);
    fx_mat4_check(&alias, &ab_ref, 0.0001f);

    shz_mat4x4_t transpose;
    shz_mat4x4_transpose(a, &transpose);
    for(unsigned c = 0; c < 4; ++c)
        for(unsigned r = 0; r < 4; ++r)
            CHECK_BITS(transpose.elem2D[c][r], fx_float_bits(a->elem2D[r][c]));
    alias = *a;
    shz_mat4x4_transpose(&alias, &alias);
    fx_mat4_check(&alias, &transpose, 0.0f);
    shz_mat4x4_copy(&alias, &alias);
    fx_mat4_check(&alias, &transpose, 0.0f);

    shz_mat4x4_t squared = *a;
    shz_mat4x4_apply_self(&squared);
    fx_mult_ref(&ab_ref, a->elem, a->elem);
    fx_mat4_check(&squared, &ab_ref, 0.0001f);
}

static void fx_check_inverse(shz_mat4x4_t* a) {
    shz_mat4x4_t inverse, product, identity;
    CHECK_NEAR(shz_mat4x4_determinant(a), (float)fx_det_ref(a->elem), 0.001f);
    shz_mat4x4_inverse(a, &inverse);
    shz_mat4x4_mult(&product, a, &inverse);
    shz_mat4x4_init_identity(&identity);
    fx_mat4_check(&product, &identity, 0.002f);
    const float det3 = a->elem[0] * (a->elem[5] * a->elem[10] - a->elem[6] * a->elem[9]) -
                       a->elem[4] * (a->elem[1] * a->elem[10] - a->elem[2] * a->elem[9]) +
                       a->elem[8] * (a->elem[1] * a->elem[6] - a->elem[2] * a->elem[5]);
    CHECK_NEAR(shz_mat4x4_determinant_3x3(a), det3, 0.001f);

    shz_mat4x4_t block, block_inverse;
    shz_mat4x4_init_identity(&block);
    shz_mat4x4_scale_3x3(&block, 2.0f, 3.0f, 4.0f);
    shz_mat4x4_add_translation(&block, 5.0f, -6.0f, 7.0f);
    shz_mat4x4_inverse_block_triangular(&block, &block_inverse);
    shz_mat4x4_mult(&product, &block, &block_inverse);
    fx_mat4_check(&product, &identity, 0.001f);
    shz_mat4x4_t rigid;
    volatile float radians = 0.3f;
    shz_mat4x4_init_rotation_z(&rigid, radians);
    shz_mat4x4_add_translation(&rigid, 5.0f, -6.0f, 7.0f);
    shz_mat4x4_inverse_rigid(&rigid, &block_inverse);
    shz_mat4x4_mult(&product, &rigid, &block_inverse);
    fx_mat4_check(&product, &identity, 0.001f);

    shz_vec3_t translation, scale;
    shz_quat_t rotation;
    shz_mat4x4_decompose(&block, &translation, &rotation, &scale);
    fx_vec4_check(shz_vec3_vec4(translation, 0.0f), shz_vec4_init(5.0f, -6.0f, 7.0f, 0.0f), 0.0f);
    fx_vec4_check(shz_vec3_vec4(scale, 0.0f), shz_vec4_init(2.0f, 3.0f, 4.0f, 0.0f), 0.0001f);
    CHECK_NEAR(shz_quat_magnitude(rotation), 1.0f, 0.001f);
}

static void fx_check_small_matrices(void) {
    alignas(8) struct {
        float pad;
        shz_mat2x2_t matrix;
    } storage;
    shz_mat2x2_t* m = &storage.matrix;
    static const volatile float values[] = { 1.0f, 2.0f, 3.0f, 4.0f };
    for(unsigned i = 0; i < 4; ++i)
        m->elem[i] = values[i];
    CHECK_PTR_ALIGN(m, 4, 1);
    CHECK_PTR_ALIGN(m, 8, FX_MATRIX_8_ALIGNED);
    shz_xmtrx_load_2x2(m);
    shz_mat2x2_t out;
    shz_xmtrx_store_2x2(&out);
    for(unsigned i = 0; i < 4; ++i)
        CHECK_BITS(out.elem[i], fx_float_bits(values[i]));

    const shz_mat3x3_t m3 = { .elem = { 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 10.0f } };
    const shz_vec3_t v = shz_vec3_init(1.0f, -2.0f, 3.0f);
    const shz_vec3_t got = shz_mat3x3_transform_vec3(&m3, v);
    CHECK_NEAR(got.x, 1.0f - 8.0f + 21.0f, 0.0001f);
    CHECK_NEAR(got.y, 2.0f - 10.0f + 24.0f, 0.0001f);
    CHECK_NEAR(got.z, 3.0f - 12.0f + 30.0f, 0.0001f);
    shz_mat3x3_t transpose;
    shz_mat3x3_transpose(&m3, &transpose);
    const shz_vec3_t got_t = shz_mat3x3_transform_vec3_transpose(&m3, v);
    const shz_vec3_t got_t2 = shz_mat3x3_transform_vec3(&transpose, v);
    CHECK_NEAR(got_t.x, got_t2.x, 0.0001f);
    CHECK_NEAR(got_t.y, got_t2.y, 0.0001f);
    CHECK_NEAR(got_t.z, got_t2.z, 0.0001f);
    shz_mat3x3_t inverse, product;
    shz_mat3x3_inverse(&m3, &inverse);
    shz_mat3x3_scale(&product, &m3, 2.0f);
    for(unsigned i = 0; i < 9; ++i)
        CHECK_NEAR(product.elem[i], 2.0f * m3.elem[i], 0.0001f);
    const shz_vec3_t round_trip = shz_mat3x3_transform_vec3(&inverse, got);
    CHECK_NEAR(round_trip.x, v.x, 0.001f);
    CHECK_NEAR(round_trip.y, v.y, 0.001f);
    CHECK_NEAR(round_trip.z, v.z, 0.001f);
}

int main(void) {
    shz_guest_require_features();
    alignas(8) alignas(shz_mat4x4_t) struct {
        float pad;
        shz_mat4x4_t a, b;
    } storage;
    shz_mat4x4_t* a = &storage.a;
    shz_mat4x4_t* b = &storage.b;
    for(unsigned i = 0; i < 16; ++i) {
        a->elem[i] = fx_a_data[i];
        b->elem[i] = fx_b_data[i];
    }
    CHECK_PTR_ALIGN(a, 4, 1);
    CHECK_PTR_ALIGN(a, 8, FX_MATRIX_8_ALIGNED);
    CHECK_PTR_ALIGN(b, 4, 1);
    CHECK_PTR_ALIGN(b, 8, FX_MATRIX_8_ALIGNED);
    fx_check_transforms(a);
    fx_check_composition(a, b);
    fx_check_inverse(a);
    for(unsigned i = 0; i < 16; ++i) {
        CHECK_BITS(a->elem[i], fx_float_bits(fx_a_data[i]));
        CHECK_BITS(b->elem[i], fx_float_bits(fx_b_data[i]));
    }
    fx_check_small_matrices();
    FX_CANARY(shz_mat4x4_transform_vec4(a, shz_vec4_fill(0.0f)).w == 0.0f);
    fx_finish();
    return 0;
}

#define FX_UNITY_MATRIX
#include "fx_unity.h"
