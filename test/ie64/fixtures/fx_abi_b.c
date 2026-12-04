#include <sh4zam/shz_matrix.h>
#include <sh4zam/shz_complex.h>
#include "fx_check.h"

/* The public headers assert the IE64 sizes, alignments and member offsets. */
shz_vec2_t fx_abi_vec2(shz_vec2_t value);
shz_vec3_t fx_abi_vec3(shz_vec3_t value);
shz_vec4_t fx_abi_vec4(shz_vec4_t value);
shz_quat_t fx_abi_quat(shz_quat_t value);
shz_mat4x4_t fx_abi_mat4x4(shz_mat4x4_t value);
shz_complex_t fx_abi_complex(shz_complex_t value);

int main(void) {
    shz_guest_require_features();
    static volatile float values[] = { 1.0f, 2.0f, 3.0f, 4.0f };
    shz_vec2_t v2 = shz_vec2_init(values[0], values[1]);
    shz_vec2_t r2 = fx_abi_vec2(v2);
    CHECK_BITS(v2.x, fx_float_bits(1.0f));
    CHECK_BITS(v2.y, fx_float_bits(2.0f));
    CHECK_BITS(r2.x, fx_float_bits(2.0f));
    CHECK_BITS(r2.y, fx_float_bits(-4.0f));

    shz_vec3_t v3 = shz_vec3_init(values[0], values[1], values[2]);
    shz_vec3_t r3 = fx_abi_vec3(v3);
    CHECK_BITS(v3.x, fx_float_bits(1.0f));
    CHECK_BITS(v3.y, fx_float_bits(2.0f));
    CHECK_BITS(v3.z, fx_float_bits(3.0f));
    CHECK_BITS(r3.x, fx_float_bits(0.0f));
    CHECK_BITS(r3.y, fx_float_bits(4.0f));
    CHECK_BITS(r3.z, fx_float_bits(9.0f));

    shz_vec4_t v4 = shz_vec4_init(values[0], values[1], values[2], values[3]);
    shz_vec4_t r4 = fx_abi_vec4(v4);
    for(unsigned i = 0; i < 4; ++i)
        CHECK_BITS(v4.e[i], fx_float_bits((float)(i + 1)));
    CHECK_BITS(r4.x, fx_float_bits(-1.0f));
    CHECK_BITS(r4.y, fx_float_bits(3.0f));
    CHECK_BITS(r4.z, fx_float_bits(2.0f));
    CHECK_BITS(r4.w, fx_float_bits(8.0f));

    shz_quat_t q = shz_quat_init(values[0], values[1], values[2], values[3]);
    shz_quat_t rq = fx_abi_quat(q);
    CHECK_BITS(q.w, fx_float_bits(1.0f));
    CHECK_BITS(q.x, fx_float_bits(2.0f));
    CHECK_BITS(q.y, fx_float_bits(3.0f));
    CHECK_BITS(q.z, fx_float_bits(4.0f));
    CHECK_BITS(rq.w, fx_float_bits(2.0f));
    CHECK_BITS(rq.x, fx_float_bits(-2.0f));
    CHECK_BITS(rq.y, fx_float_bits(6.0f));
    CHECK_BITS(rq.z, fx_float_bits(1.0f));

    shz_mat4x4_t m;
    for(unsigned i = 0; i < 16; ++i)
        m.elem[i] = values[i % 4] + (float)(i / 4) * 4.0f;
    shz_mat4x4_t rm = fx_abi_mat4x4(m);
    static const float expected[] = {
        11.0f, 2.0f, 3.0f, 4.0f, 5.0f, -12.0f, 7.0f, 8.0f,
        9.0f, 10.0f, 11.0f, 12.0f, 7.0f, 14.0f, 15.0f, 16.0f
    };
    for(unsigned i = 0; i < 16; ++i) {
        CHECK_BITS(m.elem[i], fx_float_bits((float)(i + 1)));
        CHECK_BITS(rm.elem[i], fx_float_bits(expected[i]));
    }

    shz_complex_t c = shz_cinitf(values[2], values[3]);
    shz_complex_t rc = fx_abi_complex(c);
    CHECK_BITS(c.real, fx_float_bits(3.0f));
    CHECK_BITS(c.imag, fx_float_bits(4.0f));
    CHECK_BITS(rc.real, fx_float_bits(7.0f));
    CHECK_BITS(rc.imag, fx_float_bits(-6.0f));

    FX_CANARY(rm.elem[0] == 11.0f);
    fx_finish();
    return 0;
}

#define FX_UNITY_MATRIX
#define FX_UNITY_FFT
#include "fx_unity.h"
