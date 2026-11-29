#include "shz_test_scenario.h"
#include "shz_test.hpp"
#include "sh4zam/shz_scalar.hpp"

#include <cglm/cglm.h>

#include <print>
#include <array>
#include <climits>
#include <cfloat>
#include <cmath>

#define GBL_SELF_TYPE shz_scalar_test_suite

GBL_TEST_FIXTURE_NONE
GBL_TEST_INIT_NONE
GBL_TEST_FINAL_NONE

GBL_TEST_CASE(min)
    GBL_TEST_VERIFY((shz::fminf(-3.0f, 12.0f)) == -3.0f);
    GBL_TEST_VERIFY((shz::fminf(8, 8)) == 8);

    // Arguments the compiler cannot fold, in either order.
    {
        volatile float low = -3.0f, high = 12.0f;

        GBL_TEST_VERIFY(shz::fminf(low, high) == -3.0f);
        GBL_TEST_VERIFY(shz::fminf(high, low) == -3.0f);
    }
GBL_TEST_CASE_END

GBL_TEST_CASE(max)
    GBL_TEST_VERIFY(shz::fmaxf(-3.0f, 12.0f) == 12.0f);
    GBL_TEST_VERIFY(shz::fmaxf(8, 8) == 8);

    // Arguments the compiler cannot fold, in either order.
    {
        volatile float low = -3.0f, high = 12.0f;

        GBL_TEST_VERIFY(shz::fmaxf(low, high) == 12.0f);
        GBL_TEST_VERIFY(shz::fmaxf(high, low) == 12.0f);
    }
GBL_TEST_CASE_END

GBL_TEST_CASE(clamp)
    GBL_TEST_VERIFY(shz::clampf(-3.0f, 0.0f, 1.0f) == 0.0f);
    GBL_TEST_VERIFY(shz::clampf(12, -13, 33) == 12);
GBL_TEST_CASE_END

GBL_TEST_CASE(norm)
    GBL_TEST_COMPARE(shz::normalizef(-3.0f, 0.0f, 1.0f), -3.0f);
    GBL_TEST_VERIFY(shz::equalf(shz::normalizef(12.0f, -12.0f, 24.0f), 0.66666666666f));
GBL_TEST_CASE_END

GBL_TEST_CASE(floorf)
    auto test = [&](float value_, float expected) {
        volatile float value = value_;
        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_VERIFY(shz::floorf(value) == expected);
        GBL_CTX_END();
    };

    GBL_TEST_CALL(test( 1.8f,  1.0f));
    GBL_TEST_CALL(test( 1.3f,  1.0f));
    GBL_TEST_CALL(test( 0.8f,  0.0f));
    GBL_TEST_CALL(test( 0.3f,  0.0f));
    GBL_TEST_CALL(test( 0.0f,  0.0f));
    GBL_TEST_CALL(test(-0.3f, -1.0f));
    GBL_TEST_CALL(test(-0.8f, -1.0f));
    GBL_TEST_CALL(test(-1.3f, -2.0f));
    GBL_TEST_CALL(test(-1.8f, -2.0f));

    GBL_TEST_COMPARE(shz::floorf(-3.0f), -3.0f);

    GBL_TEST_CALL(test( 3.0e9f,       3.0e9f));
    GBL_TEST_CALL(test(-3.0e9f,      -3.0e9f));
    GBL_TEST_CALL(test( 1.0e20f,      1.0e20f));
    GBL_TEST_CALL(test(-1.0e20f,     -1.0e20f));
    GBL_TEST_CALL(test( 8388607.5f,   8388607.0f));
    GBL_TEST_CALL(test(-8388607.5f,  -8388608.0f));
    GBL_TEST_CALL(test( 3.4e38f,      3.4e38f));

    {
        volatile float value = -0.8f;
        GBL_TEST_VERIFY(
            (benchmark_cmp<float>)(
                "shz::floorf", bench_fn(shz::floorf),
                "floorf", bench_fn(floorf), value
            )
        );
    }
GBL_TEST_CASE_END

GBL_TEST_CASE(ceilf)
    auto test = [&](float value_, float expected) {
        volatile float value = value_;
        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_VERIFY(shz::ceilf(value) == expected);
        GBL_CTX_END();
    };

    GBL_TEST_CALL(test( 1.8f,  2.0f));
    GBL_TEST_CALL(test( 1.3f,  2.0f));
    GBL_TEST_CALL(test( 0.8f,  1.0f));
    GBL_TEST_CALL(test( 0.3f,  1.0f));
    GBL_TEST_CALL(test( 0.0f,  0.0f));
    GBL_TEST_CALL(test(-0.3f,  0.0f));
    GBL_TEST_CALL(test(-0.8f,  0.0f));
    GBL_TEST_CALL(test(-1.3f, -1.0f));
    GBL_TEST_CALL(test(-1.8f, -1.0f));

    GBL_TEST_COMPARE(shz::ceilf(-3.0f), -3.0f);

    GBL_TEST_CALL(test( 3.0e9f,       3.0e9f));
    GBL_TEST_CALL(test(-3.0e9f,      -3.0e9f));
    GBL_TEST_CALL(test( 1.0e20f,      1.0e20f));
    GBL_TEST_CALL(test(-1.0e20f,     -1.0e20f));
    GBL_TEST_CALL(test( 8388607.5f,   8388608.0f));
    GBL_TEST_CALL(test(-8388607.5f,  -8388607.0f));
    GBL_TEST_CALL(test(-3.4e38f,     -3.4e38f));

    {
        volatile float value = 99.0f;
        GBL_TEST_VERIFY(
            (benchmark_cmp<float>)(
                "shz::ceilf", bench_fn(shz::ceilf),
                "ceilf", bench_fn(ceilf), value
            )
        );
    }
GBL_TEST_CASE_END

GBL_TEST_CASE(truncf)
    auto test = [&](float value_, float expected) {
        volatile float value = value_;
        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_VERIFY(shz::truncf(value) == expected);
        GBL_CTX_END();
    };

    GBL_TEST_CALL(test( 1.8f,         1.0f));
    GBL_TEST_CALL(test(-1.8f,        -1.0f));
    GBL_TEST_CALL(test( 0.3f,         0.0f));
    GBL_TEST_CALL(test( 8388607.5f,   8388607.0f));
    GBL_TEST_CALL(test(-8388607.5f,  -8388607.0f));
    GBL_TEST_CALL(test( 2147483648.0f, 2147483648.0f));
    GBL_TEST_CALL(test(-2147483904.0f,-2147483904.0f));
    GBL_TEST_CALL(test( 3.0e9f,       3.0e9f));
    GBL_TEST_CALL(test(-1.0e20f,     -1.0e20f));
    GBL_TEST_CALL(test( 3.4e38f,      3.4e38f));

    {
        volatile float value = -1234.567f;
        GBL_TEST_VERIFY(
            (benchmark_cmp<float>)(
                "shz::truncf", bench_fn(shz::truncf),
                "truncf", bench_fn(truncf), value
            )
        );
    }
    {
        volatile float value = 3.0e9f;
        GBL_TEST_VERIFY(
            (benchmark_cmp<float>)(
                "shz::truncf (|x| >= 2^23)", bench_fn(shz::truncf),
                "truncf", bench_fn(truncf), value
            )
        );
    }
GBL_TEST_CASE_END

