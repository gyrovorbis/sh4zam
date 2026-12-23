#include "shz_test_scenario.h"
#include "shz_test.hpp"
#include <sh4zam/shz_trig.hpp>
#include <gimbal/algorithms/gimbal_random.h>
#include <cmath>
#include <numbers>
#include <print>

namespace {
    SHZ_NO_FAST_MATH SHZ_NO_INLINE float ref_sinf(float x) { return ::sinf(x); }
    SHZ_NO_FAST_MATH SHZ_NO_INLINE float ref_cosf(float x) { return ::cosf(x); }
    SHZ_NO_FAST_MATH SHZ_NO_INLINE float ref_tanf(float x) { return ::tanf(x); }

    SHZ_NO_FAST_MATH SHZ_NO_INLINE double u16_to_radians(uint16_t angle) {
        return static_cast<double>(angle) * (2.0 * std::numbers::pi / (UINT16_MAX + 1));
    }

    SHZ_NO_FAST_MATH SHZ_NO_INLINE float ref_sinf_u16(uint16_t angle) {
        return static_cast<float>(std::sin(u16_to_radians(angle)));
    }

    SHZ_NO_FAST_MATH SHZ_NO_INLINE float ref_cosf_u16(uint16_t angle) {
        return static_cast<float>(std::cos(u16_to_radians(angle)));
    }

    SHZ_NO_FAST_MATH SHZ_NO_INLINE float ref_tanf_u16(uint16_t angle) {
        return static_cast<float>(std::tan(u16_to_radians(angle)));
    }
}

#define GBL_SELF_TYPE   shz_trig_test_suite

GBL_TEST_FIXTURE_NONE
GBL_TEST_INIT_NONE
GBL_TEST_FINAL_NONE

#define SHZ_FSCA_ERROR_APPROX 0.0052f

GBL_TEST_CASE(constants)
    GBL_TEST_VERIFY(shz::pi_f   == std::numbers::pi_v<float>);
    GBL_TEST_VERIFY(shz::tau_f  == std::numbers::pi_v<float> * 2.0f);
    GBL_TEST_VERIFY(shz::pi_f_2 == std::numbers::pi_v<float> * 0.5f);
    GBL_TEST_VERIFY(shz::pi_f_4 == std::numbers::pi_v<float> * 0.25f);
GBL_TEST_CASE_END

GBL_TEST_CASE(sincos_from_radians)
    auto test = [&](float radians_) {
        volatile float radians = radians_;
        auto sincos = shz::sincos::from_radians(radians);

        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_CALL([&] GBL_NO_INLINE {
            GBL_CTX_BEGIN(pCtx);
            GBL_TEST_ERRORF(sincos.sinf(),      ref_sinf(radians), SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_ABSOLUTE);
            GBL_TEST_ERRORF(shz::sinf(radians), ref_sinf(radians), SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_ABSOLUTE);
            GBL_TEST_ERRORF(sincos.cosf(),      ref_cosf(radians), SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_ABSOLUTE);
            GBL_CTX_END();
        }());
        GBL_TEST_ERRORF(shz::cosf(radians), ref_cosf(radians), SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_ABSOLUTE);
        GBL_TEST_ERRORF(sincos.tanf(),      ref_tanf(radians), SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_FUZZY);
        GBL_TEST_ERRORF(shz::tanf(radians), ref_tanf(radians), SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_FUZZY);
        GBL_CTX_END();
    };

    GBL_TEST_CALL(test(0.0f));
    GBL_TEST_CALL(test(shz::pi_f));
    GBL_TEST_CALL(test(shz::pi_f * -2.0f));
    GBL_TEST_CALL(test(shz::pi_f * 3.01f / 2.0f));
    GBL_TEST_CALL(test(-shz::pi_f));
    GBL_TEST_CALL(test(-shz::pi_f * -2.777f));
    GBL_TEST_CALL(test(-shz::pi_f * 3.41f / 45.656f));
GBL_TEST_CASE_END

