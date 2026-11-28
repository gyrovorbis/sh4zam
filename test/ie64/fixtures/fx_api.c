#include <sh4zam/shz_sh4zam.h>
#include "fx_check.h"

int main(void) {
    shz_guest_require_features();
    CHECK(shz_version_linked() == SHZ_VERSION);
    uint8_t major = 0xffu, patch = 0xffu;
    uint16_t minor = 0xffffu;
    shz_version_fields(shz_version_linked(), &major, &minor, &patch);
    CHECK(major == SHZ_VERSION_MAJOR);
    CHECK(minor == SHZ_VERSION_MINOR);
    CHECK(patch == SHZ_VERSION_PATCH);
    shz_version_fields(SHZ_VERSION_INIT(2u, 300u, 4u), &major, &minor, &patch);
    CHECK(major == 2u && minor == 300u && patch == 4u);
    shz_version_fields(SHZ_VERSION, 0, 0, 0);

    volatile float four = 4.0f, zero = 0.0f;
    CHECK_BITS(shz_sqrtf(four), fx_float_bits(2.0f));
    CHECK_NEAR(shz_sinf(zero), 0.0f, 0.0052f);

    static const volatile float values[] = { 1.0f, 2.0f, 3.0f, 4.0f };
    const shz_vec4_t a = shz_vec4_init(values[0], values[1], values[2], values[3]);
    const shz_vec4_t b = shz_vec4_init(values[3], values[2], values[1], values[0]);
    const shz_vec4_t sum = shz_vec_add(a, b);
    CHECK_BITS(sum.x, fx_float_bits(5.0f));
    CHECK_BITS(sum.y, fx_float_bits(5.0f));
    CHECK_BITS(sum.z, fx_float_bits(5.0f));
    CHECK_BITS(sum.w, fx_float_bits(5.0f));

    const shz_quat_t q = shz_quat_identity();
    const shz_vec3_t rotated = shz_quat_transform_vec3(q, a.xyz);
    CHECK_BITS(rotated.x, fx_float_bits(a.x));
    CHECK_BITS(rotated.y, fx_float_bits(a.y));
    CHECK_BITS(rotated.z, fx_float_bits(a.z));

    shz_mat4x4_t m;
    shz_mat4x4_init_identity(&m);
    const shz_vec4_t transformed = shz_mat4x4_transform_vec4(&m, a);
    CHECK(shz_vec4_equal(transformed, a));
    shz_mat4x4_t inverse;
    shz_mat4x4_inverse(&m, &inverse);
    CHECK(shz_mat4x4_equal(&inverse, &m));

    shz_xmtrx_load_4x4(&m);
    const shz_vec4_t active = shz_xmtrx_transform_vec4(a);
    CHECK(shz_vec4_equal(active, a));

    const shz_complex_t c = shz_caddf(shz_cinitf(a.x, a.y), shz_cinitf(a.z, a.w));
    CHECK_BITS(c.real, fx_float_bits(4.0f));
    CHECK_BITS(c.imag, fx_float_bits(6.0f));
    alignas(8) shz_complex_t samples[2] = {
        { .real = a.x, .imag = 0.0f },
        { .real = 0.0f, .imag = 0.0f }
    };
    shz_fft(samples, 2);
    CHECK_BITS(samples[0].real, fx_float_bits(1.0f));
    CHECK_BITS(samples[1].real, fx_float_bits(1.0f));
    CHECK(samples[0].imag == 0.0f && samples[1].imag == 0.0f);

    FX_CANARY(shz_version_linked() == SHZ_VERSION);
    fx_finish();
    return 0;
}

#define FX_UNITY_MATRIX
#define FX_UNITY_FFT
#define FX_UNITY_VERSION
#include "fx_unity.h"