GBL_TEST_CASE(roundf)
    auto test = [&](float value_, float expected) {
        volatile float value = value_;
        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_VERIFY(shz::roundf(value) == expected);
        GBL_CTX_END();
    };

    GBL_TEST_CALL(test( 1.5f,         2.0f));
    GBL_TEST_CALL(test(-1.5f,        -2.0f));
    GBL_TEST_CALL(test( 1.4f,         1.0f));
    GBL_TEST_CALL(test(-1.4f,        -1.0f));
    GBL_TEST_CALL(test( 8388607.5f,   8388608.0f));
    GBL_TEST_CALL(test(-8388607.5f,  -8388608.0f));
    GBL_TEST_CALL(test( 3.0e9f,       3.0e9f));
    GBL_TEST_CALL(test(-3.0e9f,      -3.0e9f));
    GBL_TEST_CALL(test( 1.0e20f,      1.0e20f));

    {
        volatile float value = -1234.567f;
        GBL_TEST_VERIFY(
            (benchmark_cmp<float>)(
                "shz::roundf", bench_fn(shz::roundf),
                "roundf", bench_fn(roundf), value
            )
        );
    }
    {
        volatile float value = -3.0e9f;
        GBL_TEST_VERIFY(
            (benchmark_cmp<float>)(
                "shz::roundf (|x| >= 2^23)", bench_fn(shz::roundf),
                "roundf", bench_fn(roundf), value
            )
        );
    }
GBL_TEST_CASE_END

GBL_TEST_CASE(fmacf)
    GBL_TEST_VERIFY(shz::fmaf(1.0f,  2.0f,  3.0f) ==  5.0f);
    GBL_TEST_VERIFY(shz::fmaf(0.0f,  1.0f,  4.0f) ==  4.0f);
    GBL_TEST_VERIFY(shz::fmaf(3.0f, -1.0f, -5.0f) == -8.0f);
GBL_TEST_CASE_END

GBL_TEST_CASE(lerpf)
    GBL_TEST_VERIFY(shz::lerpf(0.0f,    1.0f, 0.5f) ==   0.5f);
    GBL_TEST_VERIFY(shz::lerpf(0.0f,    0.0f, 1.0f) ==   0.0f);
    GBL_TEST_VERIFY(shz::lerpf(1.0f,   -1.0f, 0.5f) ==   0.0f);
    GBL_TEST_VERIFY(shz::lerpf(-12.0f, 33.0f, 1.0f) ==  33.0f);
    GBL_TEST_VERIFY(shz::lerpf(12.0f, -33.0f, 1.0f) == -33.0f);
GBL_TEST_CASE_END

GBL_TEST_CASE(barycentric_lerpf)
    // A: u=0, v=0, w=1 -> should return 'a' (value 10)
    GBL_TEST_VERIFY(shz_barycentric_lerpf(10.0f, 20.0f, 30.0f, 0.0f, 0.0f) == 10.0f);
    // B: u=1, v=0, w=0 -> should return 'b' (value 20)
    GBL_TEST_VERIFY(shz_barycentric_lerpf(10.0f, 20.0f, 30.0f, 1.0f, 0.0f) == 20.0f);
    // C: u=0, v=1, w=0 -> should return 'c' (value 30)
    GBL_TEST_VERIFY(shz_barycentric_lerpf(10.0f, 20.0f, 30.0f, 0.0f, 1.0f) == 30.0f);

    // Test center point: u=1/3, v=1/3, w=1/3 -> should be average
    {
        float u = 1.0f/3.0f;
        float v = 1.0f/3.0f;
        float expected = (10.0f + 20.0f + 30.0f) / 3.0f;
        GBL_TEST_VERIFY(shz_barycentric_lerpf(10.0f, 20.0f, 30.0f, u, v) == expected);
    }

    // Midpoint A-B: u=0.5, v=0, w=0.5 -> should be (a+b)/2
    GBL_TEST_VERIFY(shz_barycentric_lerpf(10.0f, 20.0f, 30.0f, 0.5f, 0.0f) == 15.0f);
    // Midpoint B-C: u=0.5, v=0.5, w=0 -> should be (b+c)/2
    GBL_TEST_VERIFY(shz_barycentric_lerpf(10.0f, 20.0f, 30.0f, 0.5f, 0.5f) == 25.0f);
    // Midpoint A-C: u=0, v=0.5, w=0.5 -> should be (a+c)/2
    GBL_TEST_VERIFY(shz_barycentric_lerpf(10.0f, 20.0f, 30.0f, 0.0f, 0.5f) == 20.0f);
GBL_TEST_CASE_END

GBL_TEST_CASE(inv_sqrtf)
   auto test = [&](auto value) {
        float shzv = shz::inv_sqrtf(value);
        float ceev = 1.0f / sqrtf(fabsf(value));
#if 0
        std::println("{} vs {}", shzv, ceev);
#endif
        if(isnan(shzv) && isnan(ceev)) return true;
        return shz::equalf(shzv, ceev);
   };
   GBL_TEST_VERIFY(test(333333.33f));
   GBL_TEST_VERIFY(test(1.001f));
   GBL_TEST_VERIFY(test((volatile float)1.0f));
   //GBL_TEST_VERIFY(test(0.55f));
   //GBL_TEST_VERIFY(test(0.01f));
   //GBL_TEST_VERIFY(test(-0.001f));
   //GBL_TEST_VERIFY(test(-0.55f));
   GBL_TEST_VERIFY(test(-1.0f));
   GBL_TEST_VERIFY(test(-1.001f));
   GBL_TEST_VERIFY(test((volatile float)-33333.33f));

    (benchmark_cmp<float>)("shz::inv_sqrtf",
                           [](float x) { return shz::inv_sqrtf(x); },
                           "1.0f / sqrtf",
                           [](float x) { return 1.0f / ::sqrtf(x); },
                           1234.5f);
GBL_TEST_CASE_END

GBL_TEST_CASE(sqrtf)
    GBL_TEST_VERIFY(shz::sqrtf(volatile_cast(0.0f)) == 0.0f);
    GBL_TEST_VERIFY(shz::sqrtf(volatile_cast(1.0f)) == 1.0f);
    GBL_TEST_VERIFY(shz::sqrtf(volatile_cast(4.0f)) == 2.0f);

    for(float value : { 1e-6f, 0.01f, 0.5f, 2.0f, 3.0f, 1234.5f, 333333.33f, 1e30f })
        GBL_TEST_VERIFY(shz::equalf(shz::sqrtf(volatile_cast(value)), ::sqrtf(value)));

    (benchmark_cmp<float>)("shz::sqrtf",
                           [](float x) { return shz::sqrtf(x); },
                           "sqrtf",
                           [](float x) { return ::sqrtf(x); },
                           1234.5f);
GBL_TEST_CASE_END

GBL_TEST_CASE(sqrtf_fsrra)
    for(float value : { 1e-6f, 0.01f, 0.5f, 1.0f, 2.0f, 3.0f, 4.0f, 1234.5f, 333333.33f, 1e30f }) {
        const float expected = ::sqrtf(value);
        GBL_TEST_VERIFY(fabsf(shz::sqrtf_fsrra(volatile_cast(value)) - expected) <= expected * 1e-4f);
    }

    (benchmark_cmp<float>)("shz::sqrtf_fsrra",
                           [](float x) { return shz::sqrtf_fsrra(x); },
                           "sqrtf",
                           [](float x) { return ::sqrtf(x); },
                           1234.5f);

    (benchmark_cmp<float>)("shz::sqrtf_fsrra x4",
                           [](float a, float b, float c, float d) {
                               return (shz::sqrtf_fsrra(a) + shz::sqrtf_fsrra(b)) + (shz::sqrtf_fsrra(c) + shz::sqrtf_fsrra(d));
                           },
                           "sqrtf x4",
                           [](float a, float b, float c, float d) {
                               return (::sqrtf(a) + ::sqrtf(b)) + (::sqrtf(c) + ::sqrtf(d));
                           },
                           1234.5f, 2.0f, 333.3f, 77.7f);
