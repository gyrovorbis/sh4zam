#include <sh4zam/shz_quat.h>
#include "fx_check.h"

static void fx_quat_check(shz_quat_t got, shz_quat_t want, float tol) {
    for(unsigned i = 0; i < 4; ++i)
        CHECK_NEAR(got.e[i], want.e[i], tol);
}

static void fx_vec3_check(shz_vec3_t got, shz_vec3_t want, float tol) {
    for(unsigned i = 0; i < 3; ++i)
        CHECK_NEAR(got.e[i], want.e[i], tol);
}

static void fx_check_construction(void) {
    const shz_quat_t q = shz_quat_init(1.0f, 2.0f, 3.0f, 4.0f);
    CHECK_BITS(q.w, fx_float_bits(1.0f));
    CHECK_BITS(q.x, fx_float_bits(2.0f));
    CHECK_BITS(q.y, fx_float_bits(3.0f));
    CHECK_BITS(q.z, fx_float_bits(4.0f));
    fx_quat_check(shz_quat_identity(), shz_quat_init(1.0f, 0.0f, 0.0f, 0.0f), 0.0f);
    CHECK(shz_quat_equal(q, q));
    CHECK(!shz_quat_equal(q, shz_quat_identity()));

    volatile float angle = SHZ_F_PI_2;
    const shz_quat_t z90 = shz_quat_from_axis_angle(shz_vec3_init(0.0f, 0.0f, 1.0f), angle);
    fx_quat_check(z90, shz_quat_init(sqrtf(0.5f), 0.0f, 0.0f, sqrtf(0.5f)), 0.0001f);
    CHECK_NEAR(shz_quat_angle(z90), angle, 0.0001f);
    fx_vec3_check(shz_quat_axis(z90), shz_vec3_init(0.0f, 0.0f, 1.0f), 0.0001f);
    shz_vec3_t axis;
    float extracted;
    shz_quat_to_axis_angle(z90, &axis, &extracted);
    CHECK_NEAR(extracted, angle, 0.0001f);
    fx_vec3_check(axis, shz_vec3_init(0.0f, 0.0f, 1.0f), 0.0001f);
    CHECK_NEAR(shz_quat_angle_z(z90), angle, 0.0001f);
    CHECK_NEAR(shz_quat_angle_x(z90), 0.0f, 0.0001f);
    CHECK_NEAR(shz_quat_angle_y(z90), 0.0f, 0.0001f);

    const shz_quat_t look = shz_quat_from_look_axis(shz_vec3_init(0.0f, 0.0f, 1.0f), shz_vec3_init(0.0f, 1.0f, 0.0f));
    CHECK_NEAR(shz_quat_magnitude(look), 1.0f, 0.001f);
    const shz_quat_t rotated = shz_quat_from_rotated_axis(shz_vec3_init(1.0f, 0.0f, 0.0f), shz_vec3_init(0.0f, 1.0f, 0.0f));
    fx_vec3_check(shz_quat_transform_vec3(rotated, shz_vec3_init(1.0f, 0.0f, 0.0f)), shz_vec3_init(0.0f, 1.0f, 0.0f), 0.001f);
}

static void fx_check_rotation_and_order(void) {
    volatile float x = 0.4f, y = -0.8f, z = 1.2f;
    const shz_vec3_t v = shz_vec3_init(1.0f, -2.0f, 3.0f);
    const shz_quat_t qx = shz_quat_from_axis_angle(shz_vec3_init(1.0f, 0.0f, 0.0f), x);
    const shz_quat_t qy = shz_quat_from_axis_angle(shz_vec3_init(0.0f, 1.0f, 0.0f), y);
    const shz_quat_t qz = shz_quat_from_axis_angle(shz_vec3_init(0.0f, 0.0f, 1.0f), z);
    const shz_quat_t qxyz = shz_quat_from_rotation_xyz(x, y, z);
    fx_quat_check(qxyz, shz_quat_mult(shz_quat_mult(qx, qy), qz), 0.0001f);
    fx_quat_check(shz_quat_from_rotation_zyx(z, y, x), shz_quat_mult(shz_quat_mult(qz, qy), qx), 0.0001f);
    fx_quat_check(shz_quat_from_rotation_zxy(z, x, y), shz_quat_mult(shz_quat_mult(qz, qx), qy), 0.0001f);
    fx_quat_check(shz_quat_from_rotation_yxz(y, x, z), shz_quat_mult(shz_quat_mult(qy, qx), qz), 0.0001f);
    volatile uint16_t quarter_turn = 0x4000u;
    volatile float right_angle = SHZ_F_PI_2;
    fx_quat_check(shz_quat_from_rotation_xyz_u16(quarter_turn, 0, 0),
                  shz_quat_from_rotation_xyz(right_angle, 0.0f, 0.0f), 0.0001f);

    shz_mat4x4_t matrix;
    shz_mat4x4_init_rotation_quat(&matrix, qxyz);
    fx_vec3_check(shz_quat_transform_vec3(qxyz, v), shz_mat4x4_transform_vec3(&matrix, v), 0.002f);
    shz_mat4x4_init_rotation_xyz(&matrix, x, y, z);
    fx_vec3_check(shz_quat_transform_vec3(qxyz, v), shz_mat4x4_transform_vec3(&matrix, v), 0.002f);

    const shz_vec3_t sequential = shz_quat_transform_vec3(qx, shz_quat_transform_vec3(qz, v));
    fx_vec3_check(shz_quat_transform_vec3(shz_quat_mult(qx, qz), v), sequential, 0.0001f);
    const shz_vec3_t reverse = shz_quat_transform_vec3(shz_quat_mult(qz, qx), v);
    CHECK(shz_vec3_distance(sequential, reverse) > 0.01f);

    const shz_vec3_t angles = shz_quat_to_angles_xyz(qxyz);
    fx_vec3_check(angles, shz_vec3_init(x, y, z), 0.03f);
    fx_quat_check(shz_quat_from_rotation_xyz(angles.x, angles.y, angles.z), qxyz, 0.03f);
}