GBL_TEST_CASE(sincos_from_u16)
    auto test = [&](uint16_t angle) {
        const auto  sincos = shz::sincos::from_radians(angle);
        const auto  pair   = shz::sincosu16(angle);
        const float sinr   = ref_sinf_u16(angle);
        const float cosr   = ref_cosf_u16(angle);

        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_ERRORF(sincos.sinf(), sinr, SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_ABSOLUTE);
        GBL_TEST_ERRORF(sincos.cosf(), cosr, SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_ABSOLUTE);
        GBL_TEST_ERRORF(pair.sin,      sinr, SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_ABSOLUTE);
        GBL_TEST_ERRORF(pair.cos,      cosr, SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_ABSOLUTE);
        GBL_CTX_END();
    };

    auto quadrant = [&](uint16_t angle, int sinSign, int cosSign) {
        const auto p = shz::sincos::from_radians(angle);

        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_VERIFY(sinSign > 0? (p.sinf() > 0.0f) : (p.sinf() < 0.0f));
        GBL_TEST_VERIFY(cosSign > 0? (p.cosf() > 0.0f) : (p.cosf() < 0.0f));
        GBL_CTX_END();
    };

    auto sweep = [&]() {
        GBL_CTX_BEGIN(pCtx);
        for(unsigned a = 0; a <= UINT16_MAX; a += 64)
            GBL_TEST_CALL(test(static_cast<uint16_t>(a)));
        GBL_CTX_END();
    };

    GBL_TEST_CALL(test(0));
    GBL_TEST_CALL(test(1));
    GBL_TEST_CALL(test(8192));
    GBL_TEST_CALL(test(16384));
    GBL_TEST_CALL(test(32768));
    GBL_TEST_CALL(test(49152));
    GBL_TEST_CALL(test(65535));

    GBL_TEST_CALL(sweep());

    GBL_TEST_CALL(quadrant( 8192,  1,  1));
    GBL_TEST_CALL(quadrant(24576,  1, -1));
    GBL_TEST_CALL(quadrant(40960, -1, -1));
    GBL_TEST_CALL(quadrant(57344, -1,  1));

    GBL_TEST_VERIFY(shz_equalf(shz::sincos::from_radians(static_cast<uint16_t>(0)).cosf(), 1.0f));
    GBL_TEST_VERIFY(shz_equalf(shz::sincos::from_radians(static_cast<uint16_t>(0)).sinf(), 0.0f));
GBL_TEST_CASE_END

GBL_TEST_CASE(sincos_from_degrees)
    auto test = [&](float radians_) {
        volatile float radians = radians_;
        volatile float degrees = shz::rad_to_deg(radians);
        auto sincos = shz::sincos::from_degrees(degrees);
        auto sincos1 = shz::sincos::from_degrees(degrees + 180.0f);
        auto sincos2 = shz::sincos::from_degrees(degrees + 360.0f);

        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_CALL([&] {
            GBL_CTX_BEGIN(pCtx);
            GBL_TEST_ERRORF(sincos.sinf(),          ref_sinf(radians), SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_ABSOLUTE);
            GBL_TEST_ERRORF(shz::sinf_deg(degrees), ref_sinf(radians), SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_ABSOLUTE);
            GBL_TEST_ERRORF(sincos.cosf(),          ref_cosf(radians), SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_ABSOLUTE);
            GBL_TEST_ERRORF(sincos1.sinf(), ref_sinf(radians + shz::deg_to_rad(180.0f)), SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_ABSOLUTE);
            GBL_TEST_ERRORF(sincos2.sinf(), ref_sinf(radians + shz::deg_to_rad(360.0f)), SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_ABSOLUTE);
            GBL_CTX_END();
        }());
        GBL_TEST_ERRORF(shz::cosf_deg(degrees), ref_cosf(radians), SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_ABSOLUTE);
        GBL_TEST_ERRORF(sincos.tanf(),          ref_tanf(radians), SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_FUZZY);
        GBL_TEST_ERRORF(shz::tanf_deg(degrees), ref_tanf(radians), SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_FUZZY);
        GBL_CTX_END();
    };
    GBL_TEST_CALL(test(0.0f));
    GBL_TEST_CALL(test(shz::pi_f));
    GBL_TEST_CALL(test(shz::pi_f * -2.0f));
    GBL_TEST_CALL(test(shz::pi_f * 3.01f / 2.0f));
    GBL_TEST_CALL(test(-shz::pi_f));
    GBL_TEST_CALL(test(-shz::pi_f * -2.777f));
    GBL_TEST_CALL(test(-shz::pi_f * 3.41f / 45.656f));