GBL_TEST_CASE_END

GBL_TEST_CASE(sqrtf_fsrra_safe)
    GBL_TEST_VERIFY(shz::sqrtf_fsrra_safe(volatile_cast(0.0f)) == 0.0f);

    for(float value : { 1e-6f, 0.01f, 0.5f, 1.0f, 2.0f, 3.0f, 4.0f, 1234.5f, 333333.33f, 1e30f }) {
        const float expected = ::sqrtf(value);
        GBL_TEST_VERIFY(fabsf(shz::sqrtf_fsrra_safe(volatile_cast(value)) - expected) <= expected * 1e-4f);
    }

    (benchmark_cmp<float>)("shz::sqrtf_fsrra_safe",
                           [](float x) { return shz::sqrtf_fsrra_safe(x); },
                           "sqrtf",
                           [](float x) { return ::sqrtf(x); },
                           1234.5f);
GBL_TEST_CASE_END

GBL_TEST_CASE(invf_fsrra)
    auto test = [&](float value) {
        return gblFloatEquals(shz::invf_fsrra(value),
                              1.0f / sqrtf(value * value),
                              0.01f);
   };
   GBL_TEST_VERIFY(test(333333.33f));
   GBL_TEST_VERIFY(test(1.001f));
   GBL_TEST_VERIFY(test(1.0f));
   //GBL_TEST_VERIFY(test(0.55f));
   //GBL_TEST_VERIFY(test(0.01f));
   //GBL_TEST_VERIFY(test(-0.001f));
   //GBL_TEST_VERIFY(test(-0.55f));
   GBL_TEST_VERIFY(test(-1.0f));
   GBL_TEST_VERIFY(test(-1.001f));
   //GBL_TEST_VERIFY(test(-33333.33f));

    (benchmark_cmp<float>)("shz::invf_fsrra",
                           [](float x) { return shz::invf_fsrra(x); },
                           "1.0f / x",
                           [](float x) { return 1.0f / x; },
                           7.89f);
GBL_TEST_CASE_END

GBL_TEST_CASE(divf_fsrra)
    auto test = [&](float num, float denom) {
        volatile float nom = num;
        return gblFloatEquals(shz::divf_fsrra(num, denom), num / sqrtf(denom * denom), 0.001f)
            && gblFloatEquals(shz::divf_fsrra(nom, denom), num / sqrtf(denom * denom), 0.001f);
   };
   GBL_TEST_VERIFY(test(1.0f, 333333.33f));
   //GBL_TEST_VERIFY(test(0.001f, 1.001f));
   GBL_TEST_VERIFY(test(0.0f, 1.0f));
   //GBL_TEST_VERIFY(test(-3.0f, 0.55f));
   //GBL_TEST_VERIFY(test(0.01f, 0.01f));
   //GBL_TEST_VERIFY(test(9999.0f, -0.001f));
   //GBL_TEST_VERIFY(test(0.55f, -0.55f));
   //GBL_TEST_VERIFY(test(-1.0f, 0.3333f));
   //GBL_TEST_VERIFY(test(-1.001f, 0.666f));
   //GBL_TEST_VERIFY(test(-33333.33f, 0.0001f));

    (benchmark_cmp<float>)("shz::divf_fsrra",
                           [](float num, float denom) { return shz::divf_fsrra(num, denom); },
                           "num / denom",
                           [](float num, float denom) { return num / denom; },
                           -123.456f, 7.89f);
GBL_TEST_CASE_END

GBL_TEST_CASE(invf)
    auto test = [&](float value) {
        volatile float volue = value;
        return gblFloatEquals(shz::invf(value), 1.0f / value, 0.001f)
            && gblFloatEquals(shz::invf(volue), 1.0f / value, 0.001f);
   };
   GBL_TEST_VERIFY(test(333333.33f));
   GBL_TEST_VERIFY(test(1.001f));
   GBL_TEST_VERIFY(test(1.0f));
   GBL_TEST_VERIFY(test(0.55f));
   GBL_TEST_VERIFY(test(0.01f));
   GBL_TEST_VERIFY(test(-0.001f));
   GBL_TEST_VERIFY(test(-0.55f));
   GBL_TEST_VERIFY(test(-1.0f));
   GBL_TEST_VERIFY(test(-1.001f));
   GBL_TEST_VERIFY(test(-33333.33f));

    (benchmark_cmp<float>)("shz::invf",
                           [](float x) { return shz::invf(x); },
                           "1.0f / x",
                           [](float x) { return 1.0f / x; },
                           7.89f);
GBL_TEST_CASE_END

GBL_TEST_CASE(divf)
    auto test = [&](float num, float denom) {
        volatile float nom = num;
        return gblFloatEquals(shz::divf(num, denom), num / denom, 0.001f * fabsf(num / denom) + 0.0001f)
            && gblFloatEquals(shz::divf(nom, denom), num / denom, 0.001f * fabsf(num / denom) + 0.0001f);
    };
    GBL_TEST_VERIFY(test(1.0f, 333333.33f));
    GBL_TEST_VERIFY(test(0.0f, 1.0f));
    GBL_TEST_VERIFY(test(0.001f, 1.001f));
    GBL_TEST_VERIFY(test(-3.0f, 0.55f));
    GBL_TEST_VERIFY(test(0.01f, 0.01f));
    GBL_TEST_VERIFY(test(9999.0f, -0.001f));
    GBL_TEST_VERIFY(test(0.55f, -0.55f));
    GBL_TEST_VERIFY(test(-1.0f, 0.3333f));
    GBL_TEST_VERIFY(test(-1.001f, -0.666f));
    GBL_TEST_VERIFY(test(-33333.33f, 0.0001f));
    GBL_TEST_VERIFY(test(123.456f, -789.0f));

    (benchmark_cmp<float>)("shz::divf (+denom)",
                           [](float num, float denom) { return shz::divf(num, denom); },
                           "num / denom",
                           [](float num, float denom) { return num / denom; },
                           -123.456f, 7.89f);

    (benchmark_cmp<float>)("shz::divf (-denom)",
                           [](float num, float denom) { return shz::divf(num, denom); },
                           "num / denom",
                           [](float num, float denom) { return num / denom; },
                           123.456f, -7.89f);
GBL_TEST_CASE_END

GBL_TEST_CASE(dot6f)
   auto test = [&](std::array<float, 3> vec1,
                   std::array<float, 3> vec2)
   {
        float fipr_res = shz::dot6f(vec1[0], vec1[1], vec1[2],
                                    vec2[0], vec2[1], vec2[2]);
        float c_res    = vec1[0] * vec2[0] + vec1[1] * vec2[1] + vec1[2] * vec2[2];
        return gblFloatEquals(fipr_res, c_res, shz::fipr_max_error);
    };
    GBL_TEST_VERIFY(test({ 1.0f,   2.0f, 3.0f   },
                         { 1.0f,   2.0f, 3.0f   }));
    GBL_TEST_VERIFY(test({-1.0f,   2.0f, 3.333f },
                         { 1.0f, -22.0f, 3.0f   }));
    GBL_TEST_VERIFY(test({-1.0f,   0.0f, 3.333f },
                         { 1.0f, -22.0f, 3.0f   }));
GBL_TEST_CASE_END

