#include "shz_test_scenario.h"
#include "shz_test.hpp"
#include "sh4zam/shz_scalar.hpp"
#include "sh4zam/shz_vector.hpp"

#include <cglm/cglm.h>

#include <array>
#include <climits>
#include <cfloat>
#include <cmath>
#include <cstdlib>
#include <numbers>

#define GBL_SELF_TYPE shz_scalar_test_suite

GBL_TEST_FIXTURE_NONE
GBL_TEST_INIT_NONE
GBL_TEST_FINAL_NONE

GBL_TEST_CASE(constants)
    GBL_TEST_VERIFY(shz::e_f       == std::numbers::e_v<float>);
    GBL_TEST_VERIFY(shz::ln2_f     == std::numbers::ln2_v<float>);
    GBL_TEST_VERIFY(shz::ln10_f    == std::numbers::ln10_v<float>);
    GBL_TEST_VERIFY(shz::log2e_f   == std::numbers::log2e_v<float>);
    GBL_TEST_VERIFY(shz::log10e_f  == std::numbers::log10e_v<float>);
    GBL_TEST_VERIFY(shz::log2_10_f == static_cast<float>(std::numbers::ln10 / std::numbers::ln2));
    GBL_TEST_VERIFY(shz::log10_2_f == static_cast<float>(std::numbers::ln2 / std::numbers::ln10));
GBL_TEST_CASE_END