GBL_TEST_CASE_END

GBL_TEST_CASE(sinf)
    GBL_TEST_ERRORF(shz::sinf(0.0f), ref_sinf(0.0f), SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_FUZZY);
    GBL_TEST_ERRORF(shz::sinf(11.0f), ref_sinf(11.0f), SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_FUZZY);
    GBL_TEST_ERRORF(shz::sinf(-2.0f), ref_sinf(-2.0f), SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_FUZZY);
    GBL_TEST_VERIFY((benchmark_cmp<float>)("shz::sinf", bench_fn(shz::sinf), "sinf", bench_fn(ref_sinf), gblRandUniform(-shz::pi_f, shz::pi_f)));
GBL_TEST_CASE_END

GBL_TEST_CASE(cosf)
    GBL_TEST_ERRORF(shz::cosf(0.0f), ref_cosf(0.0f), SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_FUZZY);
    GBL_TEST_ERRORF(shz::cosf(11.0f), ref_cosf(11.0f), SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_FUZZY);
    GBL_TEST_ERRORF(shz::cosf(-2.0f), ref_cosf(-2.0f), SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_FUZZY);
    GBL_TEST_VERIFY((benchmark_cmp<float>)("shz::cosf", bench_fn(shz::cosf), "cosf", bench_fn(ref_cosf), gblRandUniform(-shz::pi_f, shz::pi_f)));
GBL_TEST_CASE_END

GBL_TEST_CASE(sin_u16)
    for(unsigned a = 0; a <= UINT16_MAX; a += 64)
        GBL_TEST_ERRORF(shz::sin_u16(volatile_cast(static_cast<uint16_t>(a))), ref_sinf_u16(static_cast<uint16_t>(a)),
                        SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_ABSOLUTE);

    for(uint16_t a : { uint16_t{1}, uint16_t{16384}, uint16_t{32768}, uint16_t{49152}, uint16_t{65535} })
        GBL_TEST_ERRORF(shz::sin_u16(volatile_cast(a)), ref_sinf_u16(a), SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_ABSOLUTE);

    GBL_TEST_VERIFY((benchmark_cmp<float>)("shz::sin_u16", bench_fn(shz::sin_u16), "sinf", [](uint16_t a) { return ref_sinf(static_cast<float>(a) * (SHZ_F_TAU / 65536.0f)); }, uint16_t{0x1234}));
GBL_TEST_CASE_END

GBL_TEST_CASE(cos_u16)
    for(unsigned a = 0; a <= UINT16_MAX; a += 64)
        GBL_TEST_ERRORF(shz::cos_u16(volatile_cast(static_cast<uint16_t>(a))), ref_cosf_u16(static_cast<uint16_t>(a)),
                        SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_ABSOLUTE);

    for(uint16_t a : { uint16_t{1}, uint16_t{16384}, uint16_t{32768}, uint16_t{49152}, uint16_t{65535} })
        GBL_TEST_ERRORF(shz::cos_u16(volatile_cast(a)), ref_cosf_u16(a), SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_ABSOLUTE);

    GBL_TEST_VERIFY((benchmark_cmp<float>)("shz::cos_u16", bench_fn(shz::cos_u16), "cosf", [](uint16_t a) { return ref_cosf(static_cast<float>(a) * (SHZ_F_TAU / 65536.0f)); }, uint16_t{0x1234}));
GBL_TEST_CASE_END