GBL_TEST_CASE(dot8f)
   auto test = [&](std::array<float, 4> vec1,
                   std::array<float, 4> vec2)
   {
        float fipr_res = shz::dot8f(vec1[0], vec1[1], vec1[2], vec1[3],
                                    vec2[0], vec2[1], vec2[2], vec2[3]);    
        float c_res    = vec1[0] * vec2[0] + vec1[1] * vec2[1] +
                         vec1[2] * vec2[2] + vec1[3] * vec2[3];
        return gblFloatEquals(fipr_res, c_res, shz::fipr_max_error);
    };
    GBL_TEST_VERIFY(test({ 1.0f,   2.0f, 3.0f,    4.0f   }, 
                         { 1.0f,   2.0f, 3.0f,    4.0f   }));
    GBL_TEST_VERIFY(test({-1.0f,   2.0f, 3.333f,  4.0f   }, 
                         { 1.0f, -22.0f, 3.0f,    4.5555f}));
    GBL_TEST_VERIFY(test({-1.0f,   0.0f, 3.333f, -4.4345f},
                         { 1.0f, -22.0f, 3.0f,    4.5555f}));
GBL_TEST_CASE_END

GBL_TEST_CASE(mag_sqr3f)
   auto test = [&](std::array<float, 3> vec1) {
        float fipr_res = shz::mag_sqr3f(vec1[0], vec1[1], vec1[2]);
        float c_res    = vec1[0] * vec1[0] + vec1[1] * vec1[1] + vec1[2] * vec1[2];
        return gblFloatEquals(fipr_res, c_res, shz::fipr_max_error);
    };
    GBL_TEST_VERIFY(test({ 1.0f,   2.0f, 3.0f   }));
    GBL_TEST_VERIFY(test({ 1.0f, -22.0f, 3.0f   }));
    GBL_TEST_VERIFY(test({-1.0f,   0.0f, 3.333f }));
    {
        volatile float a = 1.0f, b = 2.0f, c = 3.0f;
        (benchmark_cmp<float>)("shz::mag_sqr3f", bench_fn(shz::mag_sqr3f),
                               "a*a + b*b + c*c",
                               [](float x_, float y_, float z_) {
                                   volatile float x = x_;
                                   volatile float y = y_;
                                   volatile float z = z_;
                                   return (x * x) + (y * y) + (z * z);
                               }, a, b, c
        );
    }
GBL_TEST_CASE_END

GBL_TEST_CASE(mag_sqr4f)
   auto test = [&](std::array<float, 4> vec1) {
        float fipr_res = shz::mag_sqr4f(vec1[0], vec1[1], vec1[2], vec1[3]);    
        float c_res    = vec1[0] * vec1[0] + vec1[1] * vec1[1] +
                         vec1[2] * vec1[2] + vec1[3] * vec1[3];
        return gblFloatEquals(fipr_res, c_res, shz::fipr_max_error);
    };
    GBL_TEST_VERIFY(test({ 1.0f,   2.0f, 3.0f,    4.0f   }));
    GBL_TEST_VERIFY(test({ 1.0f, -22.0f, 3.0f,    4.5555f}));
    GBL_TEST_VERIFY(test({-1.0f,   0.0f, 3.333f, -4.4345f}));
    {
        volatile float a = 1.0f, b = 2.0f, c = 3.0f, d = 4.0f;
            (benchmark_cmp<float>)("shz::mag_sqr4f", bench_fn(shz::mag_sqr4f),
                                   "a*a + b*b + c*c + d*d",
                                   [](float a, float b, float c, float d) {
                                       return (a * a) + (b * b) + (c * c) + (d * d);
                                   }, a, b, c, d
            );
    }
GBL_TEST_CASE_END

GBL_TEST_CASE(stepf)
    GBL_TEST_VERIFY(shz::stepf(1.0f, 1.0f) == 1.0f);
    GBL_TEST_VERIFY(shz::stepf(0.0f, 1.0f) == 0.0f);
    GBL_TEST_VERIFY(shz::stepf(1.0f, 0.0f) == 1.0f);

    GBL_TEST_VERIFY(shz::stepf(0.5f, 1.0f) == 0.0f);
    GBL_TEST_VERIFY(shz::stepf(1.0f, 0.5f) == 1.0f);

    GBL_TEST_VERIFY(shz::stepf(0.0001f, 0.0001f) == 1.0f);
    GBL_TEST_VERIFY(shz::stepf(0.0002f, 0.0001f) == 1.0f);
    GBL_TEST_VERIFY(shz::stepf(0.0001f, 0.0002f) == 0.0f);

    // Negatives
    GBL_TEST_VERIFY(shz::stepf(-2.0f, -1.0f) == 0.0f);
    GBL_TEST_VERIFY(shz::stepf(-1.0f, -1.0f) == 1.0f);
    GBL_TEST_VERIFY(shz::stepf(0.0f, -1.0f) == 1.0f);
    GBL_TEST_VERIFY(shz::stepf(-1.0f, 0.0f) == 0.0f);

    // Signed Zero
    GBL_TEST_VERIFY(shz::stepf(-0.0f, 0.0f) == 1.0f);
    GBL_TEST_VERIFY(shz::stepf(0.0f, -0.0f) == 1.0f);
    GBL_TEST_VERIFY(shz::stepf(-0.0f, -0.0f) == 1.0f);

    // Denormals
    GBL_TEST_VERIFY(shz::stepf(std::numeric_limits<float>::denorm_min(), 0.0f) == 1.0f);
    GBL_TEST_VERIFY(shz::stepf(0.0f, std::numeric_limits<float>::denorm_min()) == 0.0f);
    GBL_TEST_VERIFY(shz::stepf(std::numeric_limits<float>::denorm_min(), std::numeric_limits<float>::denorm_min()) == 1.0f);

    // NaN and INFINITE
#if !defined(__FAST_MATH__) && (!defined(__FINITE_MATH_ONLY__) || (__FINITE_MATH_ONLY__ == 0))
    GBL_TEST_VERIFY(shz::stepf(NAN, NAN) == 1.0f);
    GBL_TEST_VERIFY(shz::stepf(NAN, 0.1f) == 1.0f);
    GBL_TEST_VERIFY(shz::stepf(0.1f, NAN) == 1.0f);
    GBL_TEST_VERIFY(shz::stepf(INFINITY, INFINITY));
    GBL_TEST_VERIFY(shz::stepf(INFINITY, 0.1f));
    GBL_TEST_VERIFY(!shz::stepf(0.1f, INFINITY));
#endif
GBL_TEST_CASE_END