static void fx_check_arithmetic_and_normalisation(void) {
    volatile float four = 4.0f;
    const shz_quat_t q = shz_quat_init(1.0f, 2.0f, 2.0f, four);
    CHECK_NEAR(shz_quat_magnitude_sqr(q), 25.0f, 0.0001f);
    CHECK_NEAR(shz_quat_magnitude(q), 5.0f, 0.0001f);
    CHECK_NEAR(shz_quat_magnitude_fsrra(q), 5.0f, 0.0001f);
    CHECK_NEAR(shz_quat_magnitude_inv(q), 0.2f, 0.0001f);
    CHECK_NEAR(shz_quat_magnitude_inv_fsrra(q), 0.2f, 0.0001f);
    fx_quat_check(shz_quat_normalize(q), shz_quat_init(0.2f, 0.4f, 0.4f, 0.8f), 0.0001f);
    fx_quat_check(shz_quat_normalize_safe(q), shz_quat_init(0.2f, 0.4f, 0.4f, 0.8f), 0.0001f);
    fx_quat_check(shz_quat_normalize_or(q, shz_quat_identity()), shz_quat_init(0.2f, 0.4f, 0.4f, 0.8f), 0.0001f);
    const shz_quat_t zero = shz_quat_init(0.0f, 0.0f, 0.0f, 0.0f);
    fx_quat_check(shz_quat_normalize_safe(zero), shz_quat_identity(), 0.0f);
    fx_quat_check(shz_quat_normalize_or(zero, q), q, 0.0f);
    CHECK_BITS(shz_quat_magnitude(zero), 0x00000000u);
    CHECK_BITS(shz_quat_magnitude_inv(zero), 0x00000000u);
    fx_quat_check(shz_quat_conjugate(q), shz_quat_init(1.0f, -2.0f, -2.0f, -4.0f), 0.0f);
    fx_quat_check(shz_quat_inv(q), shz_quat_init(0.04f, -0.08f, -0.08f, -0.16f), 0.0001f);
    fx_quat_check(shz_quat_neg(q), shz_quat_init(-1.0f, -2.0f, -2.0f, -4.0f), 0.0f);
    fx_quat_check(shz_quat_add(q, q), shz_quat_scale(q, 2.0f), 0.0f);
    fx_quat_check(shz_quat_sub(q, q), zero, 0.0f);
    CHECK_NEAR(shz_quat_dot(q, q), 25.0f, 0.0001f);
    const shz_vec2_t dots = shz_quat_dot2(q, q, shz_quat_identity());
    CHECK_NEAR(dots.x, 25.0f, 0.0001f);
    CHECK_NEAR(dots.y, 1.0f, 0.0001f);
    const shz_vec3_t three_dots = shz_quat_dot3(q, q, shz_quat_identity(), q);
    CHECK_NEAR(three_dots.z, 25.0f, 0.0001f);
}

static void fx_check_interpolation(void) {
    const shz_quat_t id = shz_quat_identity();
    volatile float angle = SHZ_F_PI_2, half_angle = SHZ_F_PI_4;
    const shz_quat_t end = shz_quat_from_axis_angle(shz_vec3_init(0.0f, 0.0f, 1.0f), angle);
    volatile float zero = 0.0f, one = 1.0f, half = 0.5f;
    fx_quat_check(shz_quat_slerp(id, end, zero), id, 0.0001f);
    fx_quat_check(shz_quat_slerp(id, end, one), end, 0.0001f);
    const shz_quat_t mid = shz_quat_from_axis_angle(shz_vec3_init(0.0f, 0.0f, 1.0f), half_angle);
    fx_quat_check(shz_quat_slerp(id, end, half), mid, 0.001f);
    fx_quat_check(shz_quat_nlerp(id, end, zero), id, 0.0001f);
    fx_quat_check(shz_quat_nlerp(id, end, one), end, 0.0001f);
    fx_quat_check(shz_quat_nlerp(id, end, half), mid, 0.001f);
    fx_quat_check(shz_quat_lerp(id, end, zero), id, 0.0f);
    fx_quat_check(shz_quat_lerp(id, end, one), end, 0.0f);
    fx_quat_check(shz_quat_squad(id, end, id, end, zero), id, 0.0001f);
    fx_quat_check(shz_quat_squad(id, end, id, end, one), end, 0.0001f);
    CHECK_NEAR(shz_quat_angle_between(id, end), angle, 0.001f);
    fx_quat_check(shz_quat_rotate_towards(id, end, angle), end, 0.001f);
    fx_quat_check(shz_quat_rotate_towards(id, end, 0.0f), id, 0.0001f);
}

int main(void) {
    shz_guest_require_features();
    fx_check_construction();
    fx_check_rotation_and_order();
    fx_check_arithmetic_and_normalisation();
    fx_check_interpolation();
    FX_CANARY(shz_quat_magnitude(shz_quat_identity()) == 1.0f);
    fx_finish();
    return 0;
}

#define FX_UNITY_MATRIX
#include "fx_unity.h"