GBL_TEST_CASE(tan_u16)
    for(unsigned a = 0; a <= UINT16_MAX; a += 64) {
        if((a & 0x7fff) >= 15360 && (a & 0x7fff) <= 17408)
            continue;

        GBL_TEST_ERRORF(shz::tan_u16(volatile_cast(static_cast<uint16_t>(a))), ref_tanf_u16(static_cast<uint16_t>(a)),
                        SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_FUZZY);
    }

    for(uint16_t a : { uint16_t{1}, uint16_t{8192}, uint16_t{32768}, uint16_t{40960}, uint16_t{65535} })
        GBL_TEST_ERRORF(shz::tan_u16(volatile_cast(a)), ref_tanf_u16(a), SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_FUZZY);

    GBL_TEST_VERIFY((benchmark_cmp<float>)("shz::tan_u16", bench_fn(shz::tan_u16), "tanf", [](uint16_t a) { return ref_tanf(static_cast<float>(a) * (SHZ_F_TAU / 65536.0f)); }, uint16_t{0x1234}));
GBL_TEST_CASE_END

GBL_TEST_CASE(atanf)
    GBL_TEST_ERRORF(shz_atanf(0.0f), atanf(0.0f), SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_FUZZY);
    GBL_TEST_ERRORF(shz_atanf(11.0f), atanf(11.0f), SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_FUZZY);
    GBL_TEST_ERRORF(shz_atanf(-2.0f), atanf(-2.0f), SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_FUZZY);
    GBL_TEST_VERIFY((benchmark_cmp<float>)("shz::atanf", bench_fn(shz::atanf), "atanf", bench_fn(atanf), gblRandUniform(-shz::pi_f, shz::pi_f)));
GBL_TEST_CASE_END

GBL_TEST_CASE(asinf)
    auto asinf_within = [](float actual, float x, float epsilon) SHZ_NO_FAST_MATH SHZ_NO_INLINE {
        return std::fabs(static_cast<double>(actual) - std::asin(static_cast<double>(x))) <= epsilon;
    };

    GBL_TEST_ERRORF(shz_asinf(0.0f), asinf(0.0f), SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_FUZZY);
    GBL_TEST_ERRORF(shz_asinf(0.5f), asinf(0.5f), SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_FUZZY);
    GBL_TEST_ERRORF(shz_asinf(-0.75f), asinf(-0.75f), SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_FUZZY);

    // Arguments beyond the domain clamp to the end values rather than returning NaN.
    GBL_TEST_VERIFY(shz_asinf(11.0f) ==  SHZ_F_PI_2);
    GBL_TEST_VERIFY(shz_asinf(-2.0f) == -SHZ_F_PI_2);

    GBL_TEST_CALL([&] GBL_NO_INLINE {
        GBL_CTX_BEGIN(pCtx);
        for(float v : unit_domain) {
            const float actual = shz::asinf(volatile_cast(v));
            GBL_TEST_VERIFY(asinf_within(actual, v, SHZ_ASINF_ERROR_MAX));
        }

        for(int i = -1000; i <= 1000; ++i) {
            const float v      = static_cast<float>(i) / 1000.0f;
            const float actual = shz::asinf(volatile_cast(v));
            GBL_TEST_VERIFY(asinf_within(actual, v, SHZ_ASINF_ERROR_MAX));
        }

        GBL_TEST_VERIFY(shz::asinf(volatile_cast( 0.0f))       ==  0.0f);
        GBL_TEST_VERIFY(shz::asinf(volatile_cast( 1.0000001f)) ==  SHZ_F_PI_2);
        GBL_TEST_VERIFY(shz::asinf(volatile_cast(-1.0000001f)) == -SHZ_F_PI_2);
        GBL_TEST_VERIFY(shz::asinf(volatile_cast( 11.0f))      ==  SHZ_F_PI_2);
        GBL_TEST_VERIFY(shz::asinf(volatile_cast(-2.0f))       == -SHZ_F_PI_2);
        GBL_TEST_VERIFY(shz::asinf(volatile_cast(-0.3f))       == -shz::asinf(volatile_cast(0.3f)));
        GBL_CTX_END();
    }());

    GBL_TEST_VERIFY((benchmark_cmp<float>)("shz::asinf", bench_fn(shz::asinf), "asinf", bench_fn(asinf), gblRandUniform(-shz::pi_f, shz::pi_f)));
    GBL_TEST_VERIFY((benchmark_cmp<float>)("shz::asinf (|x| < 1)", bench_fn(shz::asinf), "asinf", bench_fn(asinf), gblRandUniform(-0.99f, 0.99f)));