GBL_TEST_CASE(smoothstepf)
    auto test = [&](float x, float edge0, float edge1, float expect) {
        volatile float res = shz::smoothstepf(x, edge0, edge1);
        return shz_equalf(res, expect);
    };

    GBL_TEST_VERIFY(test(-1.0f, 0.0f, 1.0f, 0.0f)); // Below edge0
    GBL_TEST_VERIFY(test( 2.0f, 0.0f, 1.0f, 1.0f)); // Above edge1
    GBL_TEST_VERIFY(shz::smoothstepf( 0.0f, 0.0f, 1.0f) == 0.0f);
    GBL_TEST_VERIFY(shz::smoothstepf( 1.0f, 0.0f, 1.0f) == 1.0f);

    GBL_TEST_VERIFY(shz::smoothstepf(0.5f, 0.0f, 1.0f) == 0.5f);
    GBL_TEST_VERIFY(shz::smoothstepf(0.25f, 0.0f, 1.0f) == 0.15625f); // 5/32
    GBL_TEST_VERIFY(shz::smoothstepf(0.75f, 0.0f, 1.0f) == 0.84375f); // 27/32

    // Degenerate edges
    GBL_TEST_VERIFY(test(0.0f, 1.0f, 1.0f, 0.0f)); // edge0==edge1
    GBL_TEST_VERIFY(shz::smoothstepf(1.0f, 1.0f, 1.0f) == 1.0f);

    // Test edges and midpoint
    GBL_TEST_VERIFY(shz::smoothstepf(2.0f, 2.0f, 6.0f) == 0.0f);
    GBL_TEST_VERIFY(test(4.0f, 2.0f, 6.0f, 0.5f)); // in range
    GBL_TEST_VERIFY(shz::smoothstepf(6.0f, 2.0f, 6.0f) == 1.0f);

    // Ensure monotonic
    GBL_TEST_VERIFY(shz::smoothstepf(0.25f, 0.0f, 1.0f) < shz::smoothstepf(0.5f, 0.0f, 1.0f));
    GBL_TEST_VERIFY(shz::smoothstepf(0.5f, 0.0f, 1.0f) < shz::smoothstepf(0.75f, 0.0f, 1.0f));

    // Ensure edge behavior matches safe variants.
    GBL_TEST_VERIFY(shz::smoothstepf(-1.0f, 0.0f, 1.0f) == shz::smoothstepf_safe(-1.0f, 0.0f, 1.0f));
    GBL_TEST_VERIFY(shz::smoothstepf(2.0f, 0.0f, 1.0f) == shz::smoothstepf_safe(2.0f, 0.0f, 1.0f));
    GBL_TEST_VERIFY(shz::smoothstepf(0.0f, 0.0f, 1.0f) == shz::smoothstepf_safe(0.0f, 0.0f, 1.0f));
    GBL_TEST_VERIFY(shz::smoothstepf(1.0f, 0.0f, 1.0f) == shz::smoothstepf_safe(1.0f, 0.0f, 1.0f));

    {
        volatile float x = 0.25f;
        volatile float edge0 = 0.0f;
        volatile float edge1 = 17.0f;
        (benchmark_cmp<float>)(
            "shz::smoothstepf", bench_fn(shz::smoothstepf),
            "glm_smoothstep", [](float edge0, float edge1, float x) { return glm_smoothstep(edge0, edge1, x); },
            x, edge0, edge1);
    }
GBL_TEST_CASE_END

GBL_TEST_CASE(smoothstepf_safe)
    auto test = [&](float x, float edge0, float edge1, float expect) {
        float res = shz::smoothstepf_safe(x, edge0, edge1);
        return gblFloatEquals(res, expect);
    };

    GBL_TEST_VERIFY(test(-1.0f, 0.0f, 1.0f, 0.0f)); // below edge0
    GBL_TEST_VERIFY(test( 2.0f, 0.0f, 1.0f, 1.0f)); // above edge1
    GBL_TEST_VERIFY(shz::smoothstepf_safe( 0.0f, 0.0f, 1.0f) == 0.0f);
    GBL_TEST_VERIFY(shz::smoothstepf_safe( 1.0f, 0.0f, 1.0f) == 1.0f);

    GBL_TEST_VERIFY(shz::smoothstepf_safe(0.5f, 0.0f, 1.0f) == 0.5f);
    GBL_TEST_VERIFY(shz::smoothstepf_safe(0.25f, 0.0f, 1.0f) == 0.15625f); // 5/32
    GBL_TEST_VERIFY(shz::smoothstepf_safe(0.75f, 0.0f, 1.0f) == 0.84375f); // 27/32

    // Reversed edges (undefined in spec)
    GBL_TEST_VERIFY(shz::smoothstepf_safe(-1.0f, 1.0f, 0.0f) == 1.0f);
    GBL_TEST_VERIFY(shz::smoothstepf_safe( 0.0f, 1.0f, 0.0f) == 1.0f);
    GBL_TEST_VERIFY(shz::smoothstepf_safe( 1.0f, 1.0f, 0.0f) == 0.0f);
    GBL_TEST_VERIFY(shz::smoothstepf_safe( 2.0f, 1.0f, 0.0f) == 0.0f);

    GBL_TEST_VERIFY(shz::smoothstepf_safe(0.5f, 1.0f, 0.0f) == 0.5f);
    GBL_TEST_VERIFY(shz::smoothstepf_safe(0.25f, 1.0f, 0.0f) == 0.84375f); // 27/32
    GBL_TEST_VERIFY(shz::smoothstepf_safe(0.75f, 1.0f, 0.0f) == 0.15625f); // 5/32

    // Degenerate edges
    GBL_TEST_VERIFY(test(0.0f, 1.0f, 1.0f, 0.0f)); // edge0==edge1
    GBL_TEST_VERIFY(shz::smoothstepf_safe(1.0f, 1.0f, 1.0f) == 1.0f);

    // Test edges and midpoint
    GBL_TEST_VERIFY(shz::smoothstepf_safe(2.0f, 2.0f, 6.0f) == 0.0f);
    GBL_TEST_VERIFY(test(4.0f, 2.0f, 6.0f, 0.5f)); // in range
    GBL_TEST_VERIFY(shz::smoothstepf_safe(6.0f, 2.0f, 6.0f) == 1.0f);

    // Ensure monotonic
    GBL_TEST_VERIFY(shz::smoothstepf_safe(0.25f, 0.0f, 1.0f) < shz::smoothstepf_safe(0.5f, 0.0f, 1.0f));
    GBL_TEST_VERIFY(shz::smoothstepf_safe(0.5f, 0.0f, 1.0f) < shz::smoothstepf_safe(0.75f, 0.0f, 1.0f));

    // Mirrored monotonic
    GBL_TEST_VERIFY(shz::smoothstepf_safe(0.25f, 1.0f, 0.0f) > shz::smoothstepf_safe(0.5f, 1.0f, 0.0f));
    GBL_TEST_VERIFY(shz::smoothstepf_safe(0.5f, 1.0f, 0.0f) > shz::smoothstepf_safe(0.75f, 1.0f, 0.0f));

    {
        volatile float x = 0.25f;
        volatile float edge0 = 0.0f;
        volatile float edge1 = 17.0f;
        (benchmark_cmp<float>)(
            "shz::smoothstepf_safe", bench_fn(shz::smoothstepf_safe),
            "glm_smoothstep", [](float edge0, float edge1, float x) { return glm_smoothstep(edge0, edge1, x); },
            x, edge0, edge1);
    }
GBL_TEST_CASE_END

GBL_TEST_CASE(cbrtf)
    auto test = [&](float value) {
        const float expected = cbrtf(volatile_cast(value));

        return shz_fabsf(shz::cbrtf(volatile_cast(value)) - expected) <= 1.0e-4f * shz_fabsf(expected);
    };

    GBL_TEST_VERIFY(test( 27.0f));
    GBL_TEST_VERIFY(test( 1.0f));
    GBL_TEST_VERIFY(test(-27.0f));
    GBL_TEST_VERIFY(test(-0.125f));
    GBL_TEST_VERIFY(test( 3.4e38f));
    GBL_TEST_VERIFY(test(-3.4e38f));
    GBL_TEST_VERIFY(test( 0x1p126f));
    GBL_TEST_VERIFY(test( 0x1.fffffep125f));
    GBL_TEST_VERIFY(test( 1.0e-37f));
    GBL_TEST_VERIFY(test(-1.0e-37f));
    GBL_TEST_VERIFY(test( 0x1p-126f));
    GBL_TEST_VERIFY(test( 0x1p-110f));
    GBL_TEST_VERIFY(test( 0x1.fffffep-111f));
    GBL_TEST_VERIFY(shz::cbrtf(volatile_cast(0.0f)) == 0.0f);

    {
        volatile float value = -0.125f;
        GBL_TEST_VERIFY(
            (benchmark_cmp<float>)("shz::cbrtf", bench_fn(shz::cbrtf),
                                   "cbrtf", bench_fn(cbrtf), value)
        );
    }
    {
        volatile float value = 3.4e38f;
        GBL_TEST_VERIFY(
            (benchmark_cmp<float>)("shz::cbrtf (|x| >= 2^126)", bench_fn(shz::cbrtf),
                                   "cbrtf", bench_fn(cbrtf), value)
        );
    }
    {
        volatile float value = 1.0e-37f;
        GBL_TEST_VERIFY(
            (benchmark_cmp<float>)("shz::cbrtf (|x| < 2^-110)", bench_fn(shz::cbrtf),
                                   "cbrtf", bench_fn(cbrtf), value)
        );
    }
