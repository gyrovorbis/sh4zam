#ifndef SHZ_FX_CHECK_H
#define SHZ_FX_CHECK_H

#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#if defined(__ie64__)
static_assert(math_errhandling == 0, "IE64 maths contract requires no error reporting");
#endif

#if defined(SHZ_FX_HOST)
#   include <stdio.h>
#   include <stdlib.h>

static inline void shz_guest_exit(uint32_t status) {
    exit((int)status);
}

static inline void shz_guest_require_features(void) {
}
#else
#   include "../shz_ie64_guest.h"
#endif

/* Keep earlier checks observable even when the canary guarantees failure. */
static volatile unsigned fx_failures;

static void fx_failure(unsigned line) {
    ++fx_failures;
#if defined(SHZ_FX_HOST)
    fprintf(stderr, "check failed at line %u\n", line);
#else
    (void)line;
#endif
}

static uint32_t fx_float_bits(float value) {
    union {
        float f;
        uint32_t u;
    } bits = { .f = value };

    return bits.u;
}

static inline float fx_runtime(float value) {
    volatile float input = value;
    return input;
}

#define CHECK(cond) \
    do { \
        if(!(cond)) \
            fx_failure((unsigned)__LINE__); \
    } while(0)

static inline void fx_check_bits(float got, uint32_t want, unsigned line) {
    const uint32_t bits = fx_float_bits(got);
    if(bits != want) {
        fx_failure(line);
#if defined(SHZ_FX_HOST)
        fprintf(stderr, "  got %.9g (0x%08x), want bits 0x%08x\n",
                (double)got, (unsigned)bits, (unsigned)want);
#endif
    }
}

static inline void fx_check_near(float got, double want, double tol, unsigned line) {
    if(!((double)got == want || (isfinite(tol) && fabs((double)got - want) <= tol))) {
        fx_failure(line);
#if defined(SHZ_FX_HOST)
        fprintf(stderr, "  got %.9g, want %.17g +/- %.9g\n", (double)got, want, tol);
#endif
    }
}

static inline void fx_check_nan(float got, unsigned line) {
    if(!isnan(got)) {
        fx_failure(line);
#if defined(SHZ_FX_HOST)
        fprintf(stderr, "  got %.9g (0x%08x), want NaN\n",
                (double)got, (unsigned)fx_float_bits(got));
#endif
    }
}

#define CHECK_BITS(got, want)        fx_check_bits((got), (want), __LINE__)
#define CHECK_NEAR(got, want, tol)   fx_check_near((got), (want), (tol), __LINE__)
#define CHECK_NAN(x)                fx_check_nan((x), __LINE__)
#define CHECK_SIGNBIT(x, want)        CHECK(!!signbit(x) == !!(want))
#define CHECK_PTR_ALIGN(p, n, want) \
    do { \
        volatile uintptr_t fx_address = (uintptr_t)(p); \
        CHECK(((fx_address & ((uintptr_t)(n) - 1u)) == 0u) == !!(want)); \
    } while(0)

#if defined(SHZ_FX_EXPECT_FAIL)
#   define FX_CANARY(cond) CHECK(!(cond))
#else
#   define FX_CANARY(cond) CHECK(cond)
#endif

static void fx_finish(void) {
    shz_guest_exit(fx_failures ? 74u : 73u);
}

#endif