GBL_TEST_CASE_END

GBL_TEST_CASE(acosf)
    auto acosf_within = [](float actual, float x, float epsilon) SHZ_NO_FAST_MATH SHZ_NO_INLINE {
        return std::fabs(static_cast<double>(actual) - std::acos(static_cast<double>(x))) <= epsilon;
    };

    GBL_TEST_ERRORF(shz_acosf(0.0f), acosf(0.0f), SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_FUZZY);
    GBL_TEST_ERRORF(shz_acosf(0.5f), acosf(0.5f), SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_FUZZY);
    GBL_TEST_ERRORF(shz_acosf(-0.75f), acosf(-0.75f), SHZ_FSCA_ERROR_APPROX, GBL_TEST_ERROR_FUZZY);

    // Arguments beyond the domain clamp to the end values rather than returning NaN.
    GBL_TEST_VERIFY(shz_acosf(11.0f) == 0.0f);
    GBL_TEST_VERIFY(acosf_within(shz_acosf(-2.0f), -1.0f, 1.0e-6f));

    GBL_TEST_CALL([&] GBL_NO_INLINE {
        GBL_CTX_BEGIN(pCtx);
        for(float v : unit_domain) {
            const float actual = shz::acosf(volatile_cast(v));
            GBL_TEST_VERIFY(acosf_within(actual, v, SHZ_ASINF_ERROR_MAX));
        }

        for(int i = -1000; i <= 1000; ++i) {
            const float v      = static_cast<float>(i) / 1000.0f;
            const float actual = shz::acosf(volatile_cast(v));
            GBL_TEST_VERIFY(acosf_within(actual, v, SHZ_ASINF_ERROR_MAX));
        }

        GBL_TEST_VERIFY(shz::acosf(volatile_cast( 1.0000001f)) == 0.0f);
        GBL_TEST_VERIFY(shz::acosf(volatile_cast(-1.0000001f)) == SHZ_F_PI);
        GBL_TEST_VERIFY(shz::acosf(volatile_cast( 11.0f))      == 0.0f);
        GBL_TEST_VERIFY(shz::acosf(volatile_cast(-2.0f))       == SHZ_F_PI);
        GBL_CTX_END();
    }());

    GBL_TEST_VERIFY((benchmark_cmp<float>)("shz::acosf", bench_fn(shz::acosf), "acosf", bench_fn(acosf), gblRandUniform(-shz::pi_f, shz::pi_f)));
    GBL_TEST_VERIFY((benchmark_cmp<float>)("shz::acosf (|x| < 1)", bench_fn(shz::acosf), "acosf", bench_fn(acosf), gblRandUniform(-0.99f, 0.99f)));
GBL_TEST_CASE_END

