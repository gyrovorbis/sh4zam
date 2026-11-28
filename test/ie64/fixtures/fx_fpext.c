/* shz_fminf, shz_fmaxf, shz_inv_sqrtf_fsrra and the shz_sincosf forms
   against the sequences that FMIN, FMAX, FRSQRT and FSINCOS replace with
   -mfpext: bit for bit, except that a NaN result of FRSQRT or FSINCOS need
   only be NaN. Without -mfpext, and on the host, they compare the same
   sequences with themselves. */
#include <stdint.h>

#include <sh4zam/shz_scalar.h>
#include <sh4zam/shz_trig.h>

#include "fx_check.h"

#if defined(__ie64__)
#   define FX_RSQRT(x) (1.0f / __builtin_ie64_fsqrt(x))
#   define FX_SIN(x)   __builtin_ie64_fsin(x)
#   define FX_COS(x)   __builtin_ie64_fcos(x)
#else
#   define FX_RSQRT(x) (1.0f / sqrtf(x))
#   define FX_SIN(x)   sinf(x)
#   define FX_COS(x)   cosf(x)
#endif

static const volatile uint32_t specials[] = {
    0x00000000u, 0x80000000u, 0x00000001u, 0x80000001u, 0x007fffffu, 0x807fffffu,
    0x00800000u, 0x80800000u, 0x3effffffu, 0x3f000000u, 0x3f000001u, 0xbf000000u,
    0x3f800000u, 0xbf800000u, 0x3fc00000u, 0xbfc00000u, 0x4b000000u, 0x7f7fffffu,
    0x7f800000u, 0xff800000u, 0x7fc00000u, 0xffc00001u, 0x7f800001u, 0x40490fdbu,
};
enum { SPECIALS = sizeof specials / sizeof specials[0], RANDOM = 4096 };

static float from_bits(uint32_t bits) {
    union {
        uint32_t u;
        float f;
    } value = { .u = bits };

    return value.f;
}

static uint32_t next_bits(uint32_t *state) {
    *state ^= *state << 13;
    *state ^= *state >> 17;
    *state ^= *state << 5;
    return *state;
}

static void check_same(float got, float want, unsigned line) {
    if (isnan(want))
        fx_check_nan(got, line);
    else
        fx_check_bits(got, fx_float_bits(want), line);
}

static void check_sincos(shz_sincos_t sc, float radians, unsigned line) {
    check_same(sc.sin, FX_SIN(radians), line);
    check_same(sc.cos, FX_COS(radians), line);
}

static void check_unary(float x) {
    check_same(shz_inv_sqrtf_fsrra(x), FX_RSQRT(x), __LINE__);
    check_sincos(shz_sincosf(x), x, __LINE__);
    check_sincos(shz_sincosf_deg(x), SHZ_DEG_TO_RAD(x), __LINE__);
}

/* The radians that shz_sincosu16 converts each angle to. */
static float u16_radians(uint16_t angle) {
    return ((float)angle / (float)((float)UINT16_MAX + 1.0f)) * SHZ_F_TAU;
}

static void check_min_max(float a, float b) {
    /* The comparisons copy their operands' bits, NaN payloads included. */
    CHECK_BITS(shz_fminf(a, b), fx_float_bits((a < b) ? a : b));
    CHECK_BITS(shz_fmaxf(a, b), fx_float_bits((a > b) ? a : b));
}

int main(void) {
    shz_guest_require_features();
    uint32_t state = 0x2545f491u;

    for (unsigned i = 0; i < SPECIALS; ++i) {
        check_unary(from_bits(specials[i]));
        for (unsigned j = 0; j < SPECIALS; ++j)
            check_min_max(from_bits(specials[i]), from_bits(specials[j]));
    }
    for (unsigned i = 0; i < RANDOM; ++i) {
        check_unary(from_bits(next_bits(&state)));
        check_min_max(from_bits(next_bits(&state)), from_bits(next_bits(&state)));
    }
    for (uint32_t angle = 0; angle <= UINT16_MAX; angle += 7)
        check_sincos(shz_sincosu16((uint16_t)angle), u16_radians((uint16_t)angle), __LINE__);
    check_sincos(shz_sincosu16(UINT16_MAX), u16_radians(UINT16_MAX), __LINE__);
    FX_CANARY(shz_fminf(1.0f, 2.0f) == 1.0f);
    fx_finish();
    return 0;
}
