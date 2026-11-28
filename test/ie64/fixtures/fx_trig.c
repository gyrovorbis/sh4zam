#include <sh4zam/shz_trig.h>
#include "fx_check.h"

#define FX_TRIG_ABS 0.0052f

static void fx_check_radians(void) {
    static const float inputs[] = {
        0.0f, SHZ_F_PI_4, SHZ_F_PI_2, 3.0f * SHZ_F_PI_4,
        SHZ_F_PI, 5.0f * SHZ_F_PI_4, 3.0f * SHZ_F_PI_2,
        7.0f * SHZ_F_PI_4, SHZ_F_TAU, -SHZ_F_PI_2, -SHZ_F_PI,
        0.37f, 1.2f, 2.4f, 3.8f, 5.1f, -2.0f, 11.0f
    };

    for(unsigned i = 0; i < sizeof(inputs) / sizeof(inputs[0]); ++i) {
        volatile float x = inputs[i];
        const double s = sin((double)x);
        const double c = cos((double)x);
        const double t = tan((double)x);
        const shz_sincos_t pair = shz_sincosf(x);
        CHECK_NEAR(shz_sinf(x), s, FX_TRIG_ABS);
        CHECK_NEAR(shz_cosf(x), c, FX_TRIG_ABS);
        CHECK_NEAR(pair.sin, s, FX_TRIG_ABS);
        CHECK_NEAR(pair.cos, c, FX_TRIG_ABS);
        /* The single-value forms must return exactly the pair's values. */
        CHECK_BITS(shz_sinf(x), fx_float_bits(pair.sin));
        CHECK_BITS(shz_cosf(x), fx_float_bits(pair.cos));
        CHECK_NEAR(shz_tanf(x), t, FX_TRIG_ABS * fmax(1.0, fabs(t)));
        CHECK_NEAR(shz_sincos_tanf(pair), t, FX_TRIG_ABS * fmax(1.0, fabs(t)));
        CHECK_NEAR(shz_secf(x), 1.0 / c, FX_TRIG_ABS * fmax(1.0, fabs(1.0 / c)));
        CHECK_NEAR(shz_cscf(x), 1.0 / s, FX_TRIG_ABS * fmax(1.0, fabs(1.0 / s)));
        CHECK_NEAR(shz_cotf(x), 1.0 / t, FX_TRIG_ABS * fmax(1.0, fabs(1.0 / t)));
        CHECK_NEAR(shz_sincos_secf(pair), 1.0 / c, FX_TRIG_ABS * fmax(1.0, fabs(1.0 / c)));
        CHECK_NEAR(shz_sincos_cscf(pair), 1.0 / s, FX_TRIG_ABS * fmax(1.0, fabs(1.0 / s)));
        CHECK_NEAR(shz_sincos_cotf(pair), 1.0 / t, FX_TRIG_ABS * fmax(1.0, fabs(1.0 / t)));
    }
}

/* Special values. The sine of a signed zero or a subnormal keeps its bits,
   and its cosine is 1. Infinities and NaN give NaN, and large arguments stay
   within the tolerance. The pair must agree with the single-value forms
   everywhere. */
static void fx_check_special(void) {
    static const float tiny[] = { 0.0f, -0.0f, 0x1p-149f, -0x1p-149f, 0x1p-130f, -0x1p-127f };
    for(unsigned i = 0; i < sizeof(tiny) / sizeof(tiny[0]); ++i) {
        volatile float x = tiny[i];
        const shz_sincos_t pair = shz_sincosf(x);
        CHECK_BITS(shz_sinf(x), fx_float_bits(x));
        CHECK_BITS(pair.sin, fx_float_bits(x));
        CHECK_BITS(shz_cosf(x), 0x3f800000u);
        CHECK_BITS(pair.cos, 0x3f800000u);
    }
    static const float bad[] = { INFINITY, -INFINITY, NAN };
    for(unsigned i = 0; i < sizeof(bad) / sizeof(bad[0]); ++i) {
        volatile float x = bad[i];
        const shz_sincos_t pair = shz_sincosf(x);
        CHECK_NAN(shz_sinf(x));
        CHECK_NAN(shz_cosf(x));
        CHECK_NAN(pair.sin);
        CHECK_NAN(pair.cos);
    }
    static const float large[] = { 1.0e4f, -3.3e4f, 1.0e6f, 8388607.5f, -1.0e7f };
    for(unsigned i = 0; i < sizeof(large) / sizeof(large[0]); ++i) {
        volatile float x = large[i];
        const shz_sincos_t pair = shz_sincosf(x);
        CHECK_NEAR(shz_sinf(x), sin((double)x), FX_TRIG_ABS);
        CHECK_NEAR(shz_cosf(x), cos((double)x), FX_TRIG_ABS);
        CHECK_BITS(shz_sinf(x), fx_float_bits(pair.sin));
        CHECK_BITS(shz_cosf(x), fx_float_bits(pair.cos));
    }
}

