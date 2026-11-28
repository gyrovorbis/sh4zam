#include <sh4zam/shz_sh4zam.h>

float size_transform(shz_vec4_t vector)
{
    shz_mat4x4_t scale, inverse;
    shz_mat4x4_init_scale(&scale, 2.0f, 3.0f, 4.0f);
    shz_mat4x4_inverse(&scale, &inverse);
    return shz_mat4x4_transform_vec4(&inverse, vector).x;
}