GBL_TEST_CASE_END

GBL_TEST_CASE(hypotf)
    auto test = [&](float x, float y, float expected) {
        return shz_fabsf(shz::hypotf(volatile_cast(x), volatile_cast(y)) - expected) <= 1.0e-4f * expected;
    };

    GBL_TEST_VERIFY(test( 3.0f,     4.0f,    5.0f));
    GBL_TEST_VERIFY(test(-5.0f,    12.0f,    13.0f));
    GBL_TEST_VERIFY(test( 3.0e19f,  4.0e19f, 5.0e19f));
    GBL_TEST_VERIFY(test(-3.0e30f,  1.0f,    3.0e30f));
    GBL_TEST_VERIFY(test( 2.4e38f, -2.4e38f, 3.3941125e38f));

    {
        volatile float x = 3.0f;
        volatile float y = 4.0f;
        GBL_TEST_VERIFY(
            (benchmark_cmp<float>)("shz::hypotf", bench_fn(shz::hypotf),
                                   "hypotf", bench_fn(hypotf), x, y)
        );
    }
    {
        volatile float x = 3.0e19f;
        volatile float y = 4.0e19f;
        GBL_TEST_VERIFY(
            (benchmark_cmp<float>)("shz::hypotf (|x| + |y| > 2^62)", bench_fn(shz::hypotf),
                                   "hypotf", bench_fn(hypotf), x, y)
        );
    }
GBL_TEST_CASE_END

GBL_TEST_CASE(wrapf)
    auto test = [&](float value_, float min, float max, float expected) {
        volatile float value = value_;
        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_VERIFY(shz::equalf(shz::wrapf(value, min, max), expected));
        GBL_TEST_VERIFY(min > max || shz::equalf(shz::wrapf_fsrra(value, min, max), expected));
        GBL_CTX_END();
    };

    GBL_TEST_CALL(test( 370.0f,    0.0f, 360.0f,  10.0f));
    GBL_TEST_CALL(test( -10.0f,    0.0f, 360.0f, 350.0f));
    GBL_TEST_CALL(test( 720.0f,    0.0f, 360.0f,   0.0f));
    GBL_TEST_CALL(test(   5.0f,  -10.0f,  10.0f,   5.0f));
    GBL_TEST_CALL(test(  25.0f,  -10.0f,  10.0f,   5.0f));
    GBL_TEST_CALL(test( -25.0f,  -10.0f,  10.0f,  -5.0f));
    GBL_TEST_CALL(test( 370.0f,  360.0f,   0.0f,  10.0f));
    GBL_TEST_CALL(test( -10.0f,  360.0f,   0.0f, 350.0f));
    GBL_TEST_CALL(test( 1.0e12f,   0.0f, 360.0f, 144.0f));
    GBL_TEST_CALL(test(-1.0e12f,   0.0f, 360.0f, 216.0f));
    GBL_TEST_CALL(test( 3.0e9f,    0.0f,   7.0f,   4.0f));
GBL_TEST_CASE_END

GBL_TEST_CASE(logf)
    auto test = [&](float value_) {
        volatile float value = value_;
        float shz_res, c_res;

        shz_res = shz::logf(value);
        c_res = logf(value);

        return gblRelativeError(shz_res, c_res) <= 0.2f;
    };

    GBL_TEST_VERIFY(test(27.0f));
    GBL_TEST_VERIFY(test(1.1f));
    GBL_TEST_VERIFY(test(7.324234f));
    GBL_TEST_VERIFY(test(0.000125f));
    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)(
            "shz::logf", bench_fn(shz::logf),
            "logf", bench_fn(logf), 9999.0f
        )
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(log10f)
    auto test = [&](float value_) {
        volatile float value = value_;
        float shz_res, c_res;

        shz_res = shz::log10f(value);
        c_res = log10f(value);
#if 0
        std::println("{} vs {}", shz_res, c_res);
#endif
        return gblRelativeError(shz_res, c_res) <= 0.2f;
    };

    GBL_TEST_VERIFY(test(27.0f));
    GBL_TEST_VERIFY(test(1.1f));
    GBL_TEST_VERIFY(test(7.324234f));
    GBL_TEST_VERIFY(test(0.000125f));
    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)(
            "shz::log10f", bench_fn(shz::log10f),
            "log10f", bench_fn(log10f), 9999.0f
        )
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(pow10f)
    auto test = [&](float value) {
        float shz_res, c_res;

        shz_res = shz::pow10f(value);
        c_res = powf(10.0f, value);
#if 0
        std::println("{} vs {}", shz_res, c_res);
#endif
        return gblRelativeError(shz_res, c_res) <= 0.2f;
    };
    GBL_TEST_VERIFY(test(27.0f));
    GBL_TEST_VERIFY(test(1.0f));
    GBL_TEST_VERIFY(test(27.45345f));
    GBL_TEST_VERIFY(test(0.125f));

    GBL_TEST_VERIFY(shz::pow10f(volatile_cast(39.0f))  > 1.0e38f);
    GBL_TEST_VERIFY(shz::pow10f(volatile_cast(39.0f)) <= FLT_MAX);
    GBL_TEST_VERIFY(shz::expf(volatile_cast(100.0f))   > 1.0e38f);
    GBL_TEST_VERIFY(shz::expf(volatile_cast(100.0f))  <= FLT_MAX);
    GBL_TEST_VERIFY(shz::pow2f(volatile_cast(1000.0f)) > 1.0e38f);
    GBL_TEST_VERIFY(shz::pow2f(volatile_cast(1000.0f)) <= FLT_MAX);

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)(
            "shz::pow10f", bench_fn(shz::pow10f),
            "pow10f", [](float value) { return powf(10.0f, value); }, 99.0f
        )
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(expm1f)
    auto ref_expm1f = [](float x) SHZ_NO_FAST_MATH SHZ_NO_INLINE {
        return static_cast<float>(std::expm1(static_cast<double>(x)));
    };

    for(float x : { 0.001f, -0.05f, 0.0999f, 0.1f, 0.5f, 1.0f, -1.0f, 3.0f, -3.0f })
        GBL_TEST_ERRORF(shz::expm1f(volatile_cast(x)), ref_expm1f(x), 0.2f, GBL_TEST_ERROR_FUZZY);

    GBL_TEST_VERIFY((benchmark_cmp<float>)("shz::expm1f (|x| < 0.1)", bench_fn(shz::expm1f), "expm1f", bench_fn(expm1f), 0.05f));
    GBL_TEST_VERIFY((benchmark_cmp<float>)("shz::expm1f", bench_fn(shz::expm1f), "expm1f", bench_fn(expm1f), 0.5f));
GBL_TEST_CASE_END

