/* shz_mat4x4_mult and shz_mat4x4_apply against the XMTRX load, apply and
   store sequence they replaced on IE64: non-NaN results bit-identical, NaN
   by classification, aliasing and 4-mod-8 addresses, and XMTRX unchanged.
   Other targets multiply through XMTRX, so the host build compares that
   sequence with itself. */
#include <math.h>
#include <stdint.h>
#include <sh4zam/shz_matrix.h>

#define FX_MULT_KEEPS_XMTRX (SHZ_TARGET == SHZ_IE64)

#define FX_UNITY_MATRIX 1
#include "fx_unity.h"

#ifdef __ie64__
#include "../shz_ie64_guest.h"
#else
#include <stdio.h>
#endif

static volatile uint32_t seed = 0xc4a75463u;
static const volatile uint32_t special[] = {
    0x00000000u, 0x80000000u, // Signed zeros
    0x00000001u, 0x80000001u, 0x007fffffu, 0x807fffffu, // Subnormals
    0x00800000u, 0x80800000u, 0x3f800000u, 0xbf800000u,
    0x7f7fffffu, 0xff7fffffu, 0x7f800000u, 0xff800000u, // Finite extremes and infinities
    0x7fc00001u, 0xffc00002u, 0x7f800003u, 0xff800004u, // Quiet and signalling NaNs
};

static uint32_t comparisons;
static uint32_t nan_results;
static uint32_t nan_payload_differences;

static float from_bits(uint32_t bits)
{
    return ((union { float value; uint32_t bits; }){ .bits = bits }).value;
}

static uint32_t to_bits(float value)
{
    return ((union { float value; uint32_t bits; }){ .value = value }).bits;
}

static bool is_nan_word(uint32_t word)
{
    return (word & 0x7fffffffu) > 0x7f800000u;
}

static bool compare(const shz_mat4x4_t *expected, const shz_mat4x4_t *actual, bool allow_nan_payload)
{
    for (unsigned i = 0; i < 16; ++i) {
        const uint32_t a = to_bits(expected->elem[i]);
        const uint32_t b = to_bits(actual->elem[i]);
        ++comparisons;
        const bool both_nan = is_nan_word(a) && is_nan_word(b);
        nan_results += both_nan;
        if (a == b)
            continue;
        if (both_nan) {
            ++nan_payload_differences;
            if (allow_nan_payload)
                continue;
        }
#ifndef __ie64__
        fprintf(stderr, "comparison %u, element %u: expected %08x, got %08x\n",
                comparisons, i, a, b);
#endif
        return false;
    }
    return true;
}

static bool check_pair(shz_mat4x4_t *lhs, shz_mat4x4_t *rhs, shz_mat4x4_t *out)
{
    shz_mat4x4_t expected, saved;
    const shz_mat4x4_t a = *lhs, b = *rhs;

    shz_xmtrx_load_apply_store_4x4(&expected, lhs, rhs);
    shz_xmtrx_load_4x4(lhs);
    shz_mat4x4_mult(out, lhs, rhs);
#ifdef SHZ_FX_EXPECT_FAIL
    expected.elem[0] = 1.0f;
#endif
    shz_xmtrx_store_4x4(&saved);
    if (!compare(&expected, out, true) || (FX_MULT_KEEPS_XMTRX && !compare(&a, &saved, false)))
        return false;

    shz_mat4x4_mult(lhs, lhs, rhs);
    if (!compare(&expected, lhs, true))
        return false;
    *lhs = a;
    shz_mat4x4_mult(rhs, lhs, rhs);
    if (!compare(&expected, rhs, true))
        return false;
    *rhs = b;

    shz_mat4x4_apply(lhs, rhs);
    shz_xmtrx_store_4x4(&saved);
    if (!compare(&expected, lhs, true) || (FX_MULT_KEEPS_XMTRX && !compare(&a, &saved, false)))
        return false;
    *lhs = a;

    shz_xmtrx_load_apply_store_4x4(&expected, lhs, lhs);
    shz_mat4x4_mult(out, lhs, lhs);
    if (!compare(&expected, out, true))
        return false;
    shz_mat4x4_mult(lhs, lhs, lhs);
    if (!compare(&expected, lhs, true))
        return false;
    *lhs = a;
    shz_mat4x4_apply(lhs, lhs);
    return compare(&expected, lhs, true);
}

static uint32_t next_word(uint32_t *state)
{
    *state ^= *state << 13;
    *state ^= *state >> 17;
    *state ^= *state << 5;
    return *state;
}

static bool check(void)
{
    static alignas(shz_mat4x4_t) alignas(8) struct {
        uint32_t pad;
        shz_mat4x4_t lhs, rhs, out;
    } matrices;
    shz_mat4x4_t *lhs = &matrices.lhs, *rhs = &matrices.rhs, *out = &matrices.out;

#ifdef __ie64__
    if (((uintptr_t)lhs & 7u) != 4 || ((uintptr_t)rhs & 7u) != 4 || ((uintptr_t)out & 7u) != 4)
        return false;
#endif

    // All products and sums must retain the negative zero.
    shz_mat4x4_init_fill(lhs, from_bits(special[1]));
    shz_mat4x4_init_one(rhs);
    shz_mat4x4_mult(out, lhs, rhs);
    for (unsigned i = 0; i < 16; ++i) {
        if (to_bits(out->elem[i]) != special[1])
            return false;
    }
    if (!check_pair(lhs, rhs, out))
        return false;

    // Left association rounds the second term away before the subtraction.
    shz_mat4x4_init_one(lhs);
    shz_mat4x4_init_one(rhs);
    rhs->col[0].x = 16777216.0f;
    rhs->col[0].z = -16777216.0f;
    shz_mat4x4_mult(out, lhs, rhs);
    if (to_bits(out->elem[0]) != 0x3f800000u || !check_pair(lhs, rhs, out))
        return false;

    uint32_t state = seed;
    for (unsigned test = 0; test < 512; ++test) {
        for (unsigned i = 0; i < 16; ++i) {
            const uint32_t a = next_word(&state);
            const uint32_t b = next_word(&state);
            lhs->elem[i] = from_bits(test < 256 ? a : special[(a >> 16) % SHZ_COUNT_OF(special)]);
            rhs->elem[i] = from_bits(test < 256 ? b : special[(b >> 16) % SHZ_COUNT_OF(special)]);
        }
        if (!check_pair(lhs, rhs, out))
            return false;
    }

    return true;
}

int main(void)
{
#ifdef __ie64__
    shz_guest_require_features();
    shz_guest_exit(check() ? 73 : 74);
#else
    const bool passed = check();
    printf("matrix comparisons=%u NaN comparisons=%u NaN bit differences=%u status=%s\n",
           comparisons, nan_results, nan_payload_differences, passed ? "pass" : "fail");
    return passed ? 73 : 74;
#endif
}
