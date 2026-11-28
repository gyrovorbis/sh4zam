#include <sh4zam/shz_complex.h>
#include <sh4zam/shz_trig.h>
#include "fx_check.h"

static shz_complex_t fx_input(float real, float imag) {
    return shz_cinitf(fx_runtime(real), fx_runtime(imag));
}

static void fx_complex_check(shz_complex_t got, float real, float imag, float tol) {
    CHECK_NEAR(got.real, real, tol);
    CHECK_NEAR(got.imag, imag, tol);
}

static void fx_complex_same(shz_complex_t got, shz_complex_t want, float tol) {
    CHECK_NEAR(got.real, want.real, tol);
    CHECK_NEAR(got.imag, want.imag, tol);
}

static void fx_check_basic(void) {
    const shz_complex_t a = fx_input(1.0f, 2.0f);
    const shz_complex_t b = fx_input(3.0f, 4.0f);
    CHECK_BITS(shz_crealf(a), fx_float_bits(1.0f));
    CHECK_BITS(shz_cimagf(a), fx_float_bits(2.0f));
    CHECK(shz_cequalf(a, a));
    CHECK(!shz_cequalf(a, b));
    fx_complex_same(shz_caddf(a, b), shz_cinitf(4.0f, 6.0f), 0.0f);
    fx_complex_same(shz_csubf(b, a), shz_cinitf(2.0f, 2.0f), 0.0f);
    fx_complex_same(shz_cmulf(a, b), shz_cinitf(-5.0f, 10.0f), 0.0f);
    fx_complex_same(shz_cscalef(a, 4.0f), shz_cinitf(4.0f, 8.0f), 0.0f);
    const shz_complex_t imaginary_unit = fx_input(0.0f, 1.0f);
    fx_complex_same(shz_cdivf(fx_input(2.0f, 2.0f), fx_input(1.0f, 1.0f)), shz_cinitf(2.0f, 0.0f), 0.0f);
    fx_complex_same(shz_crecipf(imaginary_unit), shz_cinitf(0.0f, -1.0f), 0.0f);
    fx_complex_same(shz_crecipf(fx_input(0.0f, 0.0f)), shz_cinitf(0.0f, 0.0f), 0.0f);
    CHECK_NEAR(shz_cabsf(b), 5.0f, 0.0001f);
    CHECK_NEAR(shz_inv_cabsf(b), 0.2f, 0.0001f);
    CHECK_NEAR(shz_cnormf(b), 25.0f, 0.0f);
    CHECK_NEAR(shz_cargf(imaginary_unit), SHZ_F_PI_2, 0.0001f);
    fx_complex_same(shz_conjf(a), shz_cinitf(1.0f, -2.0f), 0.0f);
    fx_complex_same(shz_cprojf(a), a, 0.0f);
    const shz_complex_t projected = shz_cprojf(fx_input(1.0f, -INFINITY));
    CHECK(isinf(projected.real));
    CHECK_BITS(projected.imag, 0x80000000u);
    fx_complex_check(shz_cpolarf(fx_runtime(1.0f), fx_runtime(SHZ_F_PI_2)), 0.0f, 1.0f, 0.0052f);
}

static void fx_check_transcendental(void) {
    fx_complex_check(shz_csqrtf(fx_input(3.0f, 4.0f)), 2.0f, 1.0f, 0.0f);
    fx_complex_check(shz_csqrtf(fx_input(-1.0f, 0.0f)), 0.0f, 1.0f, 0.0f);
    fx_complex_check(shz_cpowf(fx_input(1.0f, 1.0f), fx_input(2.0f, 0.0f)), 0.0f, 2.0f, 0.2f);
    fx_complex_check(shz_cexpf(fx_input(0.0f, SHZ_F_PI)), -1.0f, 0.0f, 0.09f);
    fx_complex_check(shz_clogf(fx_input(-1.0f, 0.0f)), 0.0f, SHZ_F_PI, 0.09f);
    fx_complex_check(shz_clog10f(fx_input(10.0f, 0.0f)), 1.0f, 0.0f, 0.09f);
}

