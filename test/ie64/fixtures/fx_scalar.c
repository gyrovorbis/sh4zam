#include <sh4zam/shz_scalar.h>
#include "fx_check.h"

static volatile float fx_values[] = {
    0.0f, -0.0f, 1.0f, -1.0f, 4.0f, -4.0f, -7.0f, 0.5f,
    -0.125f, 27.0f, -27.0f, 0x1p-126f, -0x1p-149f, 0x1p-149f,
    3.4e38f, 1.0e-37f, 0x1p126f, 1234.5f
};

static volatile int fx_exponents[] = { 0, 1, 2, 3, 5, 8, 13, -1, -3, -8 };

static float fx_from_bits(uint32_t bits) {
    union {
        uint32_t u;
        float f;
    } value = { .u = bits };

    return value.f;
}

static void fx_check_sqrt_runtime(float x) {
    const float got = shz_sqrtf(x);

    if(isnan(x) || isinf(x)) {
        CHECK_NAN(got);
    } else if(x == 0.0f) {
        CHECK_BITS(got, 0x00000000u);
        CHECK_SIGNBIT(got, 0);
    } else if(x < 0.0f) {
        CHECK_NAN(got);
    } else {
        const float want = (1.0f / sqrtf(x)) * x;
        CHECK_BITS(got, fx_float_bits(want));
    }
}

static void fx_check_sqrt(void) {
    for(unsigned i = 0; i < sizeof(fx_values) / sizeof(fx_values[0]); ++i)
        fx_check_sqrt_runtime(fx_values[i]);

    volatile float posinf = INFINITY, neginf = -INFINITY;
    volatile float nan = fx_from_bits(0x7fc12345u);
    fx_check_sqrt_runtime(posinf);
    fx_check_sqrt_runtime(neginf);
    fx_check_sqrt_runtime(nan);
    CHECK_NAN(shz_sqrtf(fx_values[12]));
    CHECK_BITS(shz_sqrtf(fx_values[13]), 0x1a3504f3u);

    /* IE64 uses this software runtime contract for literals too. GNU literal
       folding calls sqrtf directly instead, so the host build skips these
       checks. */
#if defined(__ie64__)
    CHECK_BITS(shz_sqrtf(0.0f), 0x00000000u);
    CHECK_BITS(shz_sqrtf(-0.0f), 0x00000000u);
    CHECK_BITS(shz_sqrtf(4.0f), 0x40000000u);
    CHECK_NAN(shz_sqrtf(-4.0f));
    CHECK_NAN(shz_sqrtf(-7.0f));
    CHECK_NAN(shz_sqrtf(-0x1p-149f));
    CHECK_BITS(shz_sqrtf(0x1p-149f), 0x1a3504f3u);
    CHECK_BITS(shz_sqrtf(0x1p-140f), 0x1c800000u);
    CHECK_NAN(shz_sqrtf(INFINITY));
    CHECK_NAN(shz_sqrtf(-INFINITY));
    CHECK_NAN(shz_sqrtf(NAN));
#endif
    CHECK_NAN(shz_sqrtf(fx_values[6]));
}

static void fx_check_rounding(void) {
    static const float inputs[] = {
        1.8f, -1.8f, 1.5f, -1.5f, 1.4f, -1.4f, 0.0f, -0.0f,
        8388607.5f, -8388607.5f, 3.0e9f, -3.0e9f, 1.0e20f
    };

    for(unsigned i = 0; i < sizeof(inputs) / sizeof(inputs[0]); ++i) {
        volatile float x = inputs[i];
        CHECK_NEAR(shz_floorf(x), (float)floor((double)x), 0.0f);
        CHECK_NEAR(shz_ceilf(x), (float)ceil((double)x), 0.0f);
        CHECK_NEAR(shz_roundf(x), (float)round((double)x), 0.0f);
        CHECK_NEAR(shz_truncf(x), (float)trunc((double)x), 0.0f);
    }
}