GBL_TEST_CASE(atan2f)
    auto atan2f_within = [](float actual, float y, float x, float epsilon) SHZ_NO_FAST_MATH SHZ_NO_INLINE {
        const double error = std::fabs(static_cast<double>(actual) -
                                       std::atan2(static_cast<double>(y), static_cast<double>(x)));

        return ((error > std::numbers::pi)? std::fabs(error - 2.0 * std::numbers::pi) : error) <= epsilon;
    };

    auto atan2f_point = [](float magnitude, int i, int count, float* y, float* x) SHZ_NO_FAST_MATH SHZ_NO_INLINE {
        const double theta = (i + 0.25) * (2.0 * std::numbers::pi / count);

        *x = static_cast<float>(magnitude * std::cos(theta));
        *y = static_cast<float>(magnitude * std::sin(theta));
    };

    GBL_TEST_VERIFY(atan2f_within(shz_atan2f(1.0f, 1.0f), 1.0f, 1.0f, 1.0e-6f));

    GBL_TEST_CALL([&] GBL_NO_INLINE {
        GBL_CTX_BEGIN(pCtx);
        // Directions all the way around the circle, at several magnitudes.
        for(float magnitude : { 1.0e-3f, 1.0f, 37.5f, 1.0e6f }) {
            for(int i = 0; i < 720; ++i) {
                float x;
                float y;
                atan2f_point(magnitude, i, 720, &y, &x);

                const float actual = shz::atan2f(volatile_cast(y), volatile_cast(x));

                GBL_TEST_VERIFY(atan2f_within(actual, y, x, SHZ_ATAN2F_ERROR_MAX));
                GBL_TEST_VERIFY((actual < 0.0f) == (y < 0.0f));
            }
        }
        GBL_CTX_END();
    }());

    // The polynomial has no error of its own on the axes, whatever SHZ_ATAN2F_TERMS is.
    GBL_TEST_VERIFY(atan2f_within(shz::atan2f(volatile_cast( 0.0f), volatile_cast( 2.0f)),  0.0f,  2.0f, 6.0e-7f));
    GBL_TEST_VERIFY(atan2f_within(shz::atan2f(volatile_cast( 3.0f), volatile_cast( 0.0f)),  3.0f,  0.0f, 6.0e-7f));
    GBL_TEST_VERIFY(atan2f_within(shz::atan2f(volatile_cast(-3.0f), volatile_cast( 0.0f)), -3.0f,  0.0f, 6.0e-7f));
    GBL_TEST_VERIFY(atan2f_within(shz::atan2f(volatile_cast( 0.0f), volatile_cast(-2.0f)),  0.0f, -2.0f, 6.0e-7f));

    // The zero vector, and a zero y of either sign counting as positive.
    GBL_TEST_VERIFY(shz::atan2f(volatile_cast( 0.0f), volatile_cast( 0.0f)) == 0.0f);
    GBL_TEST_VERIFY(shz::atan2f(volatile_cast(-0.0f), volatile_cast(-0.0f)) == 0.0f);
    GBL_TEST_VERIFY(shz::atan2f(volatile_cast(-0.0f), volatile_cast(-2.0f)) >  0.0f);

    GBL_TEST_VERIFY((benchmark_cmp<float>)("shz::atan2f", bench_fn(shz::atan2f), "atan2f", bench_fn(atan2f),
                                           gblRandUniform(-shz::pi_f, shz::pi_f), gblRandUniform(-shz::pi_f, shz::pi_f)));
GBL_TEST_CASE_END

GBL_TEST_CASE(sinhf)
    for(auto v : std::array<float, 3>{ 0.0f, 1.0f, -1.0f }) {
        GBL_TEST_ERRORF(shz::sinhf(v), sinhf(v), 0.05f, GBL_TEST_ERROR_FUZZY);
        auto vv = static_cast<volatile float>(v);
        GBL_TEST_ERRORF(shz::sinhf(vv), sinhf(vv), 0.05f, GBL_TEST_ERROR_FUZZY);
    }

    GBL_TEST_VERIFY((benchmark_cmp<float>)("shz::sinhf", bench_fn(shz::sinhf), "sinhf", bench_fn(sinhf), static_cast<float volatile>(-1.0f)));
GBL_TEST_CASE_END

GBL_TEST_CASE(coshf)
    for(auto v : std::array<float, 3>{ 0.0f, 1.0f, -1.0f }) {
        GBL_TEST_ERRORF(shz::coshf(v), coshf(v), 0.05f, GBL_TEST_ERROR_FUZZY);
        auto vv = static_cast<volatile float>(v);
        GBL_TEST_ERRORF(shz::coshf(vv), coshf(vv), 0.05f, GBL_TEST_ERROR_FUZZY);
    }

    GBL_TEST_VERIFY((benchmark_cmp<float>)("shz::coshf", bench_fn(shz::coshf), "coshf", bench_fn(coshf), static_cast<float volatile>(-1.0f)));
GBL_TEST_CASE_END

GBL_TEST_CASE(tanhf)
    for(auto v : std::array<float, 3>{ 0.0f, 1.0f, -1.0f }) {
        GBL_TEST_VERIFY(shz_equalf(shz_tanhf(v), tanhf(v)));
        //GBL_TEST_ERRORF(shz::tanhf(v), tanhf(v), 0.05f, GBL_TEST_ERROR_FUZZY);
        auto vv = static_cast<volatile float>(v);
        GBL_TEST_VERIFY(shz_equalf(shz_tanhf(vv), tanhf(vv)));
        //GBL_TEST_ERRORF(shz::tanhf(vv), tanhf(vv), 0.05f, GBL_TEST_ERROR_FUZZY);
    }

    GBL_TEST_VERIFY((benchmark_cmp<float>)("shz::tanhf", bench_fn(shz::tanhf), "tanhf", bench_fn(tanhf), static_cast<float volatile>(-1.0f)));