static void fx_check_trigonometry(void) {
    const shz_complex_t z = fx_input(0.5f, 0.25f);
    const shz_complex_t s = shz_csinf(z);
    const shz_complex_t c = shz_ccosf(z);
    fx_complex_same(shz_caddf(shz_cmulf(s, s), shz_cmulf(c, c)), shz_cinitf(1.0f, 0.0f), 0.09f);
    fx_complex_same(shz_ctanf(z), shz_cdivf(s, c), 0.09f);
    fx_complex_same(shz_ccscf(z), shz_crecipf(s), 0.09f);
    fx_complex_same(shz_csecf(z), shz_crecipf(c), 0.09f);
    fx_complex_same(shz_ccotf(z), shz_crecipf(shz_ctanf(z)), 0.09f);
    fx_complex_same(shz_casinf(s), z, 0.09f);
    fx_complex_same(shz_catanf(shz_ctanf(z)), z, 0.09f);
    fx_complex_same(shz_cacscf(shz_ccscf(z)), z, 0.09f);
    fx_complex_same(shz_casecf(shz_csecf(z)), z, 0.09f);
    fx_complex_same(shz_cacotf(shz_ccotf(z)), z, 0.09f);
    const shz_complex_t acos = shz_cacosf(c);
    fx_complex_same(shz_csinf(acos), s, 0.09f);

    const shz_complex_t sh = shz_csinhf(z);
    const shz_complex_t ch = shz_ccoshf(z);
    fx_complex_same(shz_csubf(shz_cmulf(ch, ch), shz_cmulf(sh, sh)), shz_cinitf(1.0f, 0.0f), 0.09f);
    fx_complex_same(shz_ctanhf(z), shz_cdivf(sh, ch), 0.09f);
    fx_complex_same(shz_ccschf(z), shz_crecipf(sh), 0.09f);
    fx_complex_same(shz_csechf(z), shz_crecipf(ch), 0.09f);
    fx_complex_same(shz_ccothf(z), shz_crecipf(shz_ctanhf(z)), 0.09f);
    fx_complex_same(shz_casinhf(sh), z, 0.09f);
    fx_complex_same(shz_catanhf(shz_ctanhf(z)), z, 0.09f);
    fx_complex_same(shz_cacschf(shz_ccschf(z)), z, 0.09f);
    fx_complex_same(shz_casechf(shz_csechf(z)), z, 0.09f);
    fx_complex_same(shz_cacothf(shz_ccothf(z)), z, 0.09f);
    const shz_complex_t acosh = shz_cacoshf(ch);
    fx_complex_same(shz_ccoshf(acosh), ch, 0.09f);
}

static void fx_fft_check_impulse(shz_complex_t* samples) {
    volatile float one = 1.0f;
    for(unsigned i = 0; i < 8; ++i)
        samples[i] = shz_cinitf(i == 0 ? one : 0.0f, 0.0f);
    shz_fft(samples, 8);
    for(unsigned i = 0; i < 8; ++i)
        fx_complex_check(samples[i], 1.0f, 0.0f, 0.0f);
}

static void fx_fft_check_frequency(shz_complex_t* samples) {
    static const volatile float wave[] = { 1.0f, 0.0f, -1.0f, 0.0f };
    for(unsigned i = 0; i < 8; ++i) {
        /* exp(2*pi*i*2/8) for each sample of bin 2. */
        samples[i] = shz_cinitf(wave[i % 4], wave[(i + 3) % 4]);
    }
    shz_fft(samples, 8);
    for(unsigned i = 0; i < 8; ++i)
        fx_complex_check(samples[i], i == 2 ? 8.0f : 0.0f, 0.0f, 0.001f);
}

static void fx_fft_check_round_trip(shz_complex_t* samples) {
    shz_complex_t original[8];
    volatile float step = 0.25f;
    for(unsigned i = 0; i < 8; ++i) {
        original[i] = shz_cinitf((float)(i + 1) * step, (float)(i % 3) - 1.0f);
        samples[i] = original[i];
    }
    shz_fft(samples, 8);
    for(unsigned i = 0; i < 8; ++i)
        samples[i] = shz_conjf(samples[i]);
    shz_fft(samples, 8);
    for(unsigned i = 0; i < 8; ++i) {
        samples[i] = shz_cscalef(shz_conjf(samples[i]), 1.0f / 8.0f);
        fx_complex_same(samples[i], original[i], 0.001f);
    }
}

int main(void) {
    shz_guest_require_features();
    fx_check_basic();
    fx_check_transcendental();
    fx_check_trigonometry();
#if defined(__ie64__)
    alignas(8) struct {
        float pad;
        shz_complex_t samples[8];
    } storage;
    shz_complex_t* samples = storage.samples;
    CHECK_PTR_ALIGN(samples, 8, 0);
#else
    alignas(8) shz_complex_t samples[8];
    CHECK_PTR_ALIGN(samples, 8, 1);
#endif
    CHECK_PTR_ALIGN(samples, 4, 1);
    fx_fft_check_impulse(samples);
    fx_fft_check_frequency(samples);
    fx_fft_check_round_trip(samples);
    FX_CANARY(shz_cnormf(fx_input(3.0f, 4.0f)) == 25.0f);
    fx_finish();
    return 0;
}

#define FX_UNITY_FFT
#include "fx_unity.h"
