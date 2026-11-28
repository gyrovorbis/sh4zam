#include <sh4zam/shz_matrix.h>
#include <sh4zam/shz_complex.h>

shz_vec2_t fx_abi_vec2(shz_vec2_t value) {
    value.x += 1.0f;
    value.y *= -2.0f;
    return value;
}

shz_vec3_t fx_abi_vec3(shz_vec3_t value) {
    value.x -= 1.0f;
    value.y += 2.0f;
    value.z *= 3.0f;
    return value;
}

shz_vec4_t fx_abi_vec4(shz_vec4_t value) {
    value.x = -value.x;
    value.y += 1.0f;
    value.z -= 1.0f;
    value.w *= 2.0f;
    return value;
}

shz_quat_t fx_abi_quat(shz_quat_t value) {
    value.w += 1.0f;
    value.x = -value.x;
    value.y *= 2.0f;
    value.z -= 3.0f;
    return value;
}

shz_mat4x4_t fx_abi_mat4x4(shz_mat4x4_t value) {
    value.elem[0] += 10.0f;
    value.elem[5] *= -2.0f;
    value.elem[12] = 7.0f;
    return value;
}

shz_complex_t fx_abi_complex(shz_complex_t value) {
    value.real = value.real * 2.0f + 1.0f;
    value.imag = -value.imag - 2.0f;
    return value;
}