GBL_TEST_CASE(fminf)
    GBL_TEST_VERIFY(shz::fminf(-3.0f, 12.0f) == -3.0f);
    GBL_TEST_VERIFY(shz::fminf(volatile_cast(-3.0f), volatile_cast(12.0f)) == -3.0f);
    GBL_TEST_VERIFY(shz::fminf(volatile_cast(12.0f), volatile_cast(-3.0f)) == -3.0f);
    GBL_TEST_VERIFY(shz::fminf(volatile_cast(8.0f),  volatile_cast(8.0f))  ==  8.0f);
    GBL_TEST_VERIFY(shz::fminf(volatile_cast(-1.0e30f), volatile_cast(1.0e30f)) == -1.0e30f);

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::fminf", bench_fn(shz::fminf),
                               "fminf", bench_fn(::fminf),
                               -3.0f, 12.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(fmaxf)
    GBL_TEST_VERIFY(shz::fmaxf(-3.0f, 12.0f) == 12.0f);
    GBL_TEST_VERIFY(shz::fmaxf(volatile_cast(-3.0f), volatile_cast(12.0f)) == 12.0f);
    GBL_TEST_VERIFY(shz::fmaxf(volatile_cast(12.0f), volatile_cast(-3.0f)) == 12.0f);
    GBL_TEST_VERIFY(shz::fmaxf(volatile_cast(8.0f),  volatile_cast(8.0f))  ==  8.0f);
    GBL_TEST_VERIFY(shz::fmaxf(volatile_cast(-1.0e30f), volatile_cast(1.0e30f)) == 1.0e30f);

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::fmaxf", bench_fn(shz::fmaxf),
                               "fmaxf", bench_fn(::fmaxf),
                               -3.0f, 12.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(equalf)
    GBL_TEST_VERIFY( shz::equalf(volatile_cast(1.0f),    volatile_cast(1.0f)));
    GBL_TEST_VERIFY( shz::equalf(volatile_cast(1.0f),    volatile_cast(1.005f)));
    GBL_TEST_VERIFY( shz::equalf(volatile_cast(0.001f),  volatile_cast(0.0011f)));
    GBL_TEST_VERIFY( shz::equalf(volatile_cast(1000.0f), volatile_cast(1005.0f)));
    GBL_TEST_VERIFY(!shz::equalf(volatile_cast(1.0f),    volatile_cast(1.02f)));
    GBL_TEST_VERIFY(!shz::equalf(volatile_cast(1000.0f), volatile_cast(1020.0f)));
    GBL_TEST_VERIFY(!shz::equalf(volatile_cast(-1.0f),   volatile_cast(1.0f)));

    GBL_TEST_VERIFY(
        (benchmark_cmp<bool>)("shz::equalf", bench_fn(shz::equalf),
                              "fabsf(a - b) < eps || rel",
                              [](float a, float b) {
                                  return fabsf(a - b) < SHZ_FLT_EPSILON ||
                                         fabsf(a - b) < SHZ_FLT_EPSILON * fmaxf(fabsf(a), fabsf(b));
                              },
                              1000.0f, 1005.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(equalf_abs)
    GBL_TEST_VERIFY( shz::equalf_abs(volatile_cast(1.0f),    volatile_cast(1.0f)));
    GBL_TEST_VERIFY( shz::equalf_abs(volatile_cast(1.0f),    volatile_cast(1.005f)));
    GBL_TEST_VERIFY( shz::equalf_abs(volatile_cast(0.001f),  volatile_cast(0.0011f)));
    GBL_TEST_VERIFY( shz::equalf_abs(volatile_cast(-0.004f), volatile_cast(0.004f)));
    GBL_TEST_VERIFY(!shz::equalf_abs(volatile_cast(1.0f),    volatile_cast(1.02f)));
    GBL_TEST_VERIFY(!shz::equalf_abs(volatile_cast(1000.0f), volatile_cast(1000.5f)));

    GBL_TEST_VERIFY(
        (benchmark_cmp<bool>)("shz::equalf_abs", bench_fn(shz::equalf_abs),
                              "fabsf(a - b) < eps",
                              [](float a, float b) { return fabsf(a - b) < SHZ_FLT_EPSILON; },
                              1.0f, 1.005f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(equalf_rel)
    GBL_TEST_VERIFY( shz::equalf_rel(volatile_cast(1.0f),    volatile_cast(1.005f)));
    GBL_TEST_VERIFY( shz::equalf_rel(volatile_cast(1000.0f), volatile_cast(1005.0f)));
    GBL_TEST_VERIFY( shz::equalf_rel(volatile_cast(-1.0e6f), volatile_cast(-1.005e6f)));
    GBL_TEST_VERIFY(!shz::equalf_rel(volatile_cast(1000.0f), volatile_cast(1020.0f)));
    GBL_TEST_VERIFY(!shz::equalf_rel(volatile_cast(0.001f),  volatile_cast(0.0011f)));
    GBL_TEST_VERIFY(!shz::equalf_rel(volatile_cast(-1.0f),   volatile_cast(1.0f)));

    GBL_TEST_VERIFY(
        (benchmark_cmp<bool>)("shz::equalf_rel", bench_fn(shz::equalf_rel),
                              "fabsf(a - b) < eps * max",
                              [](float a, float b) {
                                  return fabsf(a - b) < SHZ_FLT_EPSILON * fmaxf(fabsf(a), fabsf(b));
                              },
                              1000.0f, 1005.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(isnanf)
    auto no_fast_math = [&]() SHZ_NO_FAST_MATH SHZ_NO_INLINE {
        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_VERIFY( shz::isnanf(volatile_cast(NAN)));
        GBL_TEST_VERIFY( shz::isnanf(volatile_cast(-NAN)));
        GBL_TEST_VERIFY(!shz::isnanf(volatile_cast(INFINITY)));
        GBL_TEST_VERIFY(!shz::isnanf(volatile_cast(-INFINITY)));
        GBL_TEST_VERIFY(!shz::isnanf(volatile_cast(FLT_MAX)));
        GBL_TEST_VERIFY(!shz::isnanf(volatile_cast(1.0f)));
        GBL_TEST_VERIFY(!shz::isnanf(volatile_cast(0.0f)));
        GBL_CTX_END();
    };

    GBL_TEST_VERIFY(!shz::isnanf(volatile_cast(1.0f)));
    GBL_TEST_VERIFY(!shz::isnanf(volatile_cast(-3.5f)));
    GBL_TEST_VERIFY(!shz::isnanf(volatile_cast(0.0f)));
    GBL_TEST_VERIFY(!shz::isnanf(volatile_cast(FLT_MAX)));
    GBL_TEST_VERIFY(!shz::isnanf(volatile_cast(-FLT_MAX)));
    GBL_TEST_VERIFY(!shz::isnanf(volatile_cast(FLT_MIN)));

    GBL_TEST_CALL(no_fast_math());

    GBL_TEST_VERIFY(
        (benchmark_cmp<int>)("shz::isnanf", bench_fn(shz::isnanf),
                             "isnan", [](float x) -> int { return std::isnan(x); },
                             3.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(isinff)
    auto no_fast_math = [&]() SHZ_NO_FAST_MATH SHZ_NO_INLINE {
        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_VERIFY( shz::isinff(volatile_cast(INFINITY)));
        GBL_TEST_VERIFY( shz::isinff(volatile_cast(-INFINITY)));
        GBL_TEST_VERIFY(!shz::isinff(volatile_cast(NAN)));
        GBL_TEST_VERIFY(!shz::isinff(volatile_cast(FLT_MAX)));
        GBL_TEST_VERIFY(!shz::isinff(volatile_cast(-FLT_MAX)));
        GBL_TEST_VERIFY(!shz::isinff(volatile_cast(1.0f)));
        GBL_TEST_VERIFY(!shz::isinff(volatile_cast(0.0f)));
        GBL_CTX_END();
    };

    GBL_TEST_VERIFY(!shz::isinff(volatile_cast(1.0f)));
    GBL_TEST_VERIFY(!shz::isinff(volatile_cast(-3.5f)));
    GBL_TEST_VERIFY(!shz::isinff(volatile_cast(0.0f)));
    GBL_TEST_VERIFY(!shz::isinff(volatile_cast(FLT_MAX)));
    GBL_TEST_VERIFY(!shz::isinff(volatile_cast(-FLT_MAX)));
    GBL_TEST_VERIFY(!shz::isinff(volatile_cast(FLT_MIN)));

    GBL_TEST_CALL(no_fast_math());

    GBL_TEST_VERIFY(
        (benchmark_cmp<int>)("shz::isinff", bench_fn(shz::isinff),
                             "isinf", [](float x) -> int { return std::isinf(x); },
                             3.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(isfinitef)
    auto no_fast_math = [&]() SHZ_NO_FAST_MATH SHZ_NO_INLINE {
        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_VERIFY(!shz::isfinitef(volatile_cast(NAN)));
        GBL_TEST_VERIFY(!shz::isfinitef(volatile_cast(INFINITY)));
        GBL_TEST_VERIFY(!shz::isfinitef(volatile_cast(-INFINITY)));
        GBL_TEST_VERIFY( shz::isfinitef(volatile_cast(FLT_MAX)));
        GBL_TEST_VERIFY( shz::isfinitef(volatile_cast(-FLT_MAX)));
        GBL_TEST_VERIFY( shz::isfinitef(volatile_cast(1.0f)));
        GBL_TEST_VERIFY( shz::isfinitef(volatile_cast(0.0f)));
        GBL_CTX_END();
    };

    GBL_TEST_VERIFY(shz::isfinitef(volatile_cast(1.0f)));
    GBL_TEST_VERIFY(shz::isfinitef(volatile_cast(-3.5f)));
    GBL_TEST_VERIFY(shz::isfinitef(volatile_cast(0.0f)));
    GBL_TEST_VERIFY(shz::isfinitef(volatile_cast(FLT_MAX)));
    GBL_TEST_VERIFY(shz::isfinitef(volatile_cast(-FLT_MAX)));
    GBL_TEST_VERIFY(shz::isfinitef(volatile_cast(FLT_MIN)));

    GBL_TEST_CALL(no_fast_math());

    GBL_TEST_VERIFY(
        (benchmark_cmp<int>)("shz::isfinitef", bench_fn(shz::isfinitef),
                             "isfinite", [](float x) -> int { return std::isfinite(x); },
                             3.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(fpclassifyf)
    auto no_fast_math = [&]() SHZ_NO_FAST_MATH SHZ_NO_INLINE {
        GBL_CTX_BEGIN(pCtx);
        const float subnormal = volatile_cast(FLT_MIN * 0.5f);

        GBL_TEST_VERIFY(shz::fpclassifyf(volatile_cast(NAN))       == FP_NAN);
        GBL_TEST_VERIFY(shz::fpclassifyf(volatile_cast(INFINITY))  == FP_INFINITE);
        GBL_TEST_VERIFY(shz::fpclassifyf(volatile_cast(-INFINITY)) == FP_INFINITE);
        GBL_TEST_VERIFY(shz::fpclassifyf(volatile_cast(FLT_MAX))   == FP_NORMAL);
        GBL_TEST_VERIFY(shz::fpclassifyf(volatile_cast(1.0f))      == FP_NORMAL);
        GBL_TEST_VERIFY(shz::fpclassifyf(volatile_cast(0.0f))      == FP_ZERO);
        GBL_TEST_VERIFY(shz::fpclassifyf(subnormal) == ((subnormal == 0.0f)? FP_ZERO : FP_SUBNORMAL));
        GBL_TEST_VERIFY(shz::fpclassifyf(-subnormal) == ((subnormal == 0.0f)? FP_ZERO : FP_SUBNORMAL));
        std::println("\tFLT_MIN / 2: (x == 0.0f) = {}, shz::fpclassifyf() = {}, fpclassify() = {} [FP_ZERO = {}, FP_SUBNORMAL = {}]",
                     subnormal == 0.0f, shz::fpclassifyf(subnormal), std::fpclassify(subnormal), FP_ZERO, FP_SUBNORMAL);
        GBL_CTX_END();
    };

    GBL_TEST_VERIFY(shz::fpclassifyf(volatile_cast(1.0f))     == FP_NORMAL);
    GBL_TEST_VERIFY(shz::fpclassifyf(volatile_cast(-3.5f))    == FP_NORMAL);
    GBL_TEST_VERIFY(shz::fpclassifyf(volatile_cast(FLT_MAX))  == FP_NORMAL);
    GBL_TEST_VERIFY(shz::fpclassifyf(volatile_cast(-FLT_MAX)) == FP_NORMAL);
    GBL_TEST_VERIFY(shz::fpclassifyf(volatile_cast(FLT_MIN))  == FP_NORMAL);
    GBL_TEST_VERIFY(shz::fpclassifyf(volatile_cast(-FLT_MIN)) == FP_NORMAL);
    GBL_TEST_VERIFY(shz::fpclassifyf(volatile_cast(0.0f))     == FP_ZERO);

    GBL_TEST_CALL(no_fast_math());

    GBL_TEST_VERIFY(
        (benchmark_cmp<int>)("shz::fpclassifyf", bench_fn(shz::fpclassifyf),
                             "fpclassify", [](float x) -> int { return std::fpclassify(x); },
                             3.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(isnormalf)
    auto no_fast_math = [&]() SHZ_NO_FAST_MATH SHZ_NO_INLINE {
        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_VERIFY(!shz::isnormalf(volatile_cast(NAN)));
        GBL_TEST_VERIFY(!shz::isnormalf(volatile_cast(INFINITY)));
        GBL_TEST_VERIFY(!shz::isnormalf(volatile_cast(-INFINITY)));
        GBL_TEST_VERIFY(!shz::isnormalf(volatile_cast(FLT_MIN * 0.5f)));
        GBL_CTX_END();
    };

    GBL_TEST_VERIFY( shz::isnormalf(volatile_cast(1.0f)));
    GBL_TEST_VERIFY( shz::isnormalf(volatile_cast(-3.5f)));
    GBL_TEST_VERIFY( shz::isnormalf(volatile_cast(FLT_MAX)));
    GBL_TEST_VERIFY( shz::isnormalf(volatile_cast(-FLT_MAX)));
    GBL_TEST_VERIFY( shz::isnormalf(volatile_cast(FLT_MIN)));
    GBL_TEST_VERIFY( shz::isnormalf(volatile_cast(-FLT_MIN)));
    GBL_TEST_VERIFY(!shz::isnormalf(volatile_cast(0.0f)));

    GBL_TEST_CALL(no_fast_math());

    GBL_TEST_VERIFY(
        (benchmark_cmp<int>)("shz::isnormalf", bench_fn(shz::isnormalf),
                             "isnormal", [](float x) -> int { return std::isnormal(x); },
                             3.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(issubnormalf)
    auto no_fast_math = [&]() SHZ_NO_FAST_MATH SHZ_NO_INLINE {
        GBL_CTX_BEGIN(pCtx);
        const float subnormal = volatile_cast(FLT_MIN * 0.5f);

        GBL_TEST_VERIFY(!shz::issubnormalf(volatile_cast(NAN)));
        GBL_TEST_VERIFY(!shz::issubnormalf(volatile_cast(INFINITY)));
        GBL_TEST_VERIFY(!shz::issubnormalf(volatile_cast(-INFINITY)));
        GBL_TEST_VERIFY(!!shz::issubnormalf(subnormal)  == (subnormal != 0.0f));
        GBL_TEST_VERIFY(!!shz::issubnormalf(-subnormal) == (subnormal != 0.0f));
        std::println("\tFLT_MIN / 2: (x == 0.0f) = {}, shz::issubnormalf() = {}, fpclassify() == FP_SUBNORMAL = {}",
                     subnormal == 0.0f, shz::issubnormalf(subnormal), std::fpclassify(subnormal) == FP_SUBNORMAL);
        GBL_CTX_END();
    };

    GBL_TEST_VERIFY(!shz::issubnormalf(volatile_cast(1.0f)));
    GBL_TEST_VERIFY(!shz::issubnormalf(volatile_cast(-3.5f)));
    GBL_TEST_VERIFY(!shz::issubnormalf(volatile_cast(FLT_MIN)));
    GBL_TEST_VERIFY(!shz::issubnormalf(volatile_cast(-FLT_MAX)));
    GBL_TEST_VERIFY(!shz::issubnormalf(volatile_cast(0.0f)));

    GBL_TEST_CALL(no_fast_math());

    GBL_TEST_VERIFY(
        (benchmark_cmp<int>)("shz::issubnormalf", bench_fn(shz::issubnormalf),
                             "fpclassify() == FP_SUBNORMAL",
                             [](float x) -> int { return std::fpclassify(x) == FP_SUBNORMAL; },
                             3.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(iszerof)
    const float subnormal = volatile_cast(FLT_MIN * 0.5f);

    GBL_TEST_VERIFY( shz::iszerof(volatile_cast(0.0f)));
    GBL_TEST_VERIFY( shz::iszerof(volatile_cast(-0.0f)));
    GBL_TEST_VERIFY(!shz::iszerof(volatile_cast(1.0f)));
    GBL_TEST_VERIFY(!shz::iszerof(volatile_cast(-3.5f)));
    GBL_TEST_VERIFY(!shz::iszerof(volatile_cast(FLT_MIN)));
    GBL_TEST_VERIFY(!shz::iszerof(volatile_cast(-FLT_MAX)));
    GBL_TEST_VERIFY(!!shz::iszerof(subnormal) == (subnormal == 0.0f));

    GBL_TEST_VERIFY(
        (benchmark_cmp<int>)("shz::iszerof", bench_fn(shz::iszerof),
                             "x == 0.0f", [](float x) -> int { return x == 0.0f; },
                             3.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(signbitf)
    GBL_TEST_VERIFY(!shz::signbitf(volatile_cast(1.0f)));
    GBL_TEST_VERIFY( shz::signbitf(volatile_cast(-3.5f)));
    GBL_TEST_VERIFY(!shz::signbitf(volatile_cast(0.0f)));
    GBL_TEST_VERIFY( shz::signbitf(volatile_cast(-0.0f)));
    GBL_TEST_VERIFY(!shz::signbitf(volatile_cast(FLT_MAX)));
    GBL_TEST_VERIFY( shz::signbitf(volatile_cast(-FLT_MIN)));
    GBL_TEST_VERIFY(!shz::signbitf(volatile_cast(INFINITY)));
    GBL_TEST_VERIFY( shz::signbitf(volatile_cast(-INFINITY)));
    GBL_TEST_VERIFY(!shz::signbitf(volatile_cast(NAN)));
    GBL_TEST_VERIFY( shz::signbitf(volatile_cast(-NAN)));

    GBL_TEST_VERIFY(
        (benchmark_cmp<int>)("shz::signbitf", bench_fn(shz::signbitf),
                             "signbit", [](float x) -> int { return std::signbit(x); },
                             -3.0f)
    );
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

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::floorf", bench_fn(shz::floorf),
                               "floorf", bench_fn(floorf),
                               -0.8f)
    );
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

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::ceilf", bench_fn(shz::ceilf),
                               "ceilf", bench_fn(ceilf),
                               99.0f)
    );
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

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::roundf", bench_fn(shz::roundf),
                               "roundf", bench_fn(roundf),
                               -1234.567f)
    );
    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::roundf (|x| >= 2^23)", bench_fn(shz::roundf),
                               "roundf", bench_fn(roundf),
                               -3.0e9f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(truncf)
    auto test = [&](float value_, float expected) {
        volatile float value = value_;
        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_VERIFY(shz::truncf(value) == expected);
        GBL_CTX_END();
    };

    GBL_TEST_CALL(test( 1.8f,          1.0f));
    GBL_TEST_CALL(test(-1.8f,         -1.0f));
    GBL_TEST_CALL(test( 0.3f,          0.0f));
    GBL_TEST_CALL(test( 8388607.5f,    8388607.0f));
    GBL_TEST_CALL(test(-8388607.5f,   -8388607.0f));
    GBL_TEST_CALL(test( 2147483648.0f, 2147483648.0f));
    GBL_TEST_CALL(test(-2147483904.0f,-2147483904.0f));
    GBL_TEST_CALL(test( 3.0e9f,        3.0e9f));
    GBL_TEST_CALL(test(-1.0e20f,      -1.0e20f));
    GBL_TEST_CALL(test( 3.4e38f,       3.4e38f));

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::truncf", bench_fn(shz::truncf),
                               "truncf", bench_fn(truncf),
                               -1234.567f)
    );
    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::truncf (|x| >= 2^23)", bench_fn(shz::truncf),
                               "truncf", bench_fn(truncf),
                               3.0e9f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(remainderf)
    auto test = [&](float num_, float denom_, float expected) {
        volatile float num = num_;
        volatile float denom = denom_;
        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_VERIFY(shz::equalf(shz::remainderf(num, denom), expected));
        GBL_CTX_END();
    };

    GBL_TEST_CALL(test( 7.0f,  3.0f,  1.0f));
    GBL_TEST_CALL(test( 8.0f,  3.0f, -1.0f));
    GBL_TEST_CALL(test(-7.0f,  3.0f, -1.0f));
    GBL_TEST_CALL(test(-8.0f,  3.0f,  1.0f));
    GBL_TEST_CALL(test( 7.0f, -3.0f,  1.0f));
    GBL_TEST_CALL(test(-7.0f, -3.0f, -1.0f));
    GBL_TEST_CALL(test(-8.0f, -3.0f,  1.0f));
    GBL_TEST_CALL(test( 0.0f,  3.0f,  0.0f));
    GBL_TEST_CALL(test( 6.0f,  3.0f,  0.0f));
    GBL_TEST_CALL(test(-6.0f,  3.0f,  0.0f));
    GBL_TEST_CALL(test( 1.0f,  3.0f,  1.0f));
    GBL_TEST_CALL(test(-1.0f,  3.0f, -1.0f));
    GBL_TEST_CALL(test( 2.0f,  3.0f, -1.0f));
    GBL_TEST_CALL(test(-2.0f,  3.0f,  1.0f));
    GBL_TEST_CALL(test( 5.5f,  2.0f, -0.5f));
    GBL_TEST_CALL(test(-3.5f,  2.0f,  0.5f));

    GBL_TEST_VERIFY(shz::fabsf(shz::remainderf(volatile_cast( 10.0f), volatile_cast(3.0f))) <= 1.5f);
    GBL_TEST_VERIFY(shz::fabsf(shz::remainderf(volatile_cast(-10.0f), volatile_cast(3.0f))) <= 1.5f);

    GBL_TEST_VERIFY(shz::remainderf(volatile_cast( 2.5f), volatile_cast(1.0f)) ==  0.5f);
    GBL_TEST_VERIFY(shz::remainderf(volatile_cast( 3.5f), volatile_cast(1.0f)) == -0.5f);
    GBL_TEST_VERIFY(shz::remainderf(volatile_cast(-2.5f), volatile_cast(1.0f)) == -0.5f);
    GBL_TEST_VERIFY(shz::remainderf(volatile_cast( 9.0f), volatile_cast(6.0f)) == -3.0f);

    GBL_TEST_CALL(test( 1.0e10f,  3.0f,  1.0f));
    GBL_TEST_CALL(test( 1.0e10f, -3.0f,  1.0f));
    GBL_TEST_CALL(test( 3.0e9f,   7.0f, -3.0f));
    GBL_TEST_CALL(test(-1.0e30f,  0.7f, -remainderf(1.0e30f, 0.7f)));

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::remainderf", bench_fn(shz::remainderf),
                               "remainderf", bench_fn(remainderf),
                               7.0f, 3.0f)
    );
    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::remainderf (|q| >= 4096)", bench_fn(shz::remainderf),
                               "remainderf", bench_fn(remainderf),
                               1.0e10f, 3.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(fmodf)
    auto test = [&](float num_, float denom_, float expected) {
        volatile float num = num_;
        volatile float denom = denom_;
        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_VERIFY(shz::equalf(shz::fmodf(num, denom), expected));
        GBL_CTX_END();
    };

    auto terminates = [&](float num_, float denom_) {
        volatile float num = num_;
        volatile float denom = denom_;
        volatile float result = shz::fmodf(num, denom);
        (void)result;
    };

    GBL_TEST_CALL(test( 7.0f,  3.0f,  1.0f));
    GBL_TEST_CALL(test(-7.0f,  3.0f, -1.0f));
    GBL_TEST_CALL(test( 7.0f, -3.0f,  1.0f));
    GBL_TEST_CALL(test(-7.0f, -3.0f, -1.0f));
    GBL_TEST_CALL(test( 0.0f,  5.0f,  0.0f));
    GBL_TEST_CALL(test( 2.0f,  5.0f,  2.0f));
    GBL_TEST_CALL(test(-2.0f,  5.0f, -2.0f));
    GBL_TEST_CALL(test( 2.0f, -5.0f,  2.0f));
    GBL_TEST_CALL(test( 9.0f,  3.0f,  0.0f));
    GBL_TEST_CALL(test(-9.0f,  3.0f,  0.0f));
    GBL_TEST_CALL(test( 5.0f,  5.0f,  0.0f));
    GBL_TEST_CALL(test(10.0f,  5.0f,  0.0f));
    GBL_TEST_CALL(test(15.0f,  5.0f,  0.0f));
    GBL_TEST_CALL(test( 5.5f,  2.0f,  1.5f));
    GBL_TEST_CALL(test(-5.5f,  2.0f, -1.5f));
    GBL_TEST_CALL(test( 5.5f, -2.0f,  1.5f));
    GBL_TEST_CALL(test( 5.0f,  1.5f,  0.5f));
    GBL_TEST_CALL(test( 8.0f,  3.0f,  2.0f));
    GBL_TEST_CALL(test(-8.0f,  3.0f, -2.0f));

    GBL_TEST_CALL(test( 1.0e10f,  3.0f,  1.0f));
    GBL_TEST_CALL(test(-1.0e10f,  3.0f, -1.0f));
    GBL_TEST_CALL(test( 3.0e9f,   7.0f,  4.0f));
    GBL_TEST_CALL(test(-3.0e9f,  -7.0f, -4.0f));
    GBL_TEST_CALL(test( 1.0e30f,  0.7f,  0.476821f));
    GBL_TEST_CALL(test( 3.4e38f,  1.0e-10f, fmodf(3.4e38f, 1.0e-10f)));

    GBL_TEST_CALL(test( 4095.5f,   1.0f,  0.5f));
    GBL_TEST_CALL(test( 4096.5f,   1.0f,  0.5f));
    GBL_TEST_CALL(test(-12289.25f, 3.0f, -1.25f));

    terminates( 5.0f, 0.0f);
    terminates(-5.0f, 0.0f);
    terminates( 3.4e38f, 0.0f);
    terminates( INFINITY, 3.0f);
    terminates(-INFINITY, 3.0f);
    terminates( INFINITY, 0.0f);

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::fmodf", bench_fn(shz::fmodf),
                               "fmodf", bench_fn(fmodf),
                               -5.0f, 2.0f)
    );
    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::fmodf (|q| >= 4096)", bench_fn(shz::fmodf),
                               "fmodf", bench_fn(fmodf),
                               1.0e10f, 3.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(remquof)
    auto test = [&](float num, float denom, float expected_rem, int expected_quot) {
        int quot;
        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_VERIFY(shz::remquof(volatile_cast(num), volatile_cast(denom), &quot) == expected_rem);
        GBL_TEST_VERIFY(quot == expected_quot);
        GBL_CTX_END();
    };

    auto matches_libc = [&](float num, float denom) {
        int quot, ref_quot;
        GBL_CTX_BEGIN(pCtx);
        const float rem     = shz::remquof(volatile_cast(num), volatile_cast(denom), &quot);
        const float ref_rem = ::remquof(volatile_cast(num), volatile_cast(denom), &ref_quot);
        GBL_TEST_VERIFY(rem == ref_rem);
        GBL_TEST_VERIFY((quot < 0) == (ref_quot < 0));
        GBL_TEST_VERIFY(((quot ^ ref_quot) & 0x7) == 0);
        GBL_CTX_END();
    };

    GBL_TEST_CALL(test( 7.0f,  3.0f,  1.0f,  2));
    GBL_TEST_CALL(test( 8.0f,  3.0f, -1.0f,  3));
    GBL_TEST_CALL(test(-7.0f,  3.0f, -1.0f, -2));
    GBL_TEST_CALL(test( 7.0f, -3.0f,  1.0f, -2));
    GBL_TEST_CALL(test(-8.0f, -3.0f,  1.0f,  3));
    GBL_TEST_CALL(test( 6.0f,  3.0f,  0.0f,  2));
    GBL_TEST_CALL(test( 2.5f,  1.0f,  0.5f,  2));
    GBL_TEST_CALL(test( 3.5f,  1.0f, -0.5f,  4));

    GBL_TEST_CALL(test( 12345678.0f, 7.0f, 2.0f,  1763668));
    GBL_TEST_CALL(test(-9999999.0f,  3.0f, 0.0f, -3333333));
    GBL_TEST_CALL(test( 16000000.0f, 3.0f, 1.0f,  5333333));
    GBL_TEST_CALL(test( 16777215.0f, 1.5f, 0.0f,  11184810));

    GBL_TEST_CALL(matches_libc( 7.0f,         3.0f));
    GBL_TEST_CALL(matches_libc(-8.0f,         3.0f));
    GBL_TEST_CALL(matches_libc( 12345678.0f,  7.0f));
    GBL_TEST_CALL(matches_libc(-9999999.0f,   3.0f));
    GBL_TEST_CALL(matches_libc( 16000000.0f, -3.0f));
    GBL_TEST_CALL(matches_libc( 16777215.0f,  1.5f));

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::remquof",
                               [](float num, float denom) {
                                   int quot;
                                   const float rem = shz::remquof(num, denom, &quot);
                                   return rem + static_cast<float>(quot);
                               },
                               "remquof",
                               [](float num, float denom) {
                                   int quot;
                                   const float rem = ::remquof(num, denom, &quot);
                                   return rem + static_cast<float>(quot);
                               },
                               8.0f, 3.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(fremquof)
    auto test = [&](float num, float denom, float expected_rem, float expected_quot) {
        float quot;
        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_VERIFY(shz::fremquof(volatile_cast(num), volatile_cast(denom), &quot) == expected_rem);
        GBL_TEST_VERIFY(quot == expected_quot);
        GBL_CTX_END();
    };

    GBL_TEST_CALL(test( 7.0f,  3.0f,  1.0f,  2.0f));
    GBL_TEST_CALL(test( 8.0f,  3.0f, -1.0f,  3.0f));
    GBL_TEST_CALL(test(-7.0f,  3.0f, -1.0f, -2.0f));
    GBL_TEST_CALL(test( 7.0f, -3.0f,  1.0f, -2.0f));
    GBL_TEST_CALL(test(-8.0f, -3.0f,  1.0f,  3.0f));
    GBL_TEST_CALL(test( 6.0f,  3.0f,  0.0f,  2.0f));
    GBL_TEST_CALL(test( 2.5f,  1.0f,  0.5f,  2.0f));
    GBL_TEST_CALL(test( 3.5f,  1.0f, -0.5f,  4.0f));

    GBL_TEST_CALL(test( 12345678.0f, 7.0f, 2.0f,  1763668.0f));
    GBL_TEST_CALL(test(-9999999.0f,  3.0f, 0.0f, -3333333.0f));
    GBL_TEST_CALL(test( 16000000.0f, 3.0f, 1.0f,  5333333.0f));
    GBL_TEST_CALL(test( 16777215.0f, 1.5f, 0.0f,  11184810.0f));

    {
        float quot;
        GBL_TEST_VERIFY(shz::fremquof(volatile_cast(1.0e10f), volatile_cast(3.0f), &quot) == 1.0f);
        GBL_TEST_VERIFY(shz::fabsf(quot - 3333333333.0f) <= 1.0e-5f * 3333333333.0f);
    }

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::fremquof",
                               [](float num, float denom) {
                                   float quot;
                                   const float rem = shz::fremquof(num, denom, &quot);
                                   return rem + quot;
                               },
                               "remquof",
                               [](float num, float denom) {
                                   int quot;
                                   const float rem = ::remquof(num, denom, &quot);
                                   return rem + static_cast<float>(quot);
                               },
                               8.0f, 3.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(clampf)
    GBL_TEST_VERIFY(shz::clampf(-3.0f, 0.0f, 1.0f) == 0.0f);
    GBL_TEST_VERIFY(shz::clampf(volatile_cast(-3.0f), volatile_cast(  0.0f), volatile_cast( 1.0f)) ==  0.0f);
    GBL_TEST_VERIFY(shz::clampf(volatile_cast( 3.0f), volatile_cast(  0.0f), volatile_cast( 1.0f)) ==  1.0f);
    GBL_TEST_VERIFY(shz::clampf(volatile_cast( 0.5f), volatile_cast(  0.0f), volatile_cast( 1.0f)) ==  0.5f);
    GBL_TEST_VERIFY(shz::clampf(volatile_cast(12.0f), volatile_cast(-13.0f), volatile_cast(33.0f)) == 12.0f);
    GBL_TEST_VERIFY(shz::clampf(volatile_cast(-20.0f),volatile_cast(-13.0f), volatile_cast(33.0f)) == -13.0f);

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::clampf", bench_fn(shz::clampf),
                               "glm_clamp", bench_fn(glm_clamp),
                               12.0f, -13.0f, 33.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(normalizef)
    auto raymath = [](float value, float start, float end) {
        return (value - start) / (end - start);
    };

    GBL_TEST_COMPARE(shz::normalizef(volatile_cast(-3.0f), volatile_cast(0.0f), volatile_cast(1.0f)), -3.0f);
    GBL_TEST_VERIFY(shz::normalizef(volatile_cast(5.0f), volatile_cast(2.0f), volatile_cast(2.0f)) == 1.0f);

    for(auto [value, from, to] : { std::array{ 12.0f, -12.0f,  24.0f },
                                   std::array{  0.0f,   0.0f,  10.0f },
                                   std::array{ 10.0f,   0.0f,  10.0f },
                                   std::array{  2.5f,   0.0f,  10.0f },
                                   std::array{ 12.0f,  24.0f, -12.0f },
                                   std::array{ -5.0f,   5.0f, -15.0f },
                                   std::array{ 30.0f,   0.0f,  10.0f } })
        GBL_TEST_ERRORF(shz::normalizef(volatile_cast(value), volatile_cast(from), volatile_cast(to)),
                        raymath(value, from, to), 1e-4f, GBL_TEST_ERROR_FUZZY);

    (benchmark_cmp<float>)("shz::normalizef", bench_fn(shz::normalizef),
                           "raymath Normalize", bench_fn(raymath),
                           12.0f, -12.0f, 24.0f);
GBL_TEST_CASE_END

GBL_TEST_CASE(normalizef_fsrra)
    auto raymath = [](float value, float start, float end) {
        return (value - start) / (end - start);
    };

    for(auto [value, from, to] : { std::array{ 12.0f, -12.0f,  24.0f },
                                   std::array{  0.0f,   0.0f,  10.0f },
                                   std::array{ 10.0f,   0.0f,  10.0f },
                                   std::array{  2.5f,   0.0f,  10.0f },
                                   std::array{ -3.0f,   0.0f,   1.0f },
                                   std::array{ 30.0f,   0.0f,  10.0f } })
        GBL_TEST_ERRORF(shz::normalizef_fsrra(volatile_cast(value), volatile_cast(from), volatile_cast(to)),
                        raymath(value, from, to), 1e-4f, GBL_TEST_ERROR_FUZZY);

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::normalizef_fsrra", bench_fn(shz::normalizef_fsrra),
                               "raymath Normalize", bench_fn(raymath),
                               12.0f, -12.0f, 24.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(remapf)
    auto raymath = [](float value, float inputStart, float inputEnd, float outputStart, float outputEnd) {
        return (value - inputStart) / (inputEnd - inputStart) * (outputEnd - outputStart) + outputStart;
    };

    for(auto [value, in0, in1, out0, out1] : { std::array{  5.0f,  0.0f, 10.0f,   0.0f, 100.0f },
                                               std::array{  0.0f,  0.0f, 10.0f, -50.0f,  50.0f },
                                               std::array{ 10.0f,  0.0f, 10.0f, -50.0f,  50.0f },
                                               std::array{  2.0f, 10.0f,  0.0f,   0.0f,   1.0f },
                                               std::array{  2.0f,  0.0f, 10.0f,   1.0f,   0.0f },
                                               std::array{ -4.0f, -8.0f,  8.0f, 100.0f, 200.0f },
                                               std::array{ 15.0f,  0.0f, 10.0f,   0.0f,   1.0f } })
        GBL_TEST_ERRORF(shz::remapf(volatile_cast(value), volatile_cast(in0), volatile_cast(in1),
                                    volatile_cast(out0), volatile_cast(out1)),
                        raymath(value, in0, in1, out0, out1), 1e-4f, GBL_TEST_ERROR_FUZZY);

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::remapf", bench_fn(shz::remapf),
                               "raymath Remap", bench_fn(raymath),
                               -4.0f, -8.0f, 8.0f, 100.0f, 200.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(remapf_fsrra)
    auto raymath = [](float value, float inputStart, float inputEnd, float outputStart, float outputEnd) {
        return (value - inputStart) / (inputEnd - inputStart) * (outputEnd - outputStart) + outputStart;
    };

    for(auto [value, in0, in1, out0, out1] : { std::array{  5.0f,  0.0f, 10.0f,   0.0f, 100.0f },
                                               std::array{  0.0f,  0.0f, 10.0f, -50.0f,  50.0f },
                                               std::array{ 10.0f,  0.0f, 10.0f, -50.0f,  50.0f },
                                               std::array{  2.0f,  0.0f, 10.0f,   1.0f,   0.0f },
                                               std::array{ -4.0f, -8.0f,  8.0f, 100.0f, 200.0f },
                                               std::array{ 15.0f,  0.0f, 10.0f,   0.0f,   1.0f } })
        GBL_TEST_ERRORF(shz::remapf_fsrra(volatile_cast(value), volatile_cast(in0), volatile_cast(in1),
                                          volatile_cast(out0), volatile_cast(out1)),
                        raymath(value, in0, in1, out0, out1), 1e-4f, GBL_TEST_ERROR_FUZZY);

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::remapf_fsrra", bench_fn(shz::remapf_fsrra),
                               "raymath Remap", bench_fn(raymath),
                               -4.0f, -8.0f, 8.0f, 100.0f, 200.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(wrapf)
    auto raymath = [](float value, float min, float max) {
        return value - (max - min) * floorf((value - min) / (max - min));
    };

    auto test = [&](float value, float min, float max, float expected) {
        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_VERIFY(shz::equalf(shz::wrapf(volatile_cast(value), volatile_cast(min), volatile_cast(max)), expected));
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

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::wrapf", bench_fn(shz::wrapf),
                               "raymath Wrap", bench_fn(raymath),
                               370.0f, 0.0f, 360.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(wrapf_fsrra)
    auto raymath = [](float value, float min, float max) {
        return value - (max - min) * floorf((value - min) / (max - min));
    };

    auto test = [&](float value, float min, float max, float expected) {
        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_VERIFY(shz::equalf(shz::wrapf_fsrra(volatile_cast(value), volatile_cast(min), volatile_cast(max)), expected));
        GBL_CTX_END();
    };

    GBL_TEST_CALL(test( 370.0f,    0.0f, 360.0f,  10.0f));
    GBL_TEST_CALL(test( -10.0f,    0.0f, 360.0f, 350.0f));
    GBL_TEST_CALL(test( 720.0f,    0.0f, 360.0f,   0.0f));
    GBL_TEST_CALL(test(   5.0f,  -10.0f,  10.0f,   5.0f));
    GBL_TEST_CALL(test(  25.0f,  -10.0f,  10.0f,   5.0f));
    GBL_TEST_CALL(test( -25.0f,  -10.0f,  10.0f,  -5.0f));
    GBL_TEST_CALL(test( 1.0e12f,   0.0f, 360.0f, 144.0f));
    GBL_TEST_CALL(test(-1.0e12f,   0.0f, 360.0f, 216.0f));
    GBL_TEST_CALL(test( 3.0e9f,    0.0f,   7.0f,   4.0f));

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::wrapf_fsrra", bench_fn(shz::wrapf_fsrra),
                               "raymath Wrap", bench_fn(raymath),
                               370.0f, 0.0f, 360.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(fractf)
    auto test = [&](float value, float expected) {
        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_VERIFY(shz::fractf(volatile_cast(value)) == expected);
        GBL_CTX_END();
    };

    GBL_TEST_CALL(test( 1.25f,  0.25f));
    GBL_TEST_CALL(test(-1.25f,  0.75f));
    GBL_TEST_CALL(test( 0.5f,   0.5f));
    GBL_TEST_CALL(test(-0.5f,   0.5f));
    GBL_TEST_CALL(test( 3.0f,   0.0f));
    GBL_TEST_CALL(test(-3.0f,   0.0f));
    GBL_TEST_CALL(test( 0.0f,   0.0f));
    GBL_TEST_CALL(test( 3.0e9f, 0.0f));

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::fractf", bench_fn(shz::fractf),
                               "x - floorf(x)", [](float x) { return x - floorf(x); },
                               -1.25f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(signf)
    GBL_TEST_VERIFY(shz::signf(volatile_cast( 3.5f))    ==  1.0f);
    GBL_TEST_VERIFY(shz::signf(volatile_cast(-3.5f))    == -1.0f);
    GBL_TEST_VERIFY(shz::signf(volatile_cast( 0.0f))    ==  0.0f);
    GBL_TEST_VERIFY(shz::signf(volatile_cast( 1.0e-30f)) == 1.0f);
    GBL_TEST_VERIFY(shz::signf(volatile_cast(-1.0e30f)) == -1.0f);

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::signf", bench_fn(shz::signf),
                               "glm_signf", bench_fn(glm_signf),
                               -3.5f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(saturatef)
    GBL_TEST_VERIFY(shz::saturatef(volatile_cast(-0.5f)) == 0.0f);
    GBL_TEST_VERIFY(shz::saturatef(volatile_cast( 0.0f)) == 0.0f);
    GBL_TEST_VERIFY(shz::saturatef(volatile_cast( 0.25f)) == 0.25f);
    GBL_TEST_VERIFY(shz::saturatef(volatile_cast( 1.0f)) == 1.0f);
    GBL_TEST_VERIFY(shz::saturatef(volatile_cast( 7.0f)) == 1.0f);

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::saturatef", bench_fn(shz::saturatef),
                               "glm_clamp_zo", bench_fn(glm_clamp_zo),
                               0.25f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(fabsf)
    GBL_TEST_VERIFY(shz::fabsf(volatile_cast( 3.5f))    == 3.5f);
    GBL_TEST_VERIFY(shz::fabsf(volatile_cast(-3.5f))    == 3.5f);
    GBL_TEST_VERIFY(shz::fabsf(volatile_cast( 0.0f))    == 0.0f);
    GBL_TEST_VERIFY(shz::fabsf(volatile_cast(-1.0e30f)) == 1.0e30f);

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::fabsf", bench_fn(shz::fabsf),
                               "fabsf", bench_fn(::fabsf),
                               -3.5f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(copysignf)
    GBL_TEST_VERIFY(shz::copysignf(3.0f, -1.0f) == -3.0f);
    GBL_TEST_VERIFY(shz::copysignf(volatile_cast( 3.0f), volatile_cast(-1.0f)) == -3.0f);
    GBL_TEST_VERIFY(shz::copysignf(volatile_cast(-3.0f), volatile_cast( 1.0f)) ==  3.0f);
    GBL_TEST_VERIFY(shz::copysignf(volatile_cast(-3.0f), volatile_cast(-1.0f)) == -3.0f);
    GBL_TEST_VERIFY(shz::copysignf(volatile_cast( 3.0f), volatile_cast( 0.0f)) ==  3.0f);
    GBL_TEST_VERIFY(shz::copysignf(volatile_cast(-3.0f), volatile_cast( 1.0e-30f)) == 3.0f);

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::copysignf", bench_fn(shz::copysignf),
                               "copysignf", bench_fn(::copysignf),
                               3.0f, -1.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(fmaf)
    auto test = [&](float a, float b, float c) {
        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_ERRORF(shz::fmaf(volatile_cast(a), volatile_cast(b), volatile_cast(c)),
                        a * b + c, 0.01f, GBL_TEST_ERROR_ABSOLUTE);
        GBL_CTX_END();
    };

    GBL_TEST_VERIFY(shz::fmaf(volatile_cast(1.0f), volatile_cast( 2.0f), volatile_cast( 3.0f)) ==  5.0f);
    GBL_TEST_VERIFY(shz::fmaf(volatile_cast(0.0f), volatile_cast( 1.0f), volatile_cast( 4.0f)) ==  4.0f);
    GBL_TEST_VERIFY(shz::fmaf(volatile_cast(3.0f), volatile_cast(-1.0f), volatile_cast(-5.0f)) == -8.0f);
    GBL_TEST_VERIFY(shz::fmaf(volatile_cast(0.5f), volatile_cast( 0.5f), volatile_cast(-0.25f)) == 0.0f);
    GBL_TEST_VERIFY(shz::fmaf(3.0f, -1.0f, -5.0f) == -8.0f);

    for(int i = 0; i < 32; ++i)
        GBL_TEST_CALL(test(gblRandUniform(-100.0f, 100.0f), gblRandUniform(-100.0f, 100.0f), gblRandUniform(-100.0f, 100.0f)));

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::fmaf", bench_fn(shz::fmaf),
                               "fmaf", bench_fn(::fmaf),
                               3.0f, -1.0f, -5.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(opaquef)
    for(float value : { 0.0f, 1.0f, -3.5f, 1.0e30f, -1.0e-30f })
        GBL_TEST_VERIFY(shz::opaquef(volatile_cast(value)) == value);

    (benchmark_cmp<float>)("shz::opaquef", bench_fn(shz::opaquef),
                           "x", [](float x) { return x; },
                           -3.5f);
GBL_TEST_CASE_END

GBL_TEST_CASE(fdimf)
    GBL_TEST_VERIFY(shz::fdimf(volatile_cast( 5.0f), volatile_cast( 3.0f)) == 2.0f);
    GBL_TEST_VERIFY(shz::fdimf(volatile_cast( 3.0f), volatile_cast( 5.0f)) == 0.0f);
    GBL_TEST_VERIFY(shz::fdimf(volatile_cast(-1.0f), volatile_cast(-4.0f)) == 3.0f);
    GBL_TEST_VERIFY(shz::fdimf(volatile_cast(-4.0f), volatile_cast(-1.0f)) == 0.0f);
    GBL_TEST_VERIFY(shz::fdimf(volatile_cast( 2.0f), volatile_cast( 2.0f)) == 0.0f);

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::fdimf", bench_fn(shz::fdimf),
                               "fdimf", bench_fn(::fdimf),
                               5.0f, 3.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(hypotf)
    auto test = [&](float x, float y, float expected) {
        return shz::fabsf(shz::hypotf(volatile_cast(x), volatile_cast(y)) - expected) <= 1.0e-4f * expected;
    };

    GBL_TEST_VERIFY(test( 3.0f,     4.0f,    5.0f));
    GBL_TEST_VERIFY(test(-5.0f,    12.0f,    13.0f));
    GBL_TEST_VERIFY(test( 3.0e19f,  4.0e19f, 5.0e19f));
    GBL_TEST_VERIFY(test(-3.0e30f,  1.0f,    3.0e30f));
    GBL_TEST_VERIFY(test( 2.4e38f, -2.4e38f, 3.3941125e38f));

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::hypotf", bench_fn(shz::hypotf),
                               "hypotf", bench_fn(hypotf),
                               3.0f, 4.0f)
    );
    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::hypotf (|x| + |y| > 2^62)", bench_fn(shz::hypotf),
                               "hypotf", bench_fn(hypotf),
                               3.0e19f, 4.0e19f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(cbrtf)
    auto test = [&](float value) {
        const float expected = cbrtf(volatile_cast(value));

        return shz::fabsf(shz::cbrtf(volatile_cast(value)) - expected) <= 1.0e-4f * shz::fabsf(expected);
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

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::cbrtf", bench_fn(shz::cbrtf),
                               "cbrtf", bench_fn(cbrtf),
                               -0.125f)
    );
    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::cbrtf (|x| >= 2^126)", bench_fn(shz::cbrtf),
                               "cbrtf", bench_fn(cbrtf),
                               3.4e38f)
    );
    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::cbrtf (|x| < 2^-110)", bench_fn(shz::cbrtf),
                               "cbrtf", bench_fn(cbrtf),
                               1.0e-37f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(lerpf)
    GBL_TEST_VERIFY(shz::lerpf(volatile_cast(  0.0f), volatile_cast(  1.0f), volatile_cast(0.5f))  ==   0.5f);
    GBL_TEST_VERIFY(shz::lerpf(volatile_cast(  0.0f), volatile_cast(  0.0f), volatile_cast(1.0f))  ==   0.0f);
    GBL_TEST_VERIFY(shz::lerpf(volatile_cast(  1.0f), volatile_cast( -1.0f), volatile_cast(0.5f))  ==   0.0f);
    GBL_TEST_VERIFY(shz::lerpf(volatile_cast(-12.0f), volatile_cast( 33.0f), volatile_cast(1.0f))  ==  33.0f);
    GBL_TEST_VERIFY(shz::lerpf(volatile_cast( 12.0f), volatile_cast(-33.0f), volatile_cast(1.0f))  == -33.0f);
    GBL_TEST_VERIFY(shz::lerpf(volatile_cast( 12.0f), volatile_cast(-33.0f), volatile_cast(0.0f))  ==  12.0f);
    GBL_TEST_VERIFY(shz::lerpf(volatile_cast(  0.0f), volatile_cast( 10.0f), volatile_cast(1.5f))  ==  15.0f);
    GBL_TEST_VERIFY(shz::lerpf(volatile_cast(  0.0f), volatile_cast( 10.0f), volatile_cast(-0.5f)) ==  -5.0f);

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::lerpf", bench_fn(shz::lerpf),
                               "glm_lerp", bench_fn(glm_lerp),
                               -12.0f, 33.0f, 0.25f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(barycentric_lerpf)
    auto test = [&](float a, float b, float c, float u, float v, float expected) {
        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_ERRORF(shz::barycentric_lerpf(volatile_cast(a), volatile_cast(b), volatile_cast(c),
                                               volatile_cast(u), volatile_cast(v)),
                        expected, shz::fipr_max_error, GBL_TEST_ERROR_ABSOLUTE);
        GBL_CTX_END();
    };

    GBL_TEST_CALL(test(10.0f, 20.0f, 30.0f, 0.0f,        0.0f,        10.0f));
    GBL_TEST_CALL(test(10.0f, 20.0f, 30.0f, 1.0f,        0.0f,        20.0f));
    GBL_TEST_CALL(test(10.0f, 20.0f, 30.0f, 0.0f,        1.0f,        30.0f));
    GBL_TEST_CALL(test(10.0f, 20.0f, 30.0f, 1.0f / 3.0f, 1.0f / 3.0f, 20.0f));
    GBL_TEST_CALL(test(10.0f, 20.0f, 30.0f, 0.5f,        0.0f,        15.0f));
    GBL_TEST_CALL(test(10.0f, 20.0f, 30.0f, 0.5f,        0.5f,        25.0f));
    GBL_TEST_CALL(test(10.0f, 20.0f, 30.0f, 0.0f,        0.5f,        20.0f));

    for(int i = 0; i < 32; ++i) {
        const float a = gblRandUniform(-10.0f, 10.0f);
        const float b = gblRandUniform(-10.0f, 10.0f);
        const float c = gblRandUniform(-10.0f, 10.0f);
        const float u = gblRandUniform(0.0f, 1.0f);
        const float v = gblRandUniform(0.0f, 1.0f - u);

        GBL_TEST_CALL(test(a, b, c, u, v, a * (1.0f - u - v) + b * u + c * v));
    }

    (benchmark_cmp<float>)("shz::barycentric_lerpf", bench_fn(shz::barycentric_lerpf),
                           "a * w + b * u + c * v",
                           [](float a, float b, float c, float u, float v) {
                               return a * (1.0f - u - v) + b * u + c * v;
                           },
                           10.0f, 20.0f, 30.0f, 0.25f, 0.5f);
GBL_TEST_CASE_END

GBL_TEST_CASE(quadratic_roots)
    auto test = [&](float a, float b, float c, float expected1, float expected2) {
        float root1, root2;
        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_VERIFY(shz::quadratic_roots(volatile_cast(a), volatile_cast(b), volatile_cast(c), &root1, &root2));
        GBL_TEST_ERRORF(root1, expected1, 1e-3f, GBL_TEST_ERROR_FUZZY);
        GBL_TEST_ERRORF(root2, expected2, 1e-3f, GBL_TEST_ERROR_FUZZY);
        GBL_CTX_END();
    };

    GBL_TEST_CALL(test( 1.0f, -5.0f,   6.0f,  3.0f,         2.0f));
    GBL_TEST_CALL(test( 1.0f, -4.0f,   4.0f,  2.0f,         2.0f));
    GBL_TEST_CALL(test( 2.0f, -2.0f, -12.0f,  3.0f,        -2.0f));
    GBL_TEST_CALL(test(-1.0f,  0.0f,   4.0f, -2.0f,         2.0f));
    GBL_TEST_CALL(test( 1.0f,  0.0f,  -2.0f,  1.41421356f, -1.41421356f));
    GBL_TEST_CALL(test( 0.5f,  3.0f,   4.0f, -2.0f,        -4.0f));

    {
        float root1 = 1.0f, root2 = 1.0f;
        GBL_TEST_VERIFY(!shz::quadratic_roots(volatile_cast(1.0f), volatile_cast(0.0f), volatile_cast(1.0f), &root1, &root2));
        GBL_TEST_VERIFY(root1 == 0.0f && root2 == 0.0f);
    }

    GBL_TEST_VERIFY(
        (benchmark_cmp<shz::vec2>)("shz::quadratic_roots",
                                   [](float a, float b, float c) {
                                       float root1, root2;
                                       shz::quadratic_roots(a, b, c, &root1, &root2);
                                       return shz::vec2(root1, root2);
                                   },
                                   "quadratic formula",
                                   [](float a, float b, float c) {
                                       const float discriminant = b * b - 4.0f * a * c;

                                       if(discriminant < 0.0f)
                                           return shz::vec2(0.0f, 0.0f);

                                       const float root = sqrtf(discriminant);

                                       return shz::vec2((-b + root) / (2.0f * a), (-b - root) / (2.0f * a));
                                   },
                                   2.0f, -2.0f, -12.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(randf)
    int   seed = 0x1234;
    float sum  = 0.0f;

    for(int i = 0; i < 1024; ++i) {
        const float value = shz::randf(&seed);
        GBL_TEST_VERIFY(value >= 0.0f && value < 1.0f);
        sum += value;
    }

    GBL_TEST_VERIFY(seed != 0x1234);
    GBL_TEST_VERIFY(shz::fabsf(sum / 1024.0f - 0.5f) < 0.05f);

    {
        int seed1 = 0xbeef, seed2 = 0xbeef;
        GBL_TEST_VERIFY(shz::randf(&seed1) == shz::randf(&seed2));
        GBL_TEST_VERIFY(seed1 == seed2);
        GBL_TEST_VERIFY(shz::randf(&seed1) != shz::randf(&seed1));
    }

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::randf", [](int seed) { return shz::randf(&seed); },
                               "rand() / RAND_MAX", [](int) { return static_cast<float>(rand()) / static_cast<float>(RAND_MAX); },
                               0x1234)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(randf_range)
    int seed = 0x1234;

    for(int i = 0; i < 1024; ++i) {
        const float value = shz::randf_range(&seed, -5.0f, 10.0f);
        GBL_TEST_VERIFY(value >= -5.0f && value < 10.0f);
    }

    {
        int seed1 = 0xbeef, seed2 = 0xbeef;
        GBL_TEST_ERRORF(shz::randf_range(&seed1, volatile_cast(-5.0f), volatile_cast(10.0f)),
                        shz::randf(&seed2) * 15.0f - 5.0f, 1e-5f, GBL_TEST_ERROR_ABSOLUTE);
        GBL_TEST_VERIFY(seed1 == seed2);
    }

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::randf_range",
                               [](int seed, float min, float max) { return shz::randf_range(&seed, min, max); },
                               "min + (max - min) * rand() / RAND_MAX",
                               [](int, float min, float max) {
                                   return min + (max - min) * (static_cast<float>(rand()) / static_cast<float>(RAND_MAX));
                               },
                               0x1234, -5.0f, 10.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(stepf)
    auto test = [&](float x, float edge, float expected) {
        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_VERIFY(shz::stepf(volatile_cast(x), volatile_cast(edge)) == expected);
        GBL_CTX_END();
    };

    GBL_TEST_CALL(test( 1.0f,     1.0f,    1.0f));
    GBL_TEST_CALL(test( 0.0f,     1.0f,    0.0f));
    GBL_TEST_CALL(test( 1.0f,     0.0f,    1.0f));
    GBL_TEST_CALL(test( 0.5f,     1.0f,    0.0f));
    GBL_TEST_CALL(test( 1.0f,     0.5f,    1.0f));
    GBL_TEST_CALL(test( 0.0001f,  0.0001f, 1.0f));
    GBL_TEST_CALL(test( 0.0002f,  0.0001f, 1.0f));
    GBL_TEST_CALL(test( 0.0001f,  0.0002f, 0.0f));
    GBL_TEST_CALL(test(-2.0f,    -1.0f,    0.0f));
    GBL_TEST_CALL(test(-1.0f,    -1.0f,    1.0f));
    GBL_TEST_CALL(test( 0.0f,    -1.0f,    1.0f));
    GBL_TEST_CALL(test(-1.0f,     0.0f,    0.0f));

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::stepf", bench_fn(shz::stepf),
                               "glm_step", [](float x, float edge) { return glm_step(edge, x); },
                               0.5f, 1.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(smoothstepf)
    auto test = [&](float x, float edge0, float edge1, float expected) {
        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_VERIFY(shz::equalf(shz::smoothstepf(volatile_cast(x), volatile_cast(edge0), volatile_cast(edge1)), expected));
        GBL_CTX_END();
    };

    GBL_TEST_CALL(test(-1.0f, 0.0f, 1.0f, 0.0f));
    GBL_TEST_CALL(test( 2.0f, 0.0f, 1.0f, 1.0f));
    GBL_TEST_CALL(test( 0.0f, 1.0f, 1.0f, 0.0f));
    GBL_TEST_CALL(test( 4.0f, 2.0f, 6.0f, 0.5f));

    GBL_TEST_VERIFY(shz::smoothstepf(volatile_cast(0.0f),  0.0f, 1.0f) == 0.0f);
    GBL_TEST_VERIFY(shz::smoothstepf(volatile_cast(1.0f),  0.0f, 1.0f) == 1.0f);
    GBL_TEST_VERIFY(shz::smoothstepf(volatile_cast(0.5f),  0.0f, 1.0f) == 0.5f);
    GBL_TEST_VERIFY(shz::smoothstepf(volatile_cast(0.25f), 0.0f, 1.0f) == 0.15625f);
    GBL_TEST_VERIFY(shz::smoothstepf(volatile_cast(0.75f), 0.0f, 1.0f) == 0.84375f);
    GBL_TEST_VERIFY(shz::smoothstepf(volatile_cast(1.0f),  1.0f, 1.0f) == 1.0f);
    GBL_TEST_VERIFY(shz::smoothstepf(volatile_cast(2.0f),  2.0f, 6.0f) == 0.0f);
    GBL_TEST_VERIFY(shz::smoothstepf(volatile_cast(6.0f),  2.0f, 6.0f) == 1.0f);

    GBL_TEST_VERIFY(shz::smoothstepf(volatile_cast(0.25f), 0.0f, 1.0f) < shz::smoothstepf(volatile_cast(0.5f),  0.0f, 1.0f));
    GBL_TEST_VERIFY(shz::smoothstepf(volatile_cast(0.5f),  0.0f, 1.0f) < shz::smoothstepf(volatile_cast(0.75f), 0.0f, 1.0f));

    for(float x : { -1.0f, 2.0f, 0.0f, 1.0f })
        GBL_TEST_VERIFY(shz::smoothstepf(volatile_cast(x), 0.0f, 1.0f) == shz::smoothstepf_safe(volatile_cast(x), 0.0f, 1.0f));

    (benchmark_cmp<float>)("shz::smoothstepf", bench_fn(shz::smoothstepf),
                           "glm_smoothstep", [](float x, float edge0, float edge1) { return glm_smoothstep(edge0, edge1, x); },
                           0.25f, 0.0f, 17.0f);
GBL_TEST_CASE_END

GBL_TEST_CASE(smoothstepf_safe)
    auto test = [&](float x, float edge0, float edge1, float expected) {
        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_VERIFY(shz::equalf(shz::smoothstepf_safe(volatile_cast(x), volatile_cast(edge0), volatile_cast(edge1)), expected));
        GBL_CTX_END();
    };

    GBL_TEST_CALL(test(-1.0f, 0.0f, 1.0f, 0.0f));
    GBL_TEST_CALL(test( 2.0f, 0.0f, 1.0f, 1.0f));
    GBL_TEST_CALL(test( 0.0f, 1.0f, 1.0f, 0.0f));
    GBL_TEST_CALL(test( 4.0f, 2.0f, 6.0f, 0.5f));

    GBL_TEST_VERIFY(shz::smoothstepf_safe(volatile_cast(0.0f),  0.0f, 1.0f) == 0.0f);
    GBL_TEST_VERIFY(shz::smoothstepf_safe(volatile_cast(1.0f),  0.0f, 1.0f) == 1.0f);
    GBL_TEST_VERIFY(shz::smoothstepf_safe(volatile_cast(0.5f),  0.0f, 1.0f) == 0.5f);
    GBL_TEST_VERIFY(shz::smoothstepf_safe(volatile_cast(0.25f), 0.0f, 1.0f) == 0.15625f);
    GBL_TEST_VERIFY(shz::smoothstepf_safe(volatile_cast(0.75f), 0.0f, 1.0f) == 0.84375f);

    GBL_TEST_VERIFY(shz::smoothstepf_safe(volatile_cast(-1.0f),  1.0f, 0.0f) == 1.0f);
    GBL_TEST_VERIFY(shz::smoothstepf_safe(volatile_cast( 0.0f),  1.0f, 0.0f) == 1.0f);
    GBL_TEST_VERIFY(shz::smoothstepf_safe(volatile_cast( 1.0f),  1.0f, 0.0f) == 0.0f);
    GBL_TEST_VERIFY(shz::smoothstepf_safe(volatile_cast( 2.0f),  1.0f, 0.0f) == 0.0f);
    GBL_TEST_VERIFY(shz::smoothstepf_safe(volatile_cast( 0.5f),  1.0f, 0.0f) == 0.5f);
    GBL_TEST_VERIFY(shz::smoothstepf_safe(volatile_cast( 0.25f), 1.0f, 0.0f) == 0.84375f);
    GBL_TEST_VERIFY(shz::smoothstepf_safe(volatile_cast( 0.75f), 1.0f, 0.0f) == 0.15625f);

    GBL_TEST_VERIFY(shz::smoothstepf_safe(volatile_cast(1.0f), 1.0f, 1.0f) == 1.0f);
    GBL_TEST_VERIFY(shz::smoothstepf_safe(volatile_cast(2.0f), 2.0f, 6.0f) == 0.0f);
    GBL_TEST_VERIFY(shz::smoothstepf_safe(volatile_cast(6.0f), 2.0f, 6.0f) == 1.0f);

    GBL_TEST_VERIFY(shz::smoothstepf_safe(volatile_cast(0.25f), 0.0f, 1.0f) < shz::smoothstepf_safe(volatile_cast(0.5f),  0.0f, 1.0f));
    GBL_TEST_VERIFY(shz::smoothstepf_safe(volatile_cast(0.5f),  0.0f, 1.0f) < shz::smoothstepf_safe(volatile_cast(0.75f), 0.0f, 1.0f));
    GBL_TEST_VERIFY(shz::smoothstepf_safe(volatile_cast(0.25f), 1.0f, 0.0f) > shz::smoothstepf_safe(volatile_cast(0.5f),  1.0f, 0.0f));
    GBL_TEST_VERIFY(shz::smoothstepf_safe(volatile_cast(0.5f),  1.0f, 0.0f) > shz::smoothstepf_safe(volatile_cast(0.75f), 1.0f, 0.0f));

    (benchmark_cmp<float>)("shz::smoothstepf_safe", bench_fn(shz::smoothstepf_safe),
                           "glm_smoothstep", [](float x, float edge0, float edge1) { return glm_smoothstep(edge0, edge1, x); },
                           0.25f, 0.0f, 17.0f);
GBL_TEST_CASE_END

GBL_TEST_CASE(inv_sqrtf_fsrra)
    for(float value : { 1e-6f, 0.01f, 0.5f, 1.0f, 1.001f, 2.0f, 4.0f, 1234.5f, 333333.33f, 1e30f })
        GBL_TEST_ERRORF(shz::inv_sqrtf_fsrra(volatile_cast(value)), 1.0f / ::sqrtf(value), 1e-4f, GBL_TEST_ERROR_RELATIVE);

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::inv_sqrtf_fsrra", bench_fn(shz::inv_sqrtf_fsrra),
                               "1.0f / sqrtf", [](float x) { return 1.0f / ::sqrtf(x); },
                               1234.5f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(inv_sqrtf)
    GBL_TEST_VERIFY(shz::inv_sqrtf(volatile_cast(0.0f)) == 0.0f);

    for(float value : { 1e-6f, 0.01f, 0.5f, 1.0f, 1.001f, 2.0f, 4.0f, 1234.5f, 333333.33f, 1e30f })
        GBL_TEST_ERRORF(shz::inv_sqrtf(volatile_cast(value)), 1.0f / ::sqrtf(value), 1e-4f, GBL_TEST_ERROR_RELATIVE);

    (benchmark_cmp<float>)("shz::inv_sqrtf", bench_fn(shz::inv_sqrtf),
                           "1.0f / sqrtf", [](float x) { return 1.0f / ::sqrtf(x); },
                           1234.5f);
GBL_TEST_CASE_END

GBL_TEST_CASE(sqrtf_fsrra)
    for(float value : { 1e-6f, 0.01f, 0.5f, 1.0f, 2.0f, 3.0f, 4.0f, 1234.5f, 333333.33f, 1e30f })
        GBL_TEST_ERRORF(shz::sqrtf_fsrra(volatile_cast(value)), ::sqrtf(value), 1e-4f, GBL_TEST_ERROR_RELATIVE);

    (benchmark_cmp<float>)("shz::sqrtf_fsrra", bench_fn(shz::sqrtf_fsrra),
                           "sqrtf", [](float x) { return ::sqrtf(x); },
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

    for(float value : { 1e-6f, 0.01f, 0.5f, 1.0f, 2.0f, 3.0f, 4.0f, 1234.5f, 333333.33f, 1e30f })
        GBL_TEST_ERRORF(shz::sqrtf_fsrra_safe(volatile_cast(value)), ::sqrtf(value), 1e-4f, GBL_TEST_ERROR_RELATIVE);

    (benchmark_cmp<float>)("shz::sqrtf_fsrra_safe", bench_fn(shz::sqrtf_fsrra_safe),
                           "sqrtf", [](float x) { return ::sqrtf(x); },
                           1234.5f);
GBL_TEST_CASE_END

GBL_TEST_CASE(sqrtf)
    GBL_TEST_VERIFY(shz::sqrtf(volatile_cast(0.0f)) == 0.0f);
    GBL_TEST_VERIFY(shz::sqrtf(volatile_cast(1.0f)) == 1.0f);
    GBL_TEST_VERIFY(shz::sqrtf(volatile_cast(4.0f)) == 2.0f);

    for(float value : { 1e-6f, 0.01f, 0.5f, 2.0f, 3.0f, 1234.5f, 333333.33f, 1e30f })
        GBL_TEST_VERIFY(shz::equalf(shz::sqrtf(volatile_cast(value)), ::sqrtf(value)));

    (benchmark_cmp<float>)("shz::sqrtf", bench_fn(shz::sqrtf),
                           "sqrtf", [](float x) { return ::sqrtf(x); },
                           1234.5f);
GBL_TEST_CASE_END

GBL_TEST_CASE(invf)
    for(float value : { 333333.33f, 1.001f, 1.0f, 0.55f, 0.01f, -0.001f, -0.55f, -1.0f, -1.001f, -33333.33f })
        GBL_TEST_ERRORF(shz::invf(volatile_cast(value)), 1.0f / value, 1e-4f, GBL_TEST_ERROR_RELATIVE);

    (benchmark_cmp<float>)("shz::invf", bench_fn(shz::invf),
                           "1.0f / x", [](float x) { return 1.0f / x; },
                           7.89f);

    (benchmark_cmp<float>)("shz::invf", bench_fn(shz::invf),
                           "1.0f / x", [](float x) { return 1.0f / x; },
                           -7.89f);
GBL_TEST_CASE_END

GBL_TEST_CASE(invf_fsrra)
    for(float value : { 333333.33f, 1.001f, 1.0f, 0.55f, 0.01f, -0.001f, -0.55f, -1.0f, -1.001f, -33333.33f })
        GBL_TEST_ERRORF(shz::invf_fsrra(volatile_cast(value)), 1.0f / ::fabsf(value), 1e-4f, GBL_TEST_ERROR_RELATIVE);

    (benchmark_cmp<float>)("shz::invf_fsrra", bench_fn(shz::invf_fsrra),
                           "1.0f / x", [](float x) { return 1.0f / x; },
                           7.89f);
GBL_TEST_CASE_END

GBL_TEST_CASE(divf)
    for(auto [num, denom] : { std::array{ 1.0f,       333333.33f },
                              std::array{ 0.0f,       1.0f       },
                              std::array{ 0.001f,     1.001f     },
                              std::array{-3.0f,       0.55f      },
                              std::array{ 0.01f,      0.01f      },
                              std::array{ 9999.0f,   -0.001f     },
                              std::array{ 0.55f,     -0.55f      },
                              std::array{-1.0f,       0.3333f    },
                              std::array{-1.001f,    -0.666f     },
                              std::array{-33333.33f,  0.0001f    },
                              std::array{ 123.456f,  -789.0f     } })
        GBL_TEST_ERRORF(shz::divf(volatile_cast(num), volatile_cast(denom)), num / denom, 1e-4f, GBL_TEST_ERROR_FUZZY);

    (benchmark_cmp<float>)("shz::divf (+denom)", bench_fn(shz::divf),
                           "num / denom", [](float num, float denom) { return num / denom; },
                           -123.456f, 7.89f);

    (benchmark_cmp<float>)("shz::divf (-denom)", bench_fn(shz::divf),
                           "num / denom", [](float num, float denom) { return num / denom; },
                           123.456f, -7.89f);
GBL_TEST_CASE_END

GBL_TEST_CASE(divf_fsrra)
    for(auto [num, denom] : { std::array{ 1.0f,       333333.33f },
                              std::array{ 0.0f,       1.0f       },
                              std::array{ 0.001f,     1.001f     },
                              std::array{-3.0f,       0.55f      },
                              std::array{ 0.01f,      0.01f      },
                              std::array{ 9999.0f,   -0.001f     },
                              std::array{ 0.55f,     -0.55f      },
                              std::array{-1.0f,       0.3333f    },
                              std::array{-1.001f,     0.666f     },
                              std::array{-33333.33f,  0.0001f    } })
        GBL_TEST_ERRORF(shz::divf_fsrra(volatile_cast(num), volatile_cast(denom)), num / ::fabsf(denom), 1e-4f, GBL_TEST_ERROR_FUZZY);

    (benchmark_cmp<float>)("shz::divf_fsrra", bench_fn(shz::divf_fsrra),
                           "num / denom", [](float num, float denom) { return num / denom; },
                           -123.456f, 7.89f);
GBL_TEST_CASE_END

GBL_TEST_CASE(dot6f)
    auto test = [&](float x1, float y1, float z1, float x2, float y2, float z2) {
        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_ERRORF(shz::dot6f(volatile_cast(x1), volatile_cast(y1), volatile_cast(z1),
                                   volatile_cast(x2), volatile_cast(y2), volatile_cast(z2)),
                        x1 * x2 + y1 * y2 + z1 * z2, shz::fipr_max_error, GBL_TEST_ERROR_ABSOLUTE);
        GBL_CTX_END();
    };

    GBL_TEST_CALL(test( 1.0f,   2.0f, 3.0f,      1.0f,   2.0f, 3.0f));
    GBL_TEST_CALL(test(-1.0f,   2.0f, 3.333f,    1.0f, -22.0f, 3.0f));
    GBL_TEST_CALL(test(-1.0f,   0.0f, 3.333f,    1.0f, -22.0f, 3.0f));

    for(int i = 0; i < 32; ++i)
        GBL_TEST_CALL(test(gblRandUniform(-10.0f, 10.0f), gblRandUniform(-10.0f, 10.0f), gblRandUniform(-10.0f, 10.0f),
                           gblRandUniform(-10.0f, 10.0f), gblRandUniform(-10.0f, 10.0f), gblRandUniform(-10.0f, 10.0f)));

    (benchmark_cmp<float>)("shz::dot6f", bench_fn(shz::dot6f),
                           "x1 * x2 + y1 * y2 + z1 * z2",
                           [](float x1, float y1, float z1, float x2, float y2, float z2) {
                               return x1 * x2 + y1 * y2 + z1 * z2;
                           },
                           -1.0f, 2.0f, 3.333f, 1.0f, -22.0f, 3.0f);
GBL_TEST_CASE_END

GBL_TEST_CASE(dot8f)
    auto test = [&](float x1, float y1, float z1, float w1, float x2, float y2, float z2, float w2) {
        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_ERRORF(shz::dot8f(volatile_cast(x1), volatile_cast(y1), volatile_cast(z1), volatile_cast(w1),
                                   volatile_cast(x2), volatile_cast(y2), volatile_cast(z2), volatile_cast(w2)),
                        x1 * x2 + y1 * y2 + z1 * z2 + w1 * w2, shz::fipr_max_error, GBL_TEST_ERROR_ABSOLUTE);
        GBL_CTX_END();
    };

    GBL_TEST_CALL(test( 1.0f,   2.0f, 3.0f,    4.0f,       1.0f,   2.0f, 3.0f, 4.0f));
    GBL_TEST_CALL(test(-1.0f,   2.0f, 3.333f,  4.0f,       1.0f, -22.0f, 3.0f, 4.5555f));
    GBL_TEST_CALL(test(-1.0f,   0.0f, 3.333f, -4.4345f,    1.0f, -22.0f, 3.0f, 4.5555f));

    for(int i = 0; i < 32; ++i)
        GBL_TEST_CALL(test(gblRandUniform(-10.0f, 10.0f), gblRandUniform(-10.0f, 10.0f), gblRandUniform(-10.0f, 10.0f), gblRandUniform(-10.0f, 10.0f),
                           gblRandUniform(-10.0f, 10.0f), gblRandUniform(-10.0f, 10.0f), gblRandUniform(-10.0f, 10.0f), gblRandUniform(-10.0f, 10.0f)));

    (benchmark_cmp<float>)("shz::dot8f", bench_fn(shz::dot8f),
                           "x1 * x2 + y1 * y2 + z1 * z2 + w1 * w2",
                           [](float x1, float y1, float z1, float w1, float x2, float y2, float z2, float w2) {
                               return x1 * x2 + y1 * y2 + z1 * z2 + w1 * w2;
                           },
                           -1.0f, 2.0f, 3.333f, 4.0f, 1.0f, -22.0f, 3.0f, 4.5555f);
GBL_TEST_CASE_END

GBL_TEST_CASE(fipr)
    auto test = [&](float x1, float y1, float z1, float w1, float x2, float y2, float z2, float w2) {
        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_ERRORF(shz::fipr(volatile_cast(x1), volatile_cast(y1), volatile_cast(z1), volatile_cast(w1),
                                  volatile_cast(x2), volatile_cast(y2), volatile_cast(z2), volatile_cast(w2)),
                        x1 * x2 + y1 * y2 + z1 * z2 + w1 * w2, shz::fipr_max_error, GBL_TEST_ERROR_ABSOLUTE);
        GBL_TEST_ERRORF(shz::fipr(x1, y1, z1, w1, x2, y2, z2, w2),
                        x1 * x2 + y1 * y2 + z1 * z2 + w1 * w2, shz::fipr_max_error, GBL_TEST_ERROR_ABSOLUTE);
        GBL_CTX_END();
    };

    GBL_TEST_CALL(test( 1.0f,   2.0f, 3.0f,    4.0f,       1.0f,   2.0f, 3.0f, 4.0f));
    GBL_TEST_CALL(test(-1.0f,   2.0f, 3.333f,  4.0f,       1.0f, -22.0f, 3.0f, 4.5555f));
    GBL_TEST_CALL(test(-1.0f,   0.0f, 3.333f, -4.4345f,    1.0f, -22.0f, 3.0f, 4.5555f));
    GBL_TEST_CALL(test( 0.0f,   0.0f, 0.0f,    0.0f,       5.0f,  -6.0f, 7.0f, 8.0f));

    for(int i = 0; i < 32; ++i)
        GBL_TEST_CALL(test(gblRandUniform(-10.0f, 10.0f), gblRandUniform(-10.0f, 10.0f), gblRandUniform(-10.0f, 10.0f), gblRandUniform(-10.0f, 10.0f),
                           gblRandUniform(-10.0f, 10.0f), gblRandUniform(-10.0f, 10.0f), gblRandUniform(-10.0f, 10.0f), gblRandUniform(-10.0f, 10.0f)));

    (benchmark_cmp<float>)("shz::fipr", bench_fn(shz::fipr),
                           "x1 * x2 + y1 * y2 + z1 * z2 + w1 * w2",
                           [](float x1, float y1, float z1, float w1, float x2, float y2, float z2, float w2) {
                               return x1 * x2 + y1 * y2 + z1 * z2 + w1 * w2;
                           },
                           -1.0f, 2.0f, 3.333f, 4.0f, 1.0f, -22.0f, 3.0f, 4.5555f);
GBL_TEST_CASE_END

GBL_TEST_CASE(mag_sqr3f)
    auto test = [&](float x, float y, float z) {
        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_ERRORF(shz::mag_sqr3f(volatile_cast(x), volatile_cast(y), volatile_cast(z)),
                        x * x + y * y + z * z, shz::fipr_max_error, GBL_TEST_ERROR_ABSOLUTE);
        GBL_CTX_END();
    };

    GBL_TEST_CALL(test( 1.0f,   2.0f, 3.0f));
    GBL_TEST_CALL(test( 1.0f, -22.0f, 3.0f));
    GBL_TEST_CALL(test(-1.0f,   0.0f, 3.333f));

    (benchmark_cmp<float>)("shz::mag_sqr3f", bench_fn(shz::mag_sqr3f),
                           "x * x + y * y + z * z",
                           [](float x, float y, float z) { return x * x + y * y + z * z; },
                           1.0f, 2.0f, 3.0f);
GBL_TEST_CASE_END

GBL_TEST_CASE(mag_sqr4f)
    auto test = [&](float x, float y, float z, float w) {
        GBL_CTX_BEGIN(pCtx);
        GBL_TEST_ERRORF(shz::mag_sqr4f(volatile_cast(x), volatile_cast(y), volatile_cast(z), volatile_cast(w)),
                        x * x + y * y + z * z + w * w, shz::fipr_max_error, GBL_TEST_ERROR_ABSOLUTE);
        GBL_CTX_END();
    };

    GBL_TEST_CALL(test( 1.0f,   2.0f, 3.0f,    4.0f));
    GBL_TEST_CALL(test( 1.0f, -22.0f, 3.0f,    4.5555f));
    GBL_TEST_CALL(test(-1.0f,   0.0f, 3.333f, -4.4345f));

    (benchmark_cmp<float>)("shz::mag_sqr4f", bench_fn(shz::mag_sqr4f),
                           "x * x + y * y + z * z + w * w",
                           [](float x, float y, float z, float w) { return x * x + y * y + z * z + w * w; },
                           1.0f, 2.0f, 3.0f, 4.0f);
GBL_TEST_CASE_END

GBL_TEST_CASE(pow2f)
    const double err = max_rel_error(bench_fn(shz::pow2f), [](double p) { return std::exp2(p); }, -125.0f, 127.0f);
    std::println("\tshz::pow2f() max relative error: {:.3e}", err);
    GBL_TEST_VERIFY(err < 3e-7);

    for(float p : { -20.0f, -10.0f, -2.5f, -1.0f, -0.5f, 0.0f, 0.5f, 1.0f, 2.5f, 10.0f, 20.0f })
        GBL_TEST_ERRORF(shz::pow2f(volatile_cast(p)), exp2f(p), 3e-7f, GBL_TEST_ERROR_RELATIVE);

    for(int n = -126; n <= 127; ++n)
        GBL_TEST_VERIFY(shz::pow2f(volatile_cast(static_cast<float>(n))) == std::ldexp(1.0f, n));

    GBL_TEST_VERIFY(shz::pow2f(volatile_cast(1000.0f)) >  1.0e38f);
    GBL_TEST_VERIFY(shz::pow2f(volatile_cast(1000.0f)) <= FLT_MAX);

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::pow2f", bench_fn(shz::pow2f),
                               "exp2f", bench_fn(exp2f),
                               2.5f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(powf)
    for(float x : { 0.001f, 0.5f, 1.5f, 2.0f, 3.0f, 10.0f, 27.0f, 100.0f })
        for(float p : { -2.0f, -0.5f, 0.25f, 1.0f / 3.0f, 0.5f, 1.0f, 1.5f, 2.5f, 3.0f })
            GBL_TEST_ERRORF(shz::powf(volatile_cast(x), volatile_cast(p)), powf(x, p), 3e-6f, GBL_TEST_ERROR_RELATIVE);

    for(float p : { 0.5f, 2.2f, 8.0f, -2.2f }) {
        const double err = max_rel_error([p](float x) { return shz::powf(x, volatile_cast(p)); },
                                         [p](double x) { return std::pow(x, static_cast<double>(p)); },
                                         0.001f, 1000.0f, true);
        std::println("\tshz::powf(x, {}) max relative error: {:.3e}", p, err);
        GBL_TEST_VERIFY(err < 6e-6);
    }

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::powf", bench_fn(shz::powf),
                               "powf", bench_fn(powf),
                               27.0f, 1.5f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(powif)
    for(int n : { 0, 1, 2, 3, 5, 8, 13, 31, -1, -3, -8 })
        for(float x : { 0.5f, 1.5f, -1.25f, 2.0f, 0.9f })
            GBL_TEST_ERRORF(shz::powif(volatile_cast(x), volatile_cast(n)), powf(x, static_cast<float>(n)),
                            1e-4f, GBL_TEST_ERROR_FUZZY);

    GBL_TEST_VERIFY(shz::powif(volatile_cast( 0.0f), volatile_cast(0))       ==    1.0f);
    GBL_TEST_VERIFY(shz::powif(volatile_cast( 1.0f), volatile_cast(INT_MIN)) ==    1.0f);
    GBL_TEST_VERIFY(shz::powif(volatile_cast(-1.0f), volatile_cast(INT_MAX)) ==   -1.0f);
    GBL_TEST_VERIFY(shz::powif(volatile_cast( 2.0f), volatile_cast(10))      == 1024.0f);
    GBL_TEST_VERIFY(shz::powif(volatile_cast( 2.0f), volatile_cast(-2))      ==    0.25f);
    GBL_TEST_VERIFY(shz::powif(volatile_cast( 3.0f), 5)                      ==  243.0f);

#ifdef SHZ_GNUC
    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::powif", bench_fn(shz::powif),
                               "__builtin_powif", [](float x, int n) { return __builtin_powif(x, n); },
                               1.0013f, 13)
    );
#endif

    (benchmark_cmp<float>)("shz::powif", bench_fn(shz::powif),
                           "shz::powf", [](float x, int n) { return shz::powf(x, static_cast<float>(n)); },
                           1.0013f, 13);
GBL_TEST_CASE_END

GBL_TEST_CASE(pow10f)
    const double err = max_rel_error(bench_fn(shz::pow10f), [](double p) { return std::pow(10.0, p); }, -37.0f, 38.0f);
    std::println("\tshz::pow10f() max relative error: {:.3e}", err);
    GBL_TEST_VERIFY(err < 4e-7);

    for(float p : { 27.0f, 1.0f, 27.45345f, 0.125f })
        GBL_TEST_ERRORF(shz::pow10f(volatile_cast(p)), powf(10.0f, p), 4e-7f, GBL_TEST_ERROR_RELATIVE);

    GBL_TEST_VERIFY(shz::pow10f(volatile_cast(39.0f)) >  1.0e38f);
    GBL_TEST_VERIFY(shz::pow10f(volatile_cast(39.0f)) <= FLT_MAX);

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::pow10f", bench_fn(shz::pow10f),
                               "powf(10.0f, x)", [](float p) { return powf(10.0f, p); },
                               99.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(log2f)
    const double err = max_rel_error(bench_fn(shz::log2f), [](double x) { return std::log2(x); }, 1.0e-37f, 1.0e38f, true);
    std::println("\tshz::log2f() max relative error: {:.3e}", err);
    GBL_TEST_VERIFY(err < 6e-7);

    for(float x : { 0.001f, 0.1f, 0.5f, 1.0f, 1.5f, 2.0f, 3.0f, 10.0f, 1000.0f, 1.0e6f, 1.0e30f })
        GBL_TEST_ERRORF(shz::log2f(volatile_cast(x)), ::log2f(x), 1e-5f, GBL_TEST_ERROR_ABSOLUTE);

    for(int n = -126; n <= 127; ++n)
        GBL_TEST_VERIFY(shz::log2f(volatile_cast(std::ldexp(1.0f, n))) == static_cast<float>(n));

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::log2f", bench_fn(shz::log2f),
                               "log2f", bench_fn(::log2f),
                               9999.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(logf)
    const double err = max_rel_error(bench_fn(shz::logf), [](double x) { return std::log(x); }, 1.0e-37f, 1.0e38f, true);
    std::println("\tshz::logf() max relative error: {:.3e}", err);
    GBL_TEST_VERIFY(err < 6e-7);

    for(float x : { 27.0f, 1.1f, 7.324234f, 0.000125f })
        GBL_TEST_ERRORF(shz::logf(volatile_cast(x)), ::logf(x), 6e-7f, GBL_TEST_ERROR_RELATIVE);

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::logf", bench_fn(shz::logf),
                               "logf", bench_fn(::logf),
                               9999.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(log10f)
    const double err = max_rel_error(bench_fn(shz::log10f), [](double x) { return std::log10(x); }, 1.0e-37f, 1.0e38f, true);
    std::println("\tshz::log10f() max relative error: {:.3e}", err);
    GBL_TEST_VERIFY(err < 6e-7);

    for(float x : { 27.0f, 1.1f, 7.324234f, 0.000125f })
        GBL_TEST_ERRORF(shz::log10f(volatile_cast(x)), ::log10f(x), 6e-7f, GBL_TEST_ERROR_RELATIVE);

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::log10f", bench_fn(shz::log10f),
                               "log10f", bench_fn(::log10f),
                               9999.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(expf)
    const double err = max_rel_error(bench_fn(shz::expf), [](double p) { return std::exp(p); }, -87.0f, 88.0f);
    std::println("\tshz::expf() max relative error: {:.3e}", err);
    GBL_TEST_VERIFY(err < 4e-7);

    for(float p : { -10.0f, -2.0f, -1.0f, -0.5f, 0.0f, 0.5f, 1.0f, 2.0f, 5.0f, 10.0f })
        GBL_TEST_ERRORF(shz::expf(volatile_cast(p)), ::expf(p), 4e-7f, GBL_TEST_ERROR_RELATIVE);

    GBL_TEST_VERIFY(shz::expf(volatile_cast(100.0f)) >  1.0e38f);
    GBL_TEST_VERIFY(shz::expf(volatile_cast(100.0f)) <= FLT_MAX);

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::expf", bench_fn(shz::expf),
                               "expf", bench_fn(::expf),
                               2.5f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(expm1f)
    auto ref_expm1f = [](float x) SHZ_NO_FAST_MATH SHZ_NO_INLINE {
        return static_cast<float>(std::expm1(static_cast<double>(x)));
    };

    for(float x : { 0.001f, -0.05f, 0.0999f, 0.1f, 0.5f, 1.0f, -1.0f, 3.0f, -3.0f })
        GBL_TEST_ERRORF(shz::expm1f(volatile_cast(x)), ref_expm1f(x), 0.2f, GBL_TEST_ERROR_FUZZY);

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::expm1f (|x| < 0.1)", bench_fn(shz::expm1f),
                               "expm1f", bench_fn(expm1f),
                               0.05f)
    );
    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::expm1f", bench_fn(shz::expm1f),
                               "expm1f", bench_fn(expm1f),
                               0.5f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(log1pf)
    auto ref_log1pf = [](float x) SHZ_NO_FAST_MATH SHZ_NO_INLINE {
        return static_cast<float>(std::log1p(static_cast<double>(x)));
    };

    for(float x : { 1e-6f, 1e-3f, -1e-3f, 0.1f, 0.5f, -0.5f, 3.0f, 9.0f })
        GBL_TEST_ERRORF(shz::log1pf(volatile_cast(x)), ref_log1pf(x), 0.2f, GBL_TEST_ERROR_FUZZY);

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::log1pf", bench_fn(shz::log1pf),
                               "log1pf", bench_fn(log1pf),
                               0.5f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(logbf)
    for(float x : { 1.0f, 2.0f, 3.0f, 0.125f, 0.75f, 1000.0f, -5.0f, 1.95f, 3.9f, 0.981f, 0.49f })
        GBL_TEST_VERIFY(shz::logbf(volatile_cast(x)) == logbf(x));

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::logbf", bench_fn(shz::logbf),
                               "logbf", bench_fn(logbf),
                               3.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(ldexpf)
    for(int e : { 0, 1, 2, 10, -3, -20 })
        GBL_TEST_VERIFY(shz::ldexpf(volatile_cast(1.75f), volatile_cast(static_cast<float>(e))) == ldexpf(1.75f, e));

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::ldexpf", bench_fn(shz::ldexpf),
                               "ldexpf", [](float x, float e) { return ldexpf(x, static_cast<int>(e)); },
                               1.75f, 10.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(scalbnf)
    for(int e : { 0, 1, 2, 10, -3, -20 })
        GBL_TEST_VERIFY(shz::scalbnf(volatile_cast(1.75f), volatile_cast(static_cast<float>(e))) == scalbnf(1.75f, e));

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::scalbnf", bench_fn(shz::scalbnf),
                               "scalbnf", [](float x, float e) { return scalbnf(x, static_cast<int>(e)); },
                               1.75f, 10.0f)
    );
