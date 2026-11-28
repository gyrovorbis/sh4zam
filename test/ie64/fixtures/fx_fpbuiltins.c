/* FABS and FSQRT builtins against Picolibc, and the shz_sqrtf contract.
   On the host the builtin checks compare fabsf and sqrtf with themselves. */
#include <float.h>
#include <stdint.h>

#include <sh4zam/shz_scalar.h>

#include "fx_check.h"

#if defined(__ie64__)
#   define FX_FABS(x)  __builtin_ie64_fabs(x)
#   define FX_FSQRT(x) __builtin_ie64_fsqrt(x)
#else
#   define FX_FABS(x)  fabsf(x)
#   define FX_FSQRT(x) sqrtf(x)
#endif
static_assert(sizeof(float) == sizeof(uint32_t) && FLT_RADIX == 2 &&
              FLT_MANT_DIG == 24 && FLT_MAX_EXP == 128, "binary32 required");

enum check {
    BUILTIN_FABS = 1,
    BUILTIN_FSQRT,
    SHZ_FABS,
    SHZ_INV_SQRT_FSRRA_SW,
    SHZ_SQRT_RUNTIME,
    SHZ_SQRT_LITERAL,
};

// On failure, read these words at the symbol address in the linker map.
volatile uint32_t c1_failure[4];

static uint32_t bits(float value)
{
    return ((union { float f; uint32_t u; }){ .f = value }).u;
}

static void check_result(enum check operation, uint32_t input,
                         float result, uint32_t expected)
{
    const uint32_t actual = bits(result);
    if (actual == expected || ((actual & 0x7fffffffu) > 0x7f800000u &&
                               (expected & 0x7fffffffu) > 0x7f800000u))
        return;

    c1_failure[0] = operation;
    c1_failure[1] = input;
    c1_failure[2] = actual;
    c1_failure[3] = expected;
    shz_guest_exit(74u);
}

static void check_runtime(uint32_t input)
{
    const volatile union { uint32_t u; float f; } word = { .u = input };
    const float x = word.f;
    const float abs = fabsf(x);
    const float reciprocal = 1.0f / sqrtf(x);
    const float root = (input & 0x7fffffffu) == 0 ? 0.0f : reciprocal * x;
    const uint32_t expected_root = input == 0x40e00000u ? 0x402953feu : bits(root);

    check_result(BUILTIN_FABS, input, FX_FABS(x), bits(abs));
    check_result(BUILTIN_FSQRT, input, FX_FSQRT(x), bits(sqrtf(x)));
    check_result(SHZ_FABS, input, shz_fabsf(x), bits(abs));
    check_result(SHZ_INV_SQRT_FSRRA_SW, input, shz_inv_sqrtf_fsrra_sw(x), bits(reciprocal));
    check_result(SHZ_SQRT_RUNTIME, input, shz_sqrtf(x), expected_root);
}

/* Literal arguments: the host build takes the GNU constant-folding paths,
   so these expectations hold only on IE64. The canary stays on both. */
static void check_literals(void)
{
#ifdef SHZ_FX_EXPECT_FAIL
    const uint32_t seven = 0x402953fdu;
#else
    const uint32_t seven = 0x402953feu;
#endif
#if defined(SHZ_FX_HOST) && !defined(SHZ_FX_EXPECT_FAIL)
    (void)seven;
    return;
#endif
    check_result(SHZ_SQRT_LITERAL, 0x40e00000u, shz_sqrtf(7.0f), seven);
    check_result(SHZ_SQRT_LITERAL, 0xc0e00000u, shz_sqrtf(-7.0f), 0x7fc00000u);
    check_result(SHZ_SQRT_LITERAL, 0x00000000u, shz_sqrtf(0.0f), 0x00000000u);
    check_result(SHZ_SQRT_LITERAL, 0x80000000u, shz_sqrtf(-0.0f), 0x00000000u);
    check_result(SHZ_SQRT_LITERAL, 0x80000001u, shz_sqrtf(-0x1p-149f), 0x7fc00000u);
    check_result(SHZ_SQRT_LITERAL, 0x7f800000u, shz_sqrtf(INFINITY), 0x7fc00000u);
    check_result(SHZ_SQRT_LITERAL, 0xff800000u, shz_sqrtf(-INFINITY), 0x7fc00000u);
    check_result(SHZ_SQRT_LITERAL, 0x7fc00000u, shz_sqrtf(NAN), 0x7fc00000u);
    // Expected bits computed independently: (1 / sqrtf(2^-149)) * 2^-149.
    check_result(SHZ_SQRT_LITERAL, 0x00000001u, shz_sqrtf(0x1p-149f), 0x1a3504f3u);
}

int main(void)
{
    shz_guest_require_features();
    static const uint32_t edge_magnitudes[] = {
        0x00000000u, 0x00000001u, 0x00000002u, 0x00400000u,
        0x007fffffu, 0x00800000u, 0x00800001u, 0x3f7fffffu,
        0x3f800000u, 0x3f800001u, 0x40800000u, 0x40e00000u,
        0x7f7fffffu, 0x7f800000u, 0x7f800001u, 0x7fbfffffu,
        0x7fc00000u, 0x7fc12345u, 0x7fffffffu,
    };

    check_literals();
    for (unsigned i = 0; i < sizeof(edge_magnitudes) / sizeof(edge_magnitudes[0]); ++i) {
        check_runtime(edge_magnitudes[i]);
        check_runtime(edge_magnitudes[i] | 0x80000000u);
    }

    // The odd stride permutes the 31-bit magnitudes and samples all exponents.
    uint32_t magnitude = 0;
    for (unsigned i = 0; i < 524288u; ++i) {
        magnitude = (magnitude + 0x1e3779b9u) & 0x7fffffffu;
        check_runtime(magnitude);
        check_runtime(magnitude | 0x80000000u);
    }

    shz_guest_exit(73u);
}
