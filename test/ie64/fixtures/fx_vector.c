#include <sh4zam/shz_vector.h>
#include "fx_check.h"

static void fx_vec2_check(shz_vec2_t got, const float* want, float tol, unsigned line) {
    for(unsigned i = 0; i < 2; ++i)
        if(isnan(want[i]) ? !isnan(got.e[i]) : !(fabsf(got.e[i] - want[i]) <= tol)) {
            fx_failure(line);
#if defined(SHZ_FX_HOST)
            fprintf(stderr, "  vec2[%u] got %.9g, want %.9g +/- %.9g\n", i, (double)got.e[i], (double)want[i], (double)tol);
#endif
        }
}

static void fx_vec3_check(shz_vec3_t got, const float* want, float tol, unsigned line) {
    for(unsigned i = 0; i < 3; ++i)
        if(isnan(want[i]) ? !isnan(got.e[i]) : !(fabsf(got.e[i] - want[i]) <= tol)) {
            fx_failure(line);
#if defined(SHZ_FX_HOST)
            fprintf(stderr, "  vec3[%u] got %.9g, want %.9g +/- %.9g\n", i, (double)got.e[i], (double)want[i], (double)tol);
#endif
        }
}

static void fx_vec4_check(shz_vec4_t got, const float* want, float tol, unsigned line) {
    for(unsigned i = 0; i < 4; ++i)
        if(isnan(want[i]) ? !isnan(got.e[i]) : !(fabsf(got.e[i] - want[i]) <= tol)) {
            fx_failure(line);
#if defined(SHZ_FX_HOST)
            fprintf(stderr, "  vec4[%u] got %.9g, want %.9g +/- %.9g\n", i, (double)got.e[i], (double)want[i], (double)tol);
#endif
        }
}

/* Copy the expected lanes, because Clang cannot take the address of an
   element of the host's vector_size types. */
#define FX_CHECK_VEC(N, got, want, tol) \
    do { \
        const shz_vec##N##_t fx_got_ = (got); \
        float fx_lanes_[N]; \
        for(unsigned fx_lane_ = 0; fx_lane_ < (N); ++fx_lane_) \
            fx_lanes_[fx_lane_] = (want)[fx_lane_]; \
        fx_vec##N##_check(fx_got_, fx_lanes_, (tol), (unsigned)__LINE__); \
    } while(0)
#define FX_CHECK_SAME(N, got, want) \
    do { \
        const shz_vec##N##_t fx_want_ = (want); \
        FX_CHECK_VEC(N, got, fx_want_.e, 0.0f); \
    } while(0)
#define FX_EXPECT2(got, x, y) \
    do { const float e[] = { (x), (y) }; FX_CHECK_VEC(2, got, e, 0.0001f); } while(0)
#define FX_EXPECT3(got, x, y, z) \
    do { const float e[] = { (x), (y), (z) }; FX_CHECK_VEC(3, got, e, 0.0001f); } while(0)