static void fx_check_approximations(void) {
    static const float cbrt_inputs[] = {
        27.0f, 1.0f, -27.0f, -0.125f, 3.4e38f, -3.4e38f,
        0x1p126f, 0x1.fffffep125f, 1.0e-37f, -1.0e-37f,
        0x1p-126f, 0x1p-110f, 0x1.fffffep-111f
    };

    for(unsigned i = 0; i < sizeof(cbrt_inputs) / sizeof(cbrt_inputs[0]); ++i) {
        volatile float x = cbrt_inputs[i];
        const double want = cbrt((double)x);
        CHECK_NEAR(shz_cbrtf(x), want, 1.0e-4 * fabs(want));
    }
    CHECK_BITS(shz_cbrtf(fx_values[0]), 0x00000000u);

    static const float sqrt_inputs[] = {
        1.0e-6f, 0.01f, 0.5f, 1.0f, 2.0f, 3.0f, 4.0f, 1234.5f, 333333.33f, 1.0e30f
    };
    for(unsigned i = 0; i < sizeof(sqrt_inputs) / sizeof(sqrt_inputs[0]); ++i) {
        volatile float x = sqrt_inputs[i];
        const float root = (float)sqrt((double)x);
        CHECK_NEAR(shz_inv_sqrtf_fsrra(x), 1.0f / root, 1.0e-5f / root);
        CHECK_NEAR(shz_inv_sqrtf(x), 1.0f / root, 1.0e-5f / root);
        CHECK_NEAR(shz_sqrtf_fsrra(x), root, 1.0e-4f * root);
    }
    CHECK_BITS(shz_inv_sqrtf(fx_values[0]), 0x00000000u);

    static const float log_inputs[] = { 27.0f, 1.1f, 7.324234f, 0.000125f };
    for(unsigned i = 0; i < sizeof(log_inputs) / sizeof(log_inputs[0]); ++i) {
        volatile float x = log_inputs[i];
        const double l2 = log2((double)x);
        const double ln = log((double)x);
        const double l10 = log10((double)x);
        CHECK_NEAR(shz_log2f(x), l2, 0.2 * fabs(l2));
        CHECK_NEAR(shz_logf(x), ln, 0.2 * fabs(ln));
        CHECK_NEAR(shz_log10f(x), l10, 0.2 * fabs(l10));
    }

    /* The runtime approximation is the IE64 reference for both input forms. */
    CHECK_NEAR(shz_log2f(fx_values[2]), 0.0573f, 0.0001f);
#if defined(__ie64__)
    CHECK_NEAR(shz_log2f(1.0f), 0.0573f, 0.0001f);
#endif

    static const float pow_inputs[] = { 0.125f, 1.0f, 3.0f, 10.0f };
    for(unsigned i = 0; i < sizeof(pow_inputs) / sizeof(pow_inputs[0]); ++i) {
        volatile float p = pow_inputs[i];
        const float p2 = (float)pow(2.0, (double)p);
        const float p10 = (float)pow(10.0, (double)p);
        const float ex = (float)exp((double)p);
        CHECK_NEAR(shz_pow2f(p), p2, 0.2f * p2);
        CHECK_NEAR(shz_pow10f(p), p10, 0.2f * p10);
        CHECK_NEAR(shz_expf(p), ex, 0.2f * ex);
        volatile float base = 1.5f;
        const float powered = (float)pow(1.5, (double)p);
        CHECK_NEAR(shz_powf(base, p), powered, 0.2f * powered);
    }

    static const float expm1_inputs[] = { 0.001f, -0.05f, 0.0999f, 0.1f, 0.5f, 1.0f, -1.0f, 3.0f, -3.0f };
    for(unsigned i = 0; i < sizeof(expm1_inputs) / sizeof(expm1_inputs[0]); ++i) {
        volatile float x = expm1_inputs[i];
        const float want = (float)expm1((double)x);
        CHECK_NEAR(shz_expm1f(x), want, 0.2f * fmaxf(1.0f, fabsf(want)));
    }

    static const float log1p_inputs[] = { 1.0e-6f, 1.0e-3f, -1.0e-3f, 0.1f, 0.5f, -0.5f, 3.0f, 9.0f };
    for(unsigned i = 0; i < sizeof(log1p_inputs) / sizeof(log1p_inputs[0]); ++i) {
        volatile float x = log1p_inputs[i];
        const float want = (float)log1p((double)x);
        CHECK_NEAR(shz_log1pf(x), want, 0.2f * fmaxf(1.0f, fabsf(want)));
    }

    static const float erf_inputs[] = { 0.0f, 0.01f, -0.01f, 0.25f, 0.5f, 1.0f, 2.0f, 3.0f, -0.5f, -1.0f, -3.0f };
    for(unsigned i = 0; i < sizeof(erf_inputs) / sizeof(erf_inputs[0]); ++i) {
        volatile float x = erf_inputs[i];
        const float want = (float)erf((double)x);
        CHECK_NEAR(shz_erff(x), want, 0.05f * fmaxf(1.0f, fabsf(want)));
    }
}