static void fx_check_degrees(void) {
    static const float inputs[] = {
        0.0f, 30.0f, 45.0f, 90.0f, 135.0f, 180.0f, 225.0f,
        270.0f, 315.0f, 360.0f, -45.0f, -90.0f, -180.0f, 725.0f
    };

    for(unsigned i = 0; i < sizeof(inputs) / sizeof(inputs[0]); ++i) {
        volatile float d = inputs[i];
        /* Near a pole, use the same binary32 angle conversion as the API. */
        const float radians = SHZ_DEG_TO_RAD(d);
        const double s = sin((double)radians);
        const double c = cos((double)radians);
        const double t = tan((double)radians);
        const shz_sincos_t pair = shz_sincosf_deg(d);
        CHECK_NEAR(shz_sinf_deg(d), s, FX_TRIG_ABS);
        CHECK_NEAR(shz_cosf_deg(d), c, FX_TRIG_ABS);
        CHECK_NEAR(pair.sin, s, FX_TRIG_ABS);
        CHECK_NEAR(pair.cos, c, FX_TRIG_ABS);
        CHECK_BITS(shz_sinf_deg(d), fx_float_bits(pair.sin));
        CHECK_BITS(shz_cosf_deg(d), fx_float_bits(pair.cos));
        CHECK_NEAR(shz_tanf_deg(d), t, FX_TRIG_ABS * fmax(1.0, fabs(t)));
        CHECK_NEAR(shz_secf_deg(d), 1.0 / c, FX_TRIG_ABS * fmax(1.0, fabs(1.0 / c)));
        CHECK_NEAR(shz_cscf_deg(d), 1.0 / s, FX_TRIG_ABS * fmax(1.0, fabs(1.0 / s)));
        CHECK_NEAR(shz_cotf_deg(d), 1.0 / t, FX_TRIG_ABS * fmax(1.0, fabs(1.0 / t)));
    }
}

static void fx_check_u16(void) {
    static const uint16_t inputs[] = {
        0u, 1u, 8192u, 16384u, 24576u, 32768u, 40960u, 49152u, 57344u, 65535u
    };

    for(unsigned i = 0; i < sizeof(inputs) / sizeof(inputs[0]); ++i) {
        volatile uint16_t angle = inputs[i];
        const double radians = (double)angle * 6.28318530717958647692 / 65536.0;
        const shz_sincos_t pair = shz_sincosu16(angle);
        CHECK_NEAR(pair.sin, (float)sin(radians), FX_TRIG_ABS);
        CHECK_NEAR(pair.cos, (float)cos(radians), FX_TRIG_ABS);
    }
}

static void fx_check_inverse(void) {
    static const float unit[] = { -1.0f, -0.75f, -0.3f, 0.0f, 0.5f, 0.99f, 1.0f };
    for(unsigned i = 0; i < sizeof(unit) / sizeof(unit[0]); ++i) {
        volatile float x = unit[i];
        CHECK_NEAR(shz_asinf(x), (float)asin((double)x), SHZ_ASINF_ERROR_MAX);
        CHECK_NEAR(shz_acosf(x), (float)acos((double)x), SHZ_ASINF_ERROR_MAX);
        CHECK_NEAR(shz_atanf_unit(x), (float)atan((double)x), FX_TRIG_ABS);
        CHECK_NEAR(shz_atanf(x), (float)atan((double)x), FX_TRIG_ABS);
    }

    static const float q1[] = { 1.0f, 2.0f, 11.0f };
    for(unsigned i = 0; i < sizeof(q1) / sizeof(q1[0]); ++i) {
        volatile float x = q1[i];
        CHECK_NEAR(shz_atanf_q1(x), (float)atan((double)x), FX_TRIG_ABS);
        CHECK_NEAR(shz_atanf(-x), (float)atan(-(double)x), FX_TRIG_ABS);
        CHECK_NEAR(shz_asecf(x), (float)acos(1.0 / (double)x), SHZ_ASINF_ERROR_MAX);
        CHECK_NEAR(shz_acscf(x), (float)asin(1.0 / (double)x), SHZ_ASINF_ERROR_MAX);
        CHECK_NEAR(shz_acotf(x), (float)atan(1.0 / (double)x), FX_TRIG_ABS);
    }

    static const float points[][2] = {
        { 1.0f, 1.0f }, { 1.0f, -1.0f }, { -1.0f, -1.0f }, { -1.0f, 1.0f },
        { 0.0f, 2.0f }, { 3.0f, 0.0f }, { -3.0f, 0.0f }, { 0.0f, -2.0f },
        { 0.001f, 37.5f }, { -1.0e6f, 0.001f }
    };
    for(unsigned i = 0; i < sizeof(points) / sizeof(points[0]); ++i) {
        volatile float y = points[i][0];
        volatile float x = points[i][1];
        CHECK_NEAR(shz_atan2f(y, x), (float)atan2((double)y, (double)x), SHZ_ATAN2F_ERROR_MAX);
    }
    volatile float zero = 0.0f, negzero = -0.0f;
    CHECK_BITS(shz_atan2f(zero, zero), 0x00000000u);
    CHECK_BITS(shz_atan2f(negzero, negzero), 0x00000000u);
    CHECK(shz_atan2f(negzero, -2.0f) > 0.0f);

    volatile float above = 2.0f, below = -2.0f;
    CHECK_BITS(shz_asinf(above), fx_float_bits(SHZ_F_PI_2));
    CHECK_BITS(shz_asinf(below), fx_float_bits(-SHZ_F_PI_2));
    CHECK_BITS(shz_acosf(above), 0x00000000u);
    CHECK_BITS(shz_acosf(below), fx_float_bits(SHZ_F_PI));
}

