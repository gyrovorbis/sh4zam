#include <sh4zam/shz_version.h>
#include "../fixtures/fx_check.h"

#include <sh4zam/shz_matrix.h>
#include <sh4zam/shz_xmtrx.h>

enum { SUM_ORDER, NO_FUSION, MAGNITUDE_ORDER };

static const volatile struct {
    float a[4], b[4];
} inputs[] = {
    [SUM_ORDER] = {{1e8f, 1.0f, -1e8f, 1.0f}, {1.0f, 1.0f, 1.0f, 1.0f}},
    [NO_FUSION] = {{-1.0f, 0x1.001p0f, 0.0f, 0.0f}, {1.0f, 0x1.001p0f, 0.0f, 0.0f}},
    [MAGNITUDE_ORDER] = {{4096.0f, 1.0f, 1.0f, 1.0f}, {1.0f, -2.0f, 3.0f, -4.0f}},
    {{-0.0f, -0.0f, -0.0f, -0.0f}, {1.0f, 2.0f, 3.0f, 4.0f}},
    {{-0.0f, +0.0f, -0.0f, +0.0f}, {1.0f, 2.0f, 3.0f, 4.0f}},
    {{0x1p-149f, -0x1p-148f, 0x1p-126f, 0x1p-149f}, {1.0f, 1.0f, 0.5f, 0.5f}},
    {{-0x1p-149f, -0x1p-149f, -0x1p-149f, -0x1p-149f}, {0.5f, 0.5f, 0.5f, 0.5f}},
    {{INFINITY, 2.0f, 3.0f, 4.0f}, {-1.0f, 2.0f, 3.0f, 4.0f}},
    {{INFINITY, 2.0f, 3.0f, 4.0f}, {0.0f, 2.0f, 3.0f, 4.0f}},
    {{INFINITY, -INFINITY, 3.0f, 4.0f}, {1.0f, 2.0f, 3.0f, 4.0f}},
    {{0x1.fffffep127f, 0.0f, 0.0f, 0.0f}, {2.0f, 1.0f, 1.0f, 1.0f}},
    {{0x1.fffffep127f, 0x1.fffffep127f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f, 1.0f}},
    {{NAN, 2.0f, 3.0f, 4.0f}, {1.0f, 2.0f, 3.0f, NAN}},
};

static float ref_dot(const float a[4], const float b[4]) {
    /* Volatile stores round each product and sum and prevent contraction. */
    const volatile float p0 = a[0] * b[0];
    const volatile float p1 = a[1] * b[1];
    const volatile float s01 = p0 + p1;
    const volatile float p2 = a[2] * b[2];
    const volatile float s012 = s01 + p2;
    const volatile float p3 = a[3] * b[3];
    const volatile float s0123 = s012 + p3;
    return s0123;
}

static shz_vec4_t ref_transform(const shz_mat4x4_t *m, const float v[4], bool transpose) {
    shz_vec4_t result;
    for (unsigned r = 0; r < 4; ++r) {
        float row[4];
        for (unsigned c = 0; c < 4; ++c)
            row[c] = transpose ? m->elem2D[r][c] : m->elem2D[c][r];
        result.e[r] = ref_dot(row, v);
    }
    return result;
}

static void check_float(float got, float want, unsigned line) {
    if (isnan(want))
        fx_check_nan(got, line);
    else
        fx_check_bits(got, fx_float_bits(want), line);
}

static void check_vec4(shz_vec4_t got, shz_vec4_t want, unsigned line) {
    for (unsigned i = 0; i < 4; ++i)
        check_float(got.e[i], want.e[i], line);
}

static void check_case(unsigned i) {
    alignas(8) struct {
        uint32_t pad;
        shz_vec4_t a, b;
        shz_mat4x4_t m;
    } data = { .m = { .elem2D = {
        {0.0f, 2.0f, -3.0f, 4.0f},
        {0.0f, 5.0f,  6.0f, 7.0f},
        {0.0f, 8.0f,  9.0f, 0.5f},
        {0.0f, 0.25f, -1.0f, -2.0f},
    } } };
    CHECK_PTR_ALIGN(&data.a, 4, true);
    CHECK_PTR_ALIGN(&data.b, 4, true);
    CHECK_PTR_ALIGN(&data.m, 4, true);
    CHECK_PTR_ALIGN(&data.a, 8, false);
    CHECK_PTR_ALIGN(&data.b, 8, false);
    CHECK_PTR_ALIGN(&data.m, 8, false);
    for (unsigned c = 0; c < 4; ++c) {
        data.a.e[c] = inputs[i].a[c];
        data.b.e[c] = inputs[i].b[c];
        data.m.elem2D[c][0] = data.a.e[c];
    }

    const float dot = ref_dot(data.a.e, data.b.e);
    const float magnitude = ref_dot(data.a.e, data.a.e);
    if (i == SUM_ORDER)
        CHECK_BITS(dot, 0x3f800000u);
    if (i == NO_FUSION)
        CHECK_BITS(dot, 0x3a000000u);
    if (i == MAGNITUDE_ORDER)
        CHECK_BITS(magnitude, 0x4b800000u);
    check_float(shz_vec4_dot(data.a, data.b), dot, __LINE__);
    check_float(shz_vec4_magnitude_sqr(data.a), magnitude, __LINE__);
    check_float(shz_vec4_magnitude_sqr(data.b), ref_dot(data.b.e, data.b.e), __LINE__);

    const shz_vec4_t transformed = ref_transform(&data.m, data.b.e, false);
    const shz_vec4_t transposed = ref_transform(&data.m, data.b.e, true);
    check_vec4(shz_mat4x4_transform_vec4(&data.m, data.b), transformed, __LINE__);
    check_vec4(shz_mat4x4_transform_vec4_transpose(&data.m, data.b), transposed, __LINE__);
    shz_xmtrx_load_4x4(&data.m);
    check_vec4(shz_xmtrx_transform_vec4(data.b), transformed, __LINE__);
    check_vec4(shz_xmtrx_transform_vec4_transpose(data.b), transposed, __LINE__);
    shz_xmtrx_load_transpose_4x4(&data.m);
    check_vec4(shz_xmtrx_transform_vec4(data.b), transposed, __LINE__);

#if defined(SHZ_CPROC) && defined(__IE64_FPVEC__)
    /* By-value calls can pass aligned copies. Exercise the original addresses too. */
    check_float(__builtin_ie64_fipr(data.a.e, data.b.e), dot, __LINE__);
    __builtin_ie64_ftrv(data.m.elem, data.b.e);
    check_vec4(data.b, transformed, __LINE__);
#endif
}

int main(void) {
    shz_guest_require_features();
    for (unsigned i = 0; i < sizeof inputs / sizeof inputs[0]; ++i)
        check_case(i);
    FX_CANARY(shz_version_linked() == SHZ_VERSION);
    fx_finish();
    return 0;
}