GBL_TEST_CASE(log1pf)
    auto ref_log1pf = [](float x) SHZ_NO_FAST_MATH SHZ_NO_INLINE {
        return static_cast<float>(std::log1p(static_cast<double>(x)));
    };

    for(float x : { 1e-6f, 1e-3f, -1e-3f, 0.1f, 0.5f, -0.5f, 3.0f, 9.0f })
        GBL_TEST_ERRORF(shz::log1pf(volatile_cast(x)), ref_log1pf(x), 0.2f, GBL_TEST_ERROR_FUZZY);

    GBL_TEST_VERIFY((benchmark_cmp<float>)("shz::log1pf", bench_fn(shz::log1pf), "log1pf", bench_fn(log1pf), 0.5f));
GBL_TEST_CASE_END

GBL_TEST_CASE(logbf)
    for(float x : { 1.0f, 2.0f, 3.0f, 0.125f, 0.75f, 1000.0f, -5.0f, 1.95f, 3.9f, 0.981f, 0.49f })
        GBL_TEST_VERIFY(shz::logbf(volatile_cast(x)) == logbf(x));

    GBL_TEST_VERIFY((benchmark_cmp<float>)("shz::logbf", bench_fn(shz::logbf), "logbf", bench_fn(logbf), 3.0f));
GBL_TEST_CASE_END

GBL_TEST_CASE(ldexpf)
    for(int e : { 0, 1, 2, 10, -3, -20 })
        GBL_TEST_ERRORF(shz::ldexpf(volatile_cast(1.75f), volatile_cast(static_cast<float>(e))), ldexpf(1.75f, e), 0.05f, GBL_TEST_ERROR_FUZZY);

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)(
            "shz::ldexpf", bench_fn(shz::ldexpf),
            "ldexpf", [](float x, float e) { return ldexpf(x, static_cast<int>(e)); },
            1.75f, 10.0f
        )
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(scalbnf)
    for(int e : { 0, 1, 2, 10, -3, -20 })
        GBL_TEST_ERRORF(shz::scalbnf(volatile_cast(1.75f), volatile_cast(static_cast<float>(e))), scalbnf(1.75f, e), 0.05f, GBL_TEST_ERROR_FUZZY);

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)(
            "shz::scalbnf", bench_fn(shz::scalbnf),
            "scalbnf", [](float x, float e) { return scalbnf(x, static_cast<int>(e)); },
            1.75f, 10.0f
        )
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(erff)
    auto ref_erff = [](float x) SHZ_NO_FAST_MATH SHZ_NO_INLINE {
        return static_cast<float>(std::erf(static_cast<double>(x)));
    };

    for(float x : { 0.0f, 0.01f, -0.01f, 0.25f, 0.5f, 1.0f, 2.0f, 3.0f, -0.5f, -1.0f, -3.0f })
        GBL_TEST_ERRORF(shz::erff(volatile_cast(x)), ref_erff(x), 0.05f, GBL_TEST_ERROR_FUZZY);

    GBL_TEST_VERIFY((benchmark_cmp<float>)("shz::erff", bench_fn(shz::erff), "erff", bench_fn(erff), 0.5f));
GBL_TEST_CASE_END

GBL_TEST_CASE(fmodf)
    auto test = [&](float num_, float denom_, float expected) {
        volatile float num = num_;
        volatile float denom = denom_;
        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_VERIFY(shz::equalf(shz::fmodf(num, denom), expected));
        GBL_CTX_END();
    };

    // Sign of result always matches numerator across all four sign combinations
    GBL_TEST_CALL(test( 7.0f,  3.0f,  1.0f));
    GBL_TEST_CALL(test(-7.0f,  3.0f, -1.0f));
    GBL_TEST_CALL(test( 7.0f, -3.0f,  1.0f));
    GBL_TEST_CALL(test(-7.0f, -3.0f, -1.0f));

    // Zero numerator
    GBL_TEST_CALL(test( 0.0f,  5.0f,  0.0f));

    // |num| < |denom|: no full quotients, returns num unchanged
    GBL_TEST_CALL(test( 2.0f,  5.0f,  2.0f));
    GBL_TEST_CALL(test(-2.0f,  5.0f, -2.0f));
    GBL_TEST_CALL(test( 2.0f, -5.0f,  2.0f));

    // Exact divisibility: remainder is zero
    GBL_TEST_CALL(test( 9.0f,  3.0f,  0.0f));
    GBL_TEST_CALL(test(-9.0f,  3.0f,  0.0f));
    GBL_TEST_CALL(test( 5.0f,  5.0f,  0.0f));
    GBL_TEST_CALL(test(10.0f,  5.0f,  0.0f));
    GBL_TEST_CALL(test(15.0f,  5.0f,  0.0f));

    // Non-integer denominator
    GBL_TEST_CALL(test( 5.5f,  2.0f,  1.5f));  // 5.5 = 2*2.0 + 1.5
    GBL_TEST_CALL(test(-5.5f,  2.0f, -1.5f));
    GBL_TEST_CALL(test( 5.5f, -2.0f,  1.5f));
    GBL_TEST_CALL(test( 5.0f,  1.5f,  0.5f));  // 5.0 = 3*1.5 + 0.5

    // Truncation toward zero: result stays positive when x/y exceeds n+0.5
    // trunc(8/3)=2 -> 8-2*3=2; contrast with remainderf: round(8/3)=3 -> 8-3*3=-1
    GBL_TEST_CALL(test( 8.0f,  3.0f,  2.0f));
    GBL_TEST_CALL(test(-8.0f,  3.0f, -2.0f));

    // Quotients beyond the int32 range and beyond 2^23
    GBL_TEST_CALL(test( 1.0e10f,  3.0f,  1.0f));
    GBL_TEST_CALL(test(-1.0e10f,  3.0f, -1.0f));
    GBL_TEST_CALL(test( 3.0e9f,   7.0f,  4.0f));
    GBL_TEST_CALL(test(-3.0e9f,  -7.0f, -4.0f));
    GBL_TEST_CALL(test( 1.0e30f,  0.7f,  0.476821f));
    GBL_TEST_CALL(test( 3.4e38f,  1.0e-10f, fmodf(3.4e38f, 1.0e-10f)));

    // Quotients just around the 4096 fast-path limit
    GBL_TEST_CALL(test( 4095.5f,  1.0f,  0.5f));
    GBL_TEST_CALL(test( 4096.5f,  1.0f,  0.5f));
    GBL_TEST_CALL(test(-12289.25f, 3.0f, -1.25f));

    {
        volatile float num = -5.0f;
        volatile float den = 2.0f;
        GBL_TEST_VERIFY((benchmark_cmp<float>)(
            "shz::fmodf", bench_fn(shz::fmodf),
            "fmodf", bench_fn(fmodf), num, den)
        );
    }
    {
        volatile float num = 1.0e10f;
        volatile float den = 3.0f;
        GBL_TEST_VERIFY((benchmark_cmp<float>)(
            "shz::fmodf (|q| >= 4096)", bench_fn(shz::fmodf),
            "fmodf", bench_fn(fmodf), num, den)
        );
    }
GBL_TEST_CASE_END