static void fx_check_hyperbolic(void) {
    static const float inputs[] = { -1.0f, -0.5f, 0.0f, 0.5f, 1.0f };
    for(unsigned i = 0; i < sizeof(inputs) / sizeof(inputs[0]); ++i) {
        volatile float x = inputs[i];
        const float sh = (float)sinh((double)x);
        const float ch = (float)cosh((double)x);
        const float th = (float)tanh((double)x);
        CHECK_NEAR(shz_sinhf(x), sh, 0.05f * fmaxf(1.0f, fabsf(sh)));
        CHECK_NEAR(shz_coshf(x), ch, 0.05f * fmaxf(1.0f, fabsf(ch)));
        CHECK_NEAR(shz_tanhf(x), th, 0.05f * fmaxf(1.0f, fabsf(th)));
        if(x != 0.0f) {
            CHECK_NEAR(shz_cschf(x), 1.0f / sh, 0.2f * fmaxf(1.0f, fabsf(1.0f / sh)));
            CHECK_NEAR(shz_cothf(x), 1.0f / th, 0.05f * fmaxf(1.0f, fabsf(1.0f / th)));
            CHECK_NEAR(shz_acschf(x), (float)asinh(1.0 / (double)x), 0.05f);
        }
        CHECK_NEAR(shz_sechf(x), 1.0f / ch, 0.07f * fmaxf(1.0f, fabsf(1.0f / ch)));
        CHECK_NEAR(shz_asinhf(x), (float)asinh((double)x), 0.05f);
        volatile float inverse = fabsf(x) + 0.001f;
        if(inverse <= 1.0f)
            CHECK_NEAR(shz_asechf(inverse), (float)acosh(1.0 / (double)inverse), 0.05f);
    }

    static const float acosh_inputs[] = { 1.0f, 1.5430806f, 2.0f };
    for(unsigned i = 0; i < sizeof(acosh_inputs) / sizeof(acosh_inputs[0]); ++i) {
        volatile float x = acosh_inputs[i];
        CHECK_NEAR(shz_acoshf(x), (float)acosh((double)x), 0.05f);
    }

    static const float atanh_inputs[] = { -0.99f, -0.5f, 0.0f, 0.01f, 0.99f };
    for(unsigned i = 0; i < sizeof(atanh_inputs) / sizeof(atanh_inputs[0]); ++i) {
        volatile float x = atanh_inputs[i];
        CHECK_NEAR(shz_atanhf(x), (float)atanh((double)x), 0.05f);
    }

    static const float acoth_inputs[] = { -2.0f, -1.0001f, 1.0001f, 2.0f };
    for(unsigned i = 0; i < sizeof(acoth_inputs) / sizeof(acoth_inputs[0]); ++i) {
        volatile float x = acoth_inputs[i];
        CHECK_NEAR(shz_acothf(x), (float)atanh(1.0 / (double)x), 0.05f);
    }
}

static void fx_check_gamma(void) {
    static const float inputs[] = { 0.5f, 1.0f, 2.0f, 3.5f, 6.0f, 10.0f, 20.0f, -0.5f, -1.5f, -2.5f };
    for(unsigned i = 0; i < sizeof(inputs) / sizeof(inputs[0]); ++i) {
        volatile float x = inputs[i];
        const float lg = (float)lgamma((double)x);
        CHECK_NEAR(shz_lgammaf(x), lg, 0.2f * fmaxf(1.0f, fabsf(lg)));
        if(x <= 5.0f) {
            const float tg = (float)tgamma((double)x);
            CHECK_NEAR(shz_tgammaf(x), tg, 0.2f * fmaxf(1.0f, fabsf(tg)));
        }
    }
}

int main(void) {
    shz_guest_require_features();
    fx_check_radians();
    fx_check_special();
    fx_check_degrees();
    fx_check_u16();
    fx_check_inverse();
    fx_check_hyperbolic();
    fx_check_gamma();
    volatile float zero = 0.0f;
    FX_CANARY(shz_sinf(zero) == 0.0f);
    fx_finish();
    return 0;
}