#define FX_MAP(N, got, expression) \
    do { \
        for(unsigned i = 0; i < N; ++i) \
            e[i] = (expression); \
        const unsigned before = fx_failures; \
        FX_CHECK_VEC(N, got, e, 0.0001f); \
        _FX_MAP_DIAGNOSTIC(before, #got); \
    } while(0)
#if defined(SHZ_FX_HOST)
#   define _FX_MAP_DIAGNOSTIC(before, text) \
        do { if(fx_failures != (before)) fprintf(stderr, "  expression: %s\n", text); } while(0)
#else
#   define _FX_MAP_DIAGNOSTIC(before, text) do { (void)(before); } while(0)
#endif

#define FX_TEST_COMPONENT(N, a, b) \
    do { \
        float e[N]; \
        FX_MAP(N, shz_vec##N##_abs(a), fabsf(a.e[i])); \
        FX_MAP(N, shz_vec##N##_neg(a), -a.e[i]); \
        FX_MAP(N, shz_vec##N##_inv(a), 1.0f / a.e[i]); \
        FX_MAP(N, shz_vec##N##_inv_fsrra(a), 1.0f / fabsf(a.e[i])); \
        FX_MAP(N, shz_vec##N##_floor(a), floor((double)a.e[i])); \
        FX_MAP(N, shz_vec##N##_ceil(a), ceil((double)a.e[i])); \
        FX_MAP(N, shz_vec##N##_round(a), round((double)a.e[i])); \
        FX_MAP(N, shz_vec##N##_fract(a), a.e[i] - floor((double)a.e[i])); \
        FX_MAP(N, shz_vec##N##_sign(a), (a.e[i] > 0.0f) ? 1.0f : (a.e[i] < 0.0f) ? -1.0f : 0.0f); \
        FX_MAP(N, shz_vec##N##_saturate(a), fminf(fmaxf(a.e[i], 0.0f), 1.0f)); \
        FX_MAP(N, shz_vec##N##_minv(a, b), fminf(a.e[i], b.e[i])); \
        FX_MAP(N, shz_vec##N##_maxv(a, b), fmaxf(a.e[i], b.e[i])); \
        FX_MAP(N, shz_vec##N##_add(a, b), a.e[i] + b.e[i]); \
        FX_MAP(N, shz_vec##N##_sub(a, b), a.e[i] - b.e[i]); \
        FX_MAP(N, shz_vec##N##_mul(a, b), a.e[i] * b.e[i]); \
        FX_MAP(N, shz_vec##N##_div(a, b), a.e[i] / b.e[i]); \
        FX_MAP(N, shz_vec##N##_div_fsrra(a, b), a.e[i] / fabsf(b.e[i])); \
        FX_MAP(N, shz_vec##N##_divf(a, 2.0f), a.e[i] / 2.0f); \
        FX_MAP(N, shz_vec##N##_divf_fsrra(a, 2.0f), a.e[i] / 2.0f); \
        FX_MAP(N, shz_vec##N##_scale(a, 2.0f), a.e[i] * 2.0f); \
        FX_MAP(N, shz_vec##N##_stepv(a, b), (a.e[i] < b.e[i]) ? 0.0f : 1.0f); \
        FX_MAP(N, shz_vec##N##_step(a, 0.0f), (a.e[i] < 0.0f) ? 0.0f : 1.0f); \
        FX_MAP(N, shz_vec##N##_sqrtf(a), sqrt((double)a.e[i])); \
        FX_MAP(N, shz_vec##N##_inv_sqrtf(a), 1.0f / sqrt((double)a.e[i])); \
        FX_MAP(N, shz_vec##N##_clamp(a, -1.0f, 1.0f), fminf(fmaxf(a.e[i], -1.0f), 1.0f)); \
        CHECK(shz_vec##N##_equal(a, a)); \
        CHECK(!shz_vec##N##_equal(a, b)); \
        float maximum = a.e[0], minimum = a.e[0]; \
        for(unsigned i = 1; i < N; ++i) { \
            maximum = fmaxf(maximum, a.e[i]); \
            minimum = fminf(minimum, a.e[i]); \
        } \
        CHECK_NEAR(shz_vec##N##_max(a), maximum, 0.01f); \
        CHECK_NEAR(shz_vec##N##_min(a), minimum, 0.01f); \
        const shz_vec##N##_t smooth = shz_vec##N##_smoothstep(a, -4.0f, 4.0f); \
        const shz_vec##N##_t smooth_safe = shz_vec##N##_smoothstep_safe(a, -4.0f, 4.0f); \
        FX_CHECK_VEC(N, smooth, smooth_safe.e, 0.001f); \
        const shz_vec##N##_t smoothv = shz_vec##N##_smoothstepv(a, shz_vec##N##_fill(-4.0f), shz_vec##N##_fill(4.0f)); \
        FX_CHECK_VEC(N, smoothv, smooth.e, 0.0f); \
        const shz_vec##N##_t smoothv_safe = shz_vec##N##_smoothstepv_safe(a, shz_vec##N##_fill(-4.0f), shz_vec##N##_fill(4.0f)); \
        FX_CHECK_VEC(N, smoothv_safe, smooth_safe.e, 0.0f); \
    } while(0)

#define FX_TEST_BINARY(N, a, b, c, t) \
    do { \
        float dot = 0.0f; \
        float distance2 = 0.0f; \
        for(unsigned i = 0; i < N; ++i) { \
            dot += a.e[i] * b.e[i]; \
            distance2 += (a.e[i] - b.e[i]) * (a.e[i] - b.e[i]); \
        } \
        CHECK_NEAR(shz_vec##N##_dot(a, b), dot, 0.0001f); \
        CHECK_NEAR(shz_vec##N##_magnitude_sqr(a), shz_vec##N##_dot(a, a), 0.0001f); \
        CHECK_NEAR(shz_vec##N##_magnitude(a), sqrt((double)shz_vec##N##_magnitude_sqr(a)), 0.0001f); \
        CHECK_NEAR(shz_vec##N##_magnitude_fsrra(a), sqrt((double)shz_vec##N##_magnitude_sqr(a)), 0.0001f); \
        CHECK_NEAR(shz_vec##N##_magnitude_inv(a), 1.0f / sqrt((double)shz_vec##N##_magnitude_sqr(a)), 0.0001f); \
        CHECK_NEAR(shz_vec##N##_magnitude_inv_fsrra(a), 1.0f / sqrt((double)shz_vec##N##_magnitude_sqr(a)), 0.0001f); \
        CHECK_NEAR(shz_vec##N##_distance_sqr(a, b), distance2, 0.0001f); \
        CHECK_NEAR(shz_vec##N##_distance(a, b), sqrt((double)distance2), 0.0001f); \
        FX_CHECK_SAME(2, shz_vec##N##_dot2(a, b, c), shz_vec2_init(shz_vec##N##_dot(a, b), shz_vec##N##_dot(a, c))); \
        FX_CHECK_SAME(3, shz_vec##N##_dot3(a, b, c, a), shz_vec3_init(shz_vec##N##_dot(a, b), shz_vec##N##_dot(a, c), shz_vec##N##_dot(a, a))); \
        float e[N]; \
        for(unsigned i = 0; i < N; ++i) \
            e[i] = a.e[i] + (b.e[i] - a.e[i]) * t; \
        FX_CHECK_VEC(N, shz_vec##N##_lerp(a, b, t), e, 0.0001f); \
        float b_length_sqr = 0.0f; \
        for(unsigned i = 0; i < N; ++i) \
            b_length_sqr += b.e[i] * b.e[i]; \
        const double b_length = sqrt((double)b_length_sqr); \
        for(unsigned i = 0; i < N; ++i) \
            e[i] = (float)(b.e[i] / b_length); \
        const shz_vec##N##_t unit_b = shz_vec##N##_normalize(b); \
        FX_CHECK_VEC(N, unit_b, e, 0.0001f); \
        for(unsigned i = 0; i < N; ++i) \
            e[i] = a.e[i] - 2.0f * shz_vec##N##_dot(a, unit_b) * unit_b.e[i]; \
        FX_CHECK_VEC(N, shz_vec##N##_reflect(a, unit_b), e, 0.001f); \
        const float eta = 0.75f; \
        const float ni = shz_vec##N##_dot(unit_b, a); \
        const float k = 1.0f - eta * eta * (1.0f - ni * ni); \
        for(unsigned i = 0; i < N; ++i) \
            e[i] = eta * a.e[i] - (eta * ni + sqrt((double)k)) * unit_b.e[i]; \
        FX_CHECK_VEC(N, shz_vec##N##_refract(a, unit_b, eta), e, 0.001f); \
        const float projection = shz_vec##N##_dot(a, unit_b); \
        for(unsigned i = 0; i < N; ++i) \
            e[i] = projection * unit_b.e[i]; \
        FX_CHECK_VEC(N, shz_vec##N##_project(a, unit_b), e, 0.001f); \
        FX_CHECK_VEC(N, shz_vec##N##_project_safe(a, unit_b), e, 0.001f); \
        for(unsigned i = 0; i < N; ++i) \
            e[i] = a.e[i] - projection * unit_b.e[i]; \
        FX_CHECK_VEC(N, shz_vec##N##_reject(a, unit_b), e, 0.001f); \
        FX_CHECK_VEC(N, shz_vec##N##_reject_safe(a, unit_b), e, 0.001f); \
        const float lengths = shz_vec##N##_magnitude(a) / shz_vec##N##_magnitude(b); \
        for(unsigned i = 0; i < N; ++i) \
            e[i] = a.e[i] + b.e[i] * lengths; \
        FX_CHECK_VEC(N, shz_vec##N##_bisector(a, b), e, 0.001f); \
        const shz_vec##N##_t half_want = shz_vec##N##_normalize(shz_vec##N##_bisector(a, b)); \
        FX_CHECK_VEC(N, shz_vec##N##_half_angle(a, b), half_want.e, 0.001f); \
        const shz_vec##N##_t moved = shz_vec##N##_move(a, b, 0.5f); \
        CHECK_NEAR(shz_vec##N##_distance(a, moved), 0.5f, 0.001f); \
    } while(0)

#define FX_TEST_GENERIC(N, a, b, c, t) \
    do { \
        FX_CHECK_SAME(N, shz_vec_abs(a), shz_vec##N##_abs(a)); \
        FX_CHECK_SAME(N, shz_vec_neg(a), shz_vec##N##_neg(a)); \
        FX_CHECK_SAME(N, shz_vec_inv(a), shz_vec##N##_inv(a)); \
        FX_CHECK_SAME(N, shz_vec_inv_fsrra(a), shz_vec##N##_inv_fsrra(a)); \
        CHECK_BITS(shz_vec_max(a), fx_float_bits(shz_vec##N##_max(a))); \
        CHECK_BITS(shz_vec_min(a), fx_float_bits(shz_vec##N##_min(a))); \
        FX_CHECK_SAME(N, shz_vec_clamp(a, -1.0f, 1.0f), shz_vec##N##_clamp(a, -1.0f, 1.0f)); \
        CHECK(shz_vec_equal(a, a) == shz_vec##N##_equal(a, a)); \
        FX_CHECK_SAME(N, shz_vec_add(a, b), shz_vec##N##_add(a, b)); \
        FX_CHECK_SAME(N, shz_vec_sub(a, b), shz_vec##N##_sub(a, b)); \
        FX_CHECK_SAME(N, shz_vec_mul(a, b), shz_vec##N##_mul(a, b)); \
        FX_CHECK_SAME(N, shz_vec_div(a, b), shz_vec##N##_div(a, b)); \
        FX_CHECK_SAME(N, shz_vec_div_fsrra(a, b), shz_vec##N##_div_fsrra(a, b)); \
        FX_CHECK_SAME(N, shz_vec_divf(a, 2.0f), shz_vec##N##_divf(a, 2.0f)); \
        FX_CHECK_SAME(N, shz_vec_divf_fsrra(a, 2.0f), shz_vec##N##_divf_fsrra(a, 2.0f)); \
        FX_CHECK_SAME(N, shz_vec_scale(a, 2.0f), shz_vec##N##_scale(a, 2.0f)); \
        CHECK_BITS(shz_vec_dot(a, b), fx_float_bits(shz_vec##N##_dot(a, b))); \
        FX_CHECK_SAME(2, shz_vec_dot2(a, b, c), shz_vec##N##_dot2(a, b, c)); \
        FX_CHECK_SAME(3, shz_vec_dot3(a, b, c, a), shz_vec##N##_dot3(a, b, c, a)); \
        CHECK_BITS(shz_vec_magnitude_sqr(a), fx_float_bits(shz_vec##N##_magnitude_sqr(a))); \
        CHECK_BITS(shz_vec_magnitude(a), fx_float_bits(shz_vec##N##_magnitude(a))); \
        CHECK_BITS(shz_vec_magnitude_fsrra(a), fx_float_bits(shz_vec##N##_magnitude_fsrra(a))); \
        CHECK_BITS(shz_vec_magnitude_inv(a), fx_float_bits(shz_vec##N##_magnitude_inv(a))); \
        CHECK_BITS(shz_vec_magnitude_inv_fsrra(a), fx_float_bits(shz_vec##N##_magnitude_inv_fsrra(a))); \
        FX_CHECK_SAME(N, shz_vec_normalize(a), shz_vec##N##_normalize(a)); \
        FX_CHECK_SAME(N, shz_vec_normalize_safe(a), shz_vec##N##_normalize_safe(a)); \
        FX_CHECK_SAME(N, shz_vec_normalize_or(a, b), shz_vec##N##_normalize_or(a, b)); \
        CHECK_BITS(shz_vec_distance(a, b), fx_float_bits(shz_vec##N##_distance(a, b))); \
        CHECK_BITS(shz_vec_distance_sqr(a, b), fx_float_bits(shz_vec##N##_distance_sqr(a, b))); \
        FX_CHECK_SAME(N, shz_vec_move(a, b, 0.5f), shz_vec##N##_move(a, b, 0.5f)); \
        FX_CHECK_SAME(N, shz_vec_lerp(a, b, t), shz_vec##N##_lerp(a, b, t)); \
        FX_CHECK_SAME(N, shz_vec_reflect(a, b), shz_vec##N##_reflect(a, b)); \
        FX_CHECK_SAME(N, shz_vec_refract(a, b, 0.75f), shz_vec##N##_refract(a, b, 0.75f)); \
        FX_CHECK_SAME(N, shz_vec_project(a, b), shz_vec##N##_project(a, b)); \
        FX_CHECK_SAME(N, shz_vec_project_safe(a, b), shz_vec##N##_project_safe(a, b)); \
        FX_CHECK_SAME(N, shz_vec_reject(a, b), shz_vec##N##_reject(a, b)); \
        FX_CHECK_SAME(N, shz_vec_reject_safe(a, b), shz_vec##N##_reject_safe(a, b)); \
        FX_CHECK_SAME(N, shz_vec_bisector(a, b), shz_vec##N##_bisector(a, b)); \
        FX_CHECK_SAME(N, shz_vec_half_angle(a, b), shz_vec##N##_half_angle(a, b)); \
        FX_CHECK_SAME(N, shz_vec_floor(a), shz_vec##N##_floor(a)); \
        FX_CHECK_SAME(N, shz_vec_ceil(a), shz_vec##N##_ceil(a)); \
        FX_CHECK_SAME(N, shz_vec_round(a), shz_vec##N##_round(a)); \
        FX_CHECK_SAME(N, shz_vec_fract(a), shz_vec##N##_fract(a)); \
        FX_CHECK_SAME(N, shz_vec_sign(a), shz_vec##N##_sign(a)); \
        FX_CHECK_SAME(N, shz_vec_saturate(a), shz_vec##N##_saturate(a)); \
        FX_CHECK_SAME(N, shz_vec_minv(a, b), shz_vec##N##_minv(a, b)); \
        FX_CHECK_SAME(N, shz_vec_maxv(a, b), shz_vec##N##_maxv(a, b)); \
        FX_CHECK_SAME(N, shz_vec_inv_sqrtf(a), shz_vec##N##_inv_sqrtf(a)); \
        FX_CHECK_SAME(N, shz_vec_sqrtf(a), shz_vec##N##_sqrtf(a)); \
        FX_CHECK_SAME(N, shz_vec_stepv(a, b), shz_vec##N##_stepv(a, b)); \
        FX_CHECK_SAME(N, shz_vec_step(a, 0.0f), shz_vec##N##_step(a, 0.0f)); \
        FX_CHECK_SAME(N, shz_vec_smoothstepv(a, b, c), shz_vec##N##_smoothstepv(a, b, c)); \
        FX_CHECK_SAME(N, shz_vec_smoothstep(a, -4.0f, 4.0f), shz_vec##N##_smoothstep(a, -4.0f, 4.0f)); \
        FX_CHECK_SAME(N, shz_vec_smoothstepv_safe(a, b, c), shz_vec##N##_smoothstepv_safe(a, b, c)); \
        FX_CHECK_SAME(N, shz_vec_smoothstep_safe(a, -4.0f, 4.0f), shz_vec##N##_smoothstep_safe(a, -4.0f, 4.0f)); \
    } while(0)

static void fx_check_zero(void) {
    volatile float zero = 0.0f;
    shz_vec2_t z2 = shz_vec2_fill(zero);
    shz_vec3_t z3 = shz_vec3_fill(zero);
    shz_vec4_t z4 = shz_vec4_fill(zero);
    const float a2[] = { -1.0f, 2.0f };
    const float a3[] = { -1.0f, 2.0f, 3.0f };
    const float a4[] = { -1.0f, 2.0f, 3.0f, 4.0f };
    const shz_vec2_t safe2 = shz_vec2_normalize_safe(z2);
    const shz_vec3_t safe3 = shz_vec3_normalize_safe(z3);
    const shz_vec4_t safe4 = shz_vec4_normalize_safe(z4);
    for(unsigned i = 0; i < 2; ++i) CHECK_BITS(safe2.e[i], 0u);
    for(unsigned i = 0; i < 3; ++i) CHECK_BITS(safe3.e[i], 0u);
    for(unsigned i = 0; i < 4; ++i) CHECK_BITS(safe4.e[i], 0u);
    FX_CHECK_VEC(2, shz_vec2_normalize_or(z2, shz_vec2_init(-1.0f, 2.0f)), a2, 0.0f);
    FX_CHECK_VEC(3, shz_vec3_normalize_or(z3, shz_vec3_init(-1.0f, 2.0f, 3.0f)), a3, 0.0f);
    FX_CHECK_VEC(4, shz_vec4_normalize_or(z4, shz_vec4_init(-1.0f, 2.0f, 3.0f, 4.0f)), a4, 0.0f);
    CHECK_BITS(shz_vec2_magnitude(z2), 0x00000000u);
    CHECK_BITS(shz_vec3_magnitude_inv(z3), 0x00000000u);
    CHECK_BITS(shz_vec4_magnitude(z4), 0x00000000u);
    /* The unchecked SW path scales zero by the infinite reciprocal root. */
    z2 = shz_vec2_normalize(z2);
    z3 = shz_vec3_normalize(z3);
    z4 = shz_vec4_normalize(z4);
    for(unsigned i = 0; i < 2; ++i) CHECK_NAN(z2.e[i]);
    for(unsigned i = 0; i < 3; ++i) CHECK_NAN(z3.e[i]);
    for(unsigned i = 0; i < 4; ++i) CHECK_NAN(z4.e[i]);
    FX_CHECK_VEC(2, shz_vec2_project_safe(shz_vec2_fill(2.0f), shz_vec2_fill(0.0f)), shz_vec2_fill(0.0f).e, 0.0f);
}

static void fx_check_extensions_and_angles(void) {
    static const volatile float values[] = { 1.0f, 2.0f, 3.0f, 4.0f };
    const shz_vec2_t v2 = shz_vec2_init(values[0], values[1]);
    const shz_vec3_t v3 = shz_vec3_init(values[0], values[1], values[2]);
    const shz_vec4_t v4 = shz_vec4_init(values[0], values[1], values[2], values[3]);
    FX_CHECK_SAME(3, shz_vec2_vec3(v2, 3.0f), v3);
    FX_CHECK_SAME(4, shz_vec2_vec4(v2, 3.0f, 4.0f), v4);
    FX_CHECK_SAME(4, shz_vec3_vec4(v3, 4.0f), v4);
    FX_CHECK_SAME(2, shz_vec2_swizzle(v2, 1, 0), shz_vec2_init(2.0f, 1.0f));
    FX_CHECK_SAME(3, shz_vec3_swizzle(v3, 2, 0, 1), shz_vec3_init(3.0f, 1.0f, 2.0f));
    FX_CHECK_SAME(4, shz_vec4_swizzle(v4, 3, 2, 1, 0), shz_vec4_init(4.0f, 3.0f, 2.0f, 1.0f));
    FX_CHECK_SAME(2, shz_vec_swizzle(v2, 1, 0), shz_vec2_swizzle(v2, 1, 0));
    FX_CHECK_SAME(3, shz_vec_swizzle(v3, 2, 0, 1), shz_vec3_swizzle(v3, 2, 0, 1));
    FX_CHECK_SAME(4, shz_vec_swizzle(v4, 3, 2, 1, 0), shz_vec4_swizzle(v4, 3, 2, 1, 0));

    volatile float angle = SHZ_F_PI_2, degrees = 90.0f, zero = 0.0f;
    FX_EXPECT2(shz_vec2_rotate(v2, 0.0f), 1.0f, 2.0f);
    FX_EXPECT2(shz_vec2_from_angle(angle), 0.0f, 1.0f);
    FX_EXPECT2(shz_vec2_from_angle_deg(degrees), 0.0f, 1.0f);
    FX_EXPECT2(shz_vec2_from_sincos(shz_sincosf(angle)), 0.0f, 1.0f);
    CHECK_NEAR(shz_vec2_angle(shz_vec2_init(0.0f, 1.0f)), SHZ_F_PI_2, 0.0001f);
    CHECK_NEAR(shz_vec_angles(v2), shz_vec2_angle(v2), 0.0f);
    CHECK_NEAR(shz_vec2_angle_between(v2, v2), 0.0f, 0.0001f);
    CHECK_NEAR(shz_vec_angle_between(v2, v2), 0.0f, 0.0001f);

    FX_EXPECT3(shz_vec3_rotate_x(v3, 0.0f), 1.0f, 2.0f, 3.0f);
    FX_EXPECT3(shz_vec3_rotate_y(v3, 0.0f), 1.0f, 2.0f, 3.0f);
    FX_EXPECT3(shz_vec3_rotate_z(v3, 0.0f), 1.0f, 2.0f, 3.0f);
    FX_EXPECT3(shz_vec3_rotate_z(shz_vec3_init(1.0f, 0.0f, 0.0f), angle), 0.0f, 1.0f, 0.0f);
    FX_EXPECT3(shz_vec3_from_angles(angle, 0.0f), 0.0f, 1.0f, 0.0f);
    FX_EXPECT3(shz_vec3_from_angles_deg(degrees, zero), 0.0f, 1.0f, 0.0f);
    FX_EXPECT3(shz_vec3_from_sincos(shz_sincosf(angle), shz_sincosf(zero)), 0.0f, 1.0f, 0.0f);
    CHECK_NEAR(shz_vec3_angle_between(v3, v3), 0.0f, 0.0001f);
    CHECK_NEAR(shz_vec_angle_between(v3, v3), 0.0f, 0.0001f);
    FX_CHECK_SAME(3, shz_vec_angles(v3), shz_vec3_angles(v3));

    CHECK_BITS(shz_vec2_cross(shz_vec2_init(1.0f, 0.0f), shz_vec2_init(0.0f, 1.0f)), fx_float_bits(1.0f));
    CHECK_BITS(shz_vec_cross(shz_vec2_init(1.0f, 0.0f), shz_vec2_init(0.0f, 1.0f)), fx_float_bits(1.0f));
    FX_EXPECT3(shz_vec3_cross(shz_vec3_init(1.0f, 0.0f, 0.0f), shz_vec3_init(0.0f, 1.0f, 0.0f)), 0.0f, 0.0f, 1.0f);
    FX_CHECK_SAME(3, shz_vec_cross(shz_vec3_init(1.0f, 0.0f, 0.0f), shz_vec3_init(0.0f, 1.0f, 0.0f)), shz_vec3_init(0.0f, 0.0f, 1.0f));
    CHECK_BITS(shz_vec3_triple(shz_vec3_init(1.0f, 0.0f, 0.0f), shz_vec3_init(0.0f, 1.0f, 0.0f), shz_vec3_init(0.0f, 0.0f, 1.0f)), fx_float_bits(1.0f));
    CHECK_NEAR(shz_vec3_dot(shz_vec3_perp(v3), v3), 0.0f, 0.0001f);
    FX_EXPECT3(shz_vec3_barycenter(shz_vec3_init(0.25f, 0.25f, 0.0f), shz_vec3_fill(0.0f), shz_vec3_init(1.0f, 0.0f, 0.0f), shz_vec3_init(0.0f, 1.0f, 0.0f)), 0.5f, 0.25f, 0.25f);
    shz_vec3_t out1, out2;
    shz_vec3_orthonormalize(shz_vec3_init(1.0f, 0.0f, 0.0f), shz_vec3_init(1.0f, 1.0f, 0.0f), &out1, &out2);
    CHECK_NEAR(shz_vec3_dot(out1, out2), 0.0f, 0.0001f);
    CHECK_NEAR(shz_vec3_magnitude(out2), 1.0f, 0.0001f);
    FX_CHECK_SAME(3, shz_vec3_cubic_hermite(v3, v3, v3, v3, 0.0f), v3);
}

int main(void) {
    shz_guest_require_features();
    static volatile float values[] = { 1.5f, -2.0f, 3.0f, -4.0f };
    static volatile float other[] = { 2.0f, 4.0f, 2.0f, 0.5f };
    static volatile float third[] = { 3.0f, 1.0f, 2.0f, -1.0f };
    volatile float t = 0.25f;
    const shz_vec2_t a2 = shz_vec2_init(values[0], values[1]);
    const shz_vec3_t a3 = shz_vec3_init(values[0], values[1], values[2]);
    const shz_vec4_t a4 = shz_vec4_init(values[0], values[1], values[2], values[3]);
    const shz_vec2_t b2 = shz_vec2_init(other[0], other[1]);
    const shz_vec3_t b3 = shz_vec3_init(other[0], other[1], other[2]);
    const shz_vec4_t b4 = shz_vec4_init(other[0], other[1], other[2], other[3]);
    const shz_vec2_t c2 = shz_vec2_init(third[0], third[1]);
    const shz_vec3_t c3 = shz_vec3_init(third[0], third[1], third[2]);
    const shz_vec4_t c4 = shz_vec4_init(third[0], third[1], third[2], third[3]);

    FX_CHECK_SAME(2, shz_vec2_fill(1.5f), shz_vec2_init(1.5f, 1.5f));
    FX_CHECK_SAME(3, shz_vec3_fill(1.5f), shz_vec3_init(1.5f, 1.5f, 1.5f));
    FX_CHECK_SAME(4, shz_vec4_fill(1.5f), shz_vec4_init(1.5f, 1.5f, 1.5f, 1.5f));
    FX_TEST_COMPONENT(2, a2, b2);
    FX_TEST_COMPONENT(3, a3, b3);
    FX_TEST_COMPONENT(4, a4, b4);
    FX_TEST_BINARY(2, a2, b2, c2, t);
    FX_TEST_BINARY(3, a3, b3, c3, t);
    FX_TEST_BINARY(4, a4, b4, c4, t);
    FX_TEST_GENERIC(2, a2, b2, c2, t);
    FX_TEST_GENERIC(3, a3, b3, c3, t);
    FX_TEST_GENERIC(4, a4, b4, c4, t);
    fx_check_zero();
    fx_check_extensions_and_angles();
    FX_CANARY(a4.w == -4.0f);
    fx_finish();
    return 0;
}