static void fx_check_other_scalar(void) {
    volatile float a = -3.0f, b = 12.0f, zero = 0.0f, negzero = -0.0f;
    volatile float x = 5.5f, y = 2.0f;
    CHECK_BITS(shz_fminf(a, b), fx_float_bits(-3.0f));
    CHECK_BITS(shz_fmaxf(a, b), fx_float_bits(12.0f));
    CHECK(shz_equalf(fx_values[2], 1.005f));
    CHECK(!shz_equalf_abs(fx_values[2], 1.02f));
    CHECK(shz_equalf_rel(fx_runtime(1000.0f), 1005.0f));
    CHECK_BITS(shz_clampf(a, zero, fx_values[2]), 0x00000000u);
    CHECK_NEAR(shz_normalizef(b, -12.0f, 24.0f), 2.0f / 3.0f, 1.0e-6f);
    CHECK_NEAR(shz_normalizef_fsrra(b, -12.0f, 24.0f), 2.0f / 3.0f, 1.0e-6f);
    volatile float ten = 10.0f;
    CHECK_BITS(shz_remapf(fx_values[7], zero, ten, 100.0f, 200.0f), fx_float_bits(105.0f));
    CHECK_BITS(shz_remapf_fsrra(fx_values[7], zero, ten, 100.0f, 200.0f), fx_float_bits(105.0f));
    CHECK_NEAR(shz_wrapf(fx_runtime(370.0f), zero, 360.0f), 10.0f, 0.001f);
    CHECK_NEAR(shz_wrapf(-ten, zero, 360.0f), 350.0f, 0.001f);
    CHECK_NEAR(shz_wrapf_fsrra(fx_runtime(370.0f), zero, 360.0f), 10.0f, 0.001f);
    CHECK_BITS(shz_fractf(a), fx_float_bits(0.0f));
    CHECK_BITS(shz_fractf(fx_values[7]), fx_float_bits(0.5f));
    CHECK_BITS(shz_signf(a), fx_float_bits(-1.0f));
    CHECK_BITS(shz_signf(zero), 0x00000000u);
    CHECK_BITS(shz_saturatef(b), fx_float_bits(1.0f));
    CHECK_BITS(shz_fabsf(a), fx_float_bits(3.0f));
    CHECK_BITS(shz_copysignf(a, b), fx_float_bits(3.0f));
    CHECK_BITS(shz_copysignf(a, negzero), fx_float_bits(3.0f));
    CHECK_BITS(shz_fmaf(fx_values[2], y, fx_values[2]), fx_float_bits(3.0f));
    CHECK_BITS(shz_opaquef(a), fx_float_bits(-3.0f));
    CHECK_BITS(shz_fdimf(b, a), fx_float_bits(15.0f));
    CHECK_BITS(shz_fdimf(a, b), 0x00000000u);
    static const volatile float large[] = { 3.0e19f, 4.0e19f };
    CHECK_NEAR(shz_hypotf(-a, fx_values[4]), hypot((double)a, (double)fx_values[4]), 0.0005);
    CHECK_NEAR(shz_hypotf(large[0], large[1]), hypot((double)large[0], (double)large[1]), 5.0e15);
    CHECK_BITS(shz_lerpf(zero, fx_values[3], fx_values[7]), fx_float_bits(-0.5f));
    CHECK_BITS(shz_barycentric_lerpf(10.0f, 20.0f, 30.0f, zero, zero), fx_float_bits(10.0f));
    CHECK_BITS(shz_barycentric_lerpf(10.0f, 20.0f, 30.0f, fx_values[7], fx_values[7]), fx_float_bits(25.0f));

    float root1, root2;
    CHECK(shz_quadratic_roots(fx_values[2], a, y, &root1, &root2));
    CHECK_BITS(root1, fx_float_bits(2.0f));
    CHECK_BITS(root2, fx_float_bits(1.0f));
    CHECK(!shz_quadratic_roots(1.0f, zero, fx_values[2], &root1, &root2));
    CHECK_BITS(root1, 0x00000000u);
    CHECK_BITS(root2, 0x00000000u);

    int seed = 1;
    const float random = shz_randf(&seed);
    CHECK(random >= 0.0f && random < 1.0f);
    const float ranged = shz_randf_range(&seed, -2.0f, 3.0f);
    CHECK(ranged >= -2.0f && ranged < 3.0f);

    CHECK_BITS(shz_stepf(zero, zero), fx_float_bits(1.0f));
    CHECK_BITS(shz_stepf(a, zero), 0x00000000u);
    CHECK_BITS(shz_smoothstepf(fx_values[7], zero, fx_values[2]), fx_float_bits(0.5f));
    CHECK_BITS(shz_smoothstepf_safe(fx_values[7], zero, fx_values[2]), fx_float_bits(0.5f));
    CHECK_BITS(shz_smoothstepf_safe(fx_values[7], fx_values[2], zero), fx_float_bits(0.5f));

    CHECK_BITS(shz_fmodf(x, y), fx_float_bits(1.5f));
    CHECK_BITS(shz_remainderf(x, y), fx_float_bits(-0.5f));
    float quot;
    CHECK_BITS(shz_remquof(-fx_values[6], -a, &quot), fx_float_bits(1.0f));
    CHECK_BITS(quot, fx_float_bits(2.0f));

    CHECK_NEAR(shz_invf(a), 1.0f / -3.0f, 0.001f / 3.0f + 0.0001f);
    CHECK_BITS(shz_invf_fsrra(a), fx_float_bits(1.0f / 3.0f));
    CHECK_NEAR(shz_divf(b, a), -4.0f, 0.0041f);
    CHECK_BITS(shz_divf_fsrra(b, a), fx_float_bits(4.0f));

    CHECK_BITS(shz_dot6f(fx_values[2], y, -a, 4.0f, -5.0f, 6.0f), fx_float_bits(12.0f));
    CHECK_BITS(shz_dot8f(fx_values[2], y, -a, 4.0f, 4.0f, -5.0f, 6.0f, 2.0f), fx_float_bits(20.0f));
    CHECK_BITS(shz_mag_sqr3f(fx_values[2], y, -a), fx_float_bits(14.0f));
    CHECK_BITS(shz_mag_sqr4f(fx_values[2], y, -a, fx_values[4]), fx_float_bits(30.0f));

    for(unsigned i = 0; i < sizeof(fx_exponents) / sizeof(fx_exponents[0]); ++i) {
        volatile float base = 1.5f;
        volatile int n = fx_exponents[i];
        const float want = (float)pow(1.5, (double)n);
        CHECK_NEAR(shz_powif(base, n), want, 1.0e-4f * fmaxf(1.0f, fabsf(want)));
    }
    CHECK_BITS(shz_powif(zero, fx_exponents[0]), fx_float_bits(1.0f));

    static const float logb_inputs[] = { 1.0f, 2.0f, 3.0f, 0.125f, 0.75f, 1000.0f, -5.0f };
    for(unsigned i = 0; i < sizeof(logb_inputs) / sizeof(logb_inputs[0]); ++i) {
        volatile float v = logb_inputs[i];
        CHECK_BITS(shz_logbf(v), fx_float_bits((float)logb((double)v)));
    }

    for(unsigned i = 0; i < 6; ++i) {
        static const int exponents[] = { 0, 1, 2, 10, -3, -20 };
        volatile float base = 1.75f;
        volatile float e = (float)exponents[i];
        const float want = (float)ldexp(1.75, exponents[i]);
        CHECK_NEAR(shz_ldexpf(base, e), want, 0.05f * fmaxf(1.0f, fabsf(want)));
        CHECK_NEAR(shz_scalbnf(base, e), want, 0.05f * fmaxf(1.0f, fabsf(want)));
    }
}

int main(void) {
    shz_guest_require_features();
    fx_check_sqrt();
    fx_check_rounding();
    fx_check_approximations();
    fx_check_other_scalar();
    FX_CANARY(shz_sqrtf(fx_values[4]) == 2.0f);
    fx_finish();
    return 0;
}