GBL_TEST_CASE_END

GBL_TEST_CASE(erff)
    auto ref_erff = [](float x) SHZ_NO_FAST_MATH SHZ_NO_INLINE {
        return static_cast<float>(std::erf(static_cast<double>(x)));
    };

    const double err = max_abs_error(bench_fn(shz::erff), [](double x) { return std::erf(x); }, -6.0f, 6.0f);
    std::println("\tshz::erff() max absolute error: {:.3e}", err);
    GBL_TEST_VERIFY(err < 4e-6);

    for(float x : { 0.0f, 0.01f, -0.01f, 0.25f, 0.5f, 1.0f, 2.0f, 3.0f, -0.5f, -1.0f, -3.0f, 10.0f, -10.0f })
        GBL_TEST_ERRORF(shz::erff(volatile_cast(x)), ref_erff(x), 4e-6f, GBL_TEST_ERROR_ABSOLUTE);

    GBL_TEST_VERIFY(
        (benchmark_cmp<float>)("shz::erff", bench_fn(shz::erff),
                               "erff", bench_fn(erff),
                               0.5f)
    );
GBL_TEST_CASE_END

GBL_TEST_REGISTER(constants,
                  fminf,
                  fmaxf,
                  equalf,
                  equalf_abs,
                  equalf_rel,
                  isnanf,
                  isinff,
                  isfinitef,
                  fpclassifyf,
                  isnormalf,
                  issubnormalf,
                  iszerof,
                  signbitf,
                  floorf,
                  ceilf,
                  roundf,
                  truncf,
                  remainderf,
                  fmodf,
                  remquof,
                  fremquof,
                  clampf,
                  normalizef,
                  normalizef_fsrra,
                  remapf,
                  remapf_fsrra,
                  wrapf,
                  wrapf_fsrra,
                  fractf,
                  signf,
                  saturatef,
                  fabsf,
                  copysignf,
                  fmaf,
                  opaquef,
                  fdimf,
                  hypotf,
                  cbrtf,
                  lerpf,
                  barycentric_lerpf,
                  quadratic_roots,
                  randf,
                  randf_range,
                  stepf,
                  smoothstepf,
                  smoothstepf_safe,
                  inv_sqrtf_fsrra,
                  inv_sqrtf,
                  sqrtf_fsrra,
                  sqrtf_fsrra_safe,
                  sqrtf,
                  invf,
                  invf_fsrra,
                  divf,
                  divf_fsrra,
                  dot6f,
                  dot8f,
                  fipr,
                  mag_sqr3f,
                  mag_sqr4f,
                  pow2f,
                  powf,
                  powif,
                  pow10f,
                  log2f,
                  logf,
                  log10f,
                  expf,
                  expm1f,
                  log1pf,
                  logbf,
                  ldexpf,
                  scalbnf,
                  erff)