GBL_TEST_CASE_END

GBL_TEST_CASE(cschf)
    for(float v : { 0.5f, 1.0f, -1.0f }) {
        GBL_TEST_ERRORF(shz::cschf(v),                1.0f / sinhf(v), 0.2f, GBL_TEST_ERROR_FUZZY);
        GBL_TEST_ERRORF(shz::cschf(volatile_cast(v)), 1.0f / sinhf(v), 0.2f, GBL_TEST_ERROR_FUZZY);
    }

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::cschf", bench_fn(shz::cschf),
                               "1.0f / sinhf", [](float value) { return 1.0f / sinhf(value); },
                               -1.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(sechf)
    for(float v : { 0.1f, 1.0f, -1.0f }) {
        GBL_TEST_ERRORF(shz::sechf(v),                1.0f / coshf(v), 0.07f, GBL_TEST_ERROR_FUZZY);
        GBL_TEST_ERRORF(shz::sechf(volatile_cast(v)), 1.0f / coshf(v), 0.07f, GBL_TEST_ERROR_FUZZY);
    }

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::sechf", bench_fn(shz::sechf),
                               "1.0f / coshf", [](float value) { return 1.0f / coshf(value); },
                               -1.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(cothf)
    for(float v : { 1.0f, -1.0f }) {
        GBL_TEST_ERRORF(shz::cothf(v),                1.0f / tanhf(v), 0.05f, GBL_TEST_ERROR_ABSOLUTE);
        GBL_TEST_ERRORF(shz::cothf(volatile_cast(v)), 1.0f / tanhf(v), 0.05f, GBL_TEST_ERROR_ABSOLUTE);
    }

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::cothf", bench_fn(shz::cothf),
                               "1.0f / tanhf", [](float value) { return 1.0f / tanhf(value); },
                               -1.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(asinhf)
    for(float v : { 0.0f, 1.0f, -1.0f }) {
        GBL_TEST_ERRORF(shz::asinhf(v),                asinhf(v), 0.05f, GBL_TEST_ERROR_ABSOLUTE);
        GBL_TEST_ERRORF(shz::asinhf(volatile_cast(v)), asinhf(v), 0.05f, GBL_TEST_ERROR_ABSOLUTE);
    }

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::asinhf", bench_fn(shz::asinhf),
                               "asinhf", [](float value) { return asinhf(value); },
                               1.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(acoshf)
    for(float v : { 1.0f, 1.5430806f, 2.0f }) {
        GBL_TEST_ERRORF(shz::acoshf(v),                acoshf(v), 0.05f, GBL_TEST_ERROR_ABSOLUTE);
        GBL_TEST_ERRORF(shz::acoshf(volatile_cast(v)), acoshf(v), 0.05f, GBL_TEST_ERROR_ABSOLUTE);
    }

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::acoshf", bench_fn(shz::acoshf),
                               "acoshf", [](float value) { return acoshf(value); },
                               2.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(atanhf)
    for(float v : { 0.01f, 0.99f, -0.99f }) {
        GBL_TEST_ERRORF(shz::atanhf(v),                atanhf(v), 0.05f, GBL_TEST_ERROR_ABSOLUTE);
        GBL_TEST_ERRORF(shz::atanhf(volatile_cast(v)), atanhf(v), 0.05f, GBL_TEST_ERROR_ABSOLUTE);
    }

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::atanhf", bench_fn(shz::atanhf),
                               "atanhf", [](float value) { return atanhf(value); },
                               0.99f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(acschf)
    for(float v : { 1.0f, 5.5f, -1.0f }) {
        GBL_TEST_ERRORF(shz::acschf(v),                asinhf(1.0f / v), 0.05f, GBL_TEST_ERROR_ABSOLUTE);
        GBL_TEST_ERRORF(shz::acschf(volatile_cast(v)), asinhf(1.0f / v), 0.05f, GBL_TEST_ERROR_ABSOLUTE);
    }

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::acschf", bench_fn(shz::acschf),
                               "asinhf(1.0f / x)", [](float value) { return asinhf(1.0f / value); },
                               5.5f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(asechf)
    for(float v : { 1.0f, 0.5f, 0.001f }) {
        GBL_TEST_ERRORF(shz::asechf(v),                acoshf(1.0f / v), 0.05f, GBL_TEST_ERROR_ABSOLUTE);
        GBL_TEST_ERRORF(shz::asechf(volatile_cast(v)), acoshf(1.0f / v), 0.05f, GBL_TEST_ERROR_ABSOLUTE);
    }

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::asechf", bench_fn(shz::asechf),
                               "acoshf(1.0f / x)", [](float value) { return acoshf(1.0f / value); },
                               0.5f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(acothf)
    for(float v : { 2.0f, -2.0f, 1.0001f }) {
        GBL_TEST_ERRORF(shz::acothf(v),                atanhf(1.0f / v), 0.05f, GBL_TEST_ERROR_ABSOLUTE);
        GBL_TEST_ERRORF(shz::acothf(volatile_cast(v)), atanhf(1.0f / v), 0.05f, GBL_TEST_ERROR_ABSOLUTE);
    }

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::acothf", bench_fn(shz::acothf),
                               "atanhf(1.0f / x)", [](float value) { return atanhf(1.0f / value); },
                               2.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(lgammaf)
    auto ref_lgammaf = [](float x) SHZ_NO_FAST_MATH SHZ_NO_INLINE {
        return static_cast<float>(std::lgamma(static_cast<double>(x)));
    };

    for(float x : { 0.5f, 1.0f, 2.0f, 3.5f, 6.0f, 10.0f, 20.0f, -0.5f, -1.5f, -2.5f })
        GBL_TEST_ERRORF(shz::lgammaf(volatile_cast(x)), ref_lgammaf(x), 0.2f, GBL_TEST_ERROR_FUZZY);

    GBL_TEST_VERIFY((benchmark_cmp<float>)("shz::lgammaf", bench_fn(shz::lgammaf), "lgammaf", bench_fn(lgammaf), 3.5f));
    GBL_TEST_VERIFY((benchmark_cmp<float>)("shz::lgammaf (x < 0)", bench_fn(shz::lgammaf), "lgammaf", bench_fn(lgammaf), -2.5f));