GBL_TEST_CASE(remainderf)
    auto test = [&](float num_, float denom_, float expected) {
        volatile float num = num_;
        volatile float denom = denom_;
        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_VERIFY(shz::equalf(shz::remainderf(num, denom), expected));
        GBL_CTX_END();
    };

    // round(7/3)=round(2.33)=2 -> 7-2*3=1
    GBL_TEST_CALL(test( 7.0f,  3.0f,  1.0f));
    // round(8/3)=round(2.67)=3 -> 8-3*3=-1: negative result despite positive inputs
    GBL_TEST_CALL(test( 8.0f,  3.0f, -1.0f));

    // All four sign combinations
    GBL_TEST_CALL(test(-7.0f,  3.0f, -1.0f));
    GBL_TEST_CALL(test(-8.0f,  3.0f,  1.0f));
    GBL_TEST_CALL(test( 7.0f, -3.0f,  1.0f));
    GBL_TEST_CALL(test(-7.0f, -3.0f, -1.0f));
    GBL_TEST_CALL(test(-8.0f, -3.0f,  1.0f));

    // Zero numerator
    GBL_TEST_CALL(test( 0.0f,  3.0f,  0.0f));

    // Exact divisibility
    GBL_TEST_CALL(test( 6.0f,  3.0f,  0.0f));
    GBL_TEST_CALL(test(-6.0f,  3.0f,  0.0f));

    // |num| < denom/2: rounds to 0, remainder equals num
    GBL_TEST_CALL(test( 1.0f,  3.0f,  1.0f));  // round(1/3)=0, 1-0*3=1
    GBL_TEST_CALL(test(-1.0f,  3.0f, -1.0f));  // round(-1/3)=0, -1-0*3=-1

    // |num| > denom/2: rounds to nearest quotient, result crosses into opposite sign
    GBL_TEST_CALL(test( 2.0f,  3.0f, -1.0f));  // round(2/3)=1, 2-1*3=-1
    GBL_TEST_CALL(test(-2.0f,  3.0f,  1.0f));  // round(-2/3)=-1, -2-(-1)*3=1

    // Non-integer denominator
    GBL_TEST_CALL(test( 5.5f,  2.0f, -0.5f));  // round(2.75)=3, 5.5-3*2=-0.5
    GBL_TEST_CALL(test(-3.5f,  2.0f,  0.5f));  // round(-1.75)=-2, -3.5-(-2)*2=0.5

    // Result is always bounded: |remainder| <= |denom| / 2
    GBL_TEST_VERIFY(shz_fabsf(shz::remainderf(volatile_cast( 10.0f), volatile_cast(3.0f))) <= 1.5f);
    GBL_TEST_VERIFY(shz_fabsf(shz::remainderf(volatile_cast(-10.0f), volatile_cast(3.0f))) <= 1.5f);

    // Halfway cases round the quotient to even
    GBL_TEST_VERIFY(shz::remainderf(volatile_cast( 2.5f), volatile_cast(1.0f)) ==  0.5f);
    GBL_TEST_VERIFY(shz::remainderf(volatile_cast( 3.5f), volatile_cast(1.0f)) == -0.5f);
    GBL_TEST_VERIFY(shz::remainderf(volatile_cast(-2.5f), volatile_cast(1.0f)) == -0.5f);
    GBL_TEST_VERIFY(shz::remainderf(volatile_cast( 9.0f), volatile_cast(6.0f)) == -3.0f);

    // Quotients beyond the int32 range and beyond 2^23
    GBL_TEST_CALL(test( 1.0e10f,  3.0f,  1.0f));
    GBL_TEST_CALL(test( 1.0e10f, -3.0f,  1.0f));
    GBL_TEST_CALL(test( 3.0e9f,   7.0f,  -3.0f));
    GBL_TEST_CALL(test(-1.0e30f,  0.7f,  -remainderf(1.0e30f, 0.7f)));

    {
        float quot;
        const float rem = shz::remquof(volatile_cast(1.0e10f), volatile_cast(3.0f), &quot);
        GBL_TEST_VERIFY(rem == 1.0f);
        GBL_TEST_VERIFY(shz_fabsf(quot - 3333333333.0f) <= 1.0e-5f * 3333333333.0f);
    }

    {
        volatile float num = 7.0f;
        volatile float den = 3.0f;
        GBL_TEST_VERIFY((benchmark_cmp<float>)(
            "shz::remainderf", bench_fn(shz::remainderf),
            "remainderf", bench_fn(remainderf), num, den)
        );
    }
    {
        volatile float num = 1.0e10f;
        volatile float den = 3.0f;
        GBL_TEST_VERIFY((benchmark_cmp<float>)(
            "shz::remainderf (|q| >= 4096)", bench_fn(shz::remainderf),
            "remainderf", bench_fn(remainderf), num, den)
        );
    }
GBL_TEST_CASE_END

static volatile float powif_x_;
static volatile int   powif_n_;

GBL_TEST_CASE(powif)
    {
        for(int n : { 0, 1, 2, 3, 5, 8, 13, 31, -1, -3, -8 })
            for(float x : { 0.5f, 1.5f, -1.25f, 2.0f, 0.9f }) {
                powif_x_ = x; powif_n_ = n;
                const float res = shz::powif(powif_x_, powif_n_);
                const float ref = powf(x, static_cast<float>(n));
                GBL_TEST_VERIFY(shz::fabsf(res - ref) <= 1e-4f * shz::fmaxf(1.0f, shz::fabsf(ref)));
            }

        powif_x_ = 0.0f; powif_n_ = 0;
        GBL_TEST_VERIFY(shz::powif(powif_x_, powif_n_) == 1.0f);
        powif_x_ = 1.0f; powif_n_ = INT_MIN;
        GBL_TEST_VERIFY(shz::powif(powif_x_, powif_n_) == 1.0f);
        powif_x_ = -1.0f; powif_n_ = INT_MAX;
        GBL_TEST_VERIFY(shz::powif(powif_x_, powif_n_) == -1.0f);
        powif_x_ = 2.0f; powif_n_ = 10;
        GBL_TEST_VERIFY(shz::powif(powif_x_, powif_n_) == 1024.0f);
        powif_x_ = 2.0f; powif_n_ = -2;
        GBL_TEST_VERIFY(shz::powif(powif_x_, powif_n_) == 0.25f);
        powif_x_ = 3.0f;
        GBL_TEST_VERIFY(shz::powif(powif_x_, 5) == 243.0f);
    }

    powif_x_ = 1.0013f; powif_n_ = 13;

#ifdef SHZ_GNUC
    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)(
            "shz::powif", [](float, int) { return shz::powif(powif_x_, powif_n_); },
            "__builtin_powif", [](float, int) { return __builtin_powif(powif_x_, powif_n_); },
            0.0f, 0
        )
    );
#endif

    (benchmark_cmp<float>)(
        "shz::powif", [](float, int) { return shz::powif(powif_x_, powif_n_); },
        "shz::powf", [](float, int) { return shz::powf(powif_x_, static_cast<float>(powif_n_)); },
        0.0f, 0
    );
GBL_TEST_CASE_END

GBL_TEST_REGISTER(min,
                  max,
                  clamp,
                  norm,
                  floorf,
                  ceilf,
                  truncf,
                  roundf,
                  fmacf,
                  lerpf,
                  barycentric_lerpf,
                  inv_sqrtf,
                  sqrtf,
                  sqrtf_fsrra,
                  sqrtf_fsrra_safe,
                  invf_fsrra,
                  divf_fsrra,
                  invf,
                  divf,
                  dot6f,
                  dot8f,
                  mag_sqr3f,
                  mag_sqr4f,
                  stepf,
                  smoothstepf,
                  smoothstepf_safe,
                  cbrtf,
                  hypotf,
                  wrapf,
                  logf,
                  log10f,
                  pow10f,
                  powif,
                  expm1f,
                  log1pf,
                  logbf,
                  ldexpf,
                  scalbnf,
                  erff,
                  fmodf,
                  remainderf)