GBL_TEST_CASE_END

GBL_TEST_CASE(tgammaf)
    auto ref_tgammaf = [](float x) SHZ_NO_FAST_MATH SHZ_NO_INLINE {
        return static_cast<float>(std::tgamma(static_cast<double>(x)));
    };

    for(float x : { 0.5f, 1.0f, 2.0f, 3.5f, 5.0f, -0.5f, -1.5f, -2.5f })
        GBL_TEST_ERRORF(shz::tgammaf(volatile_cast(x)), ref_tgammaf(x), 0.2f, GBL_TEST_ERROR_FUZZY);

    GBL_TEST_VERIFY((benchmark_cmp<float>)("shz::tgammaf", bench_fn(shz::tgammaf), "tgammaf", bench_fn(tgammaf), 3.5f));
    GBL_TEST_VERIFY((benchmark_cmp<float>)("shz::tgammaf (x < 0)", bench_fn(shz::tgammaf), "tgammaf", bench_fn(tgammaf), -2.5f));
GBL_TEST_CASE_END

GBL_TEST_REGISTER(constants,
                  sincos_from_radians,
                  sincos_from_degrees,
                  sincos_from_u16,
                  sinf,
                  cosf,
                  sin_u16,
                  cos_u16,
                  tan_u16,
                  atanf,
                  asinf,
                  acosf,
                  atan2f,
                  sinhf,
                  coshf,
                  tanhf,
                  cschf,
                  sechf,
                  cothf,
                  asinhf,
                  acoshf,
                  atanhf,
                  acschf,
                  asechf,
                  acothf,
                  lgammaf,
                  tgammaf)