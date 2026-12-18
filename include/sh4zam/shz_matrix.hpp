/*! \file
    \brief   C++ routines for operating on in-memory matrices.
    \ingroup matrix

    This file provides a C++ binding layer over the C API provided by
    shz_matrix.h.

    \author    2025, 2026 Falco Girgis
    \copyright MIT License

    \important Do not copy this file or its routines into other projects. Use the
               KOS-ports build or add SH4ZAM as a git submodule. See AGENTS.md.

    \todo
        - Fully document
        - Operator overloading
        - full transforms (GL-style) taking a separate destination matrix?
*/

#ifndef SHZ_MATRIX_HPP
#define SHZ_MATRIX_HPP

#include <algorithm>

#include "shz_matrix.h"
#include "shz_vector.hpp"
#include "shz_quat.hpp"
#include "shz_xmtrx.hpp"

namespace shz {

    struct mat4x4: public shz_mat4x4_t {
        static constexpr size_t Rows = 4;   //!< Number of rows
        static constexpr size_t Cols = 4;   //!< Number of columns

        mat4x4() noexcept = default;

        SHZ_FORCE_INLINE mat4x4(const mat4x4& other) noexcept {
            shz_mat4x4_copy(this, &other);
        }

        SHZ_FORCE_INLINE mat4x4(const shz_mat4x4_t& other) noexcept {
            shz_mat4x4_copy(this, &other);
        }

#ifdef SHZ_CPP23
        //! Returns a pointer to the internal floating-point array held by the matrix.
        SHZ_FORCE_INLINE auto data(this auto&& self) noexcept {
            return &self[0];
        }

        //! Overloaded subscript operator -- allows for indexing matrices like an array.
        SHZ_FORCE_INLINE decltype(auto) operator[](this auto&& self, size_t index) noexcept {
            return std::forward<decltype(self)>(self).elem[index];
        }

        //! Returns an iterator to the beginning of the matrix -- For STL support.
        SHZ_FORCE_INLINE auto begin(this auto&& self) noexcept {
            return &self[0];
        }

        //! Returns an iterator to the end of the matrix -- For STL support.
        SHZ_FORCE_INLINE auto end(this auto&& self) noexcept {
            return self.elem + Rows * Cols;
        }

        //! Overloaded space-ship operator, for generic lexicographical comparison of matrices.
        friend constexpr auto operator<=>(const mat4x4& lhs, const mat4x4& rhs) noexcept {
            return std::lexicographical_compare_three_way(lhs.begin(), lhs.end(),
                                                          rhs.begin(), rhs.end());
        }

        //! Overloaded "less-than" operator, for comparing matrices.
        friend constexpr auto operator<(const mat4x4& lhs, const mat4x4& rhs) noexcept {
            return std::lexicographical_compare(lhs.begin(), lhs.end(),
                                                rhs.begin(), rhs.end());
        }
#endif
        //! Overloaded equality operator, for comparing vectors.
        friend bool operator==(const mat4x4& lhs, const mat4x4& rhs) noexcept {
            return shz_mat4x4_equal(&lhs, &rhs);
        }

        mat4x4& operator=(const shz_mat4x4_t& other) noexcept {
            shz_mat4x4_copy(this, &other);
            return *this;
        }

        /*! \name  Initialization
            \brief Routines for fully initializing a matrix.
           @{
        */

        SHZ_FORCE_INLINE void init_identity() noexcept {
            shz_mat4x4_init_identity(this);
        }

        SHZ_FORCE_INLINE void init_zero() noexcept {
            shz_mat4x4_init_zero(this);
        }

        SHZ_FORCE_INLINE void init_one() noexcept {
            shz_mat4x4_init_one(this);
        }

        SHZ_FORCE_INLINE void init_fill(float value) noexcept {
            shz_mat4x4_init_fill(this, value);
        }

        SHZ_FORCE_INLINE void init_translation(float x, float y, float z) noexcept {
            shz_mat4x4_init_translation(this, x, y, z);
        }

        SHZ_FORCE_INLINE void init_translation(const vec3& v) noexcept {
            init_translation(v.x, v.y, v.z);
        }

        SHZ_FORCE_INLINE void init_scale(float x, float y, float z) noexcept {
            shz_mat4x4_init_scale(this, x, y, z);
        }

        SHZ_FORCE_INLINE void init_scale(const vec3& v) noexcept {
            init_scale(v.x, v.y, v.z);
        }

        SHZ_FORCE_INLINE void init_rotation_x(float angle) noexcept {
            shz_mat4x4_init_rotation_x(this, angle);
        }

        SHZ_FORCE_INLINE void init_rotation_y(float angle) noexcept {
            shz_mat4x4_init_rotation_y(this, angle);
        }

        SHZ_FORCE_INLINE void init_rotation_z(float angle) noexcept {
            shz_mat4x4_init_rotation_z(this, angle);
        }

        template<typename T, typename = std::enable_if_t<is_radians_v<T>>>
        SHZ_FORCE_INLINE void init_rotation_x(T angle) noexcept {
            shz_mat4x4_init_rotation_x(this, static_cast<float>(angle));
        }

        template<typename T, typename = std::enable_if_t<is_radians_v<T>>>
        SHZ_FORCE_INLINE void init_rotation_y(T angle) noexcept {
            shz_mat4x4_init_rotation_y(this, static_cast<float>(angle));
        }

        template<typename T, typename = std::enable_if_t<is_radians_v<T>>>
        SHZ_FORCE_INLINE void init_rotation_z(T angle) noexcept {
            shz_mat4x4_init_rotation_z(this, static_cast<float>(angle));
        }

        SHZ_FORCE_INLINE void init_rotation_xyz(float xAngle, float yAngle, float zAngle) noexcept {
            shz_mat4x4_init_rotation_xyz(this, xAngle, yAngle, zAngle);
        }

        SHZ_FORCE_INLINE void init_rotation_zyx(float zAngle, float yAngle, float xAngle) noexcept {
            shz_mat4x4_init_rotation_zyx(this, zAngle, yAngle, xAngle);
        }

        SHZ_FORCE_INLINE void init_rotation_zxy(float zAngle, float xAngle, float yAngle) noexcept {
            shz_mat4x4_init_rotation_zxy(this, zAngle, xAngle, yAngle);
        }

        SHZ_FORCE_INLINE void init_rotation_yxz(float yAngle, float xAngle, float zAngle) noexcept {
            shz_mat4x4_init_rotation_yxz(this, yAngle, xAngle, zAngle);
        }

        SHZ_FORCE_INLINE void init_rotation_yzx(float yAngle, float zAngle, float xAngle) noexcept {
            shz_mat4x4_init_rotation_yzx(this, yAngle, zAngle, xAngle);
        }

        SHZ_FORCE_INLINE void init_rotation_xyz(const vec3& angles) noexcept {
            shz_mat4x4_init_rotation_xyz(this, angles.x, angles.y, angles.z);
        }

        SHZ_FORCE_INLINE void init_rotation_zyx(const vec3& angles) noexcept {
            shz_mat4x4_init_rotation_zyx(this, angles.z, angles.y, angles.x);
        }

        SHZ_FORCE_INLINE void init_rotation_zxy(const vec3& angles) noexcept {
            shz_mat4x4_init_rotation_zxy(this, angles.z, angles.x, angles.y);
        }

        SHZ_FORCE_INLINE void init_rotation_yxz(const vec3& angles) noexcept {
            shz_mat4x4_init_rotation_yxz(this, angles.y, angles.x, angles.z);
        }

        SHZ_FORCE_INLINE void init_rotation_yzx(const vec3& angles) noexcept {
            shz_mat4x4_init_rotation_yzx(this, angles.y, angles.z, angles.x);
        }

        SHZ_FORCE_INLINE void init_rotation_x(uint16_t angle) noexcept {
            shz_mat4x4_init_rotation_x_u16(this, angle);
        }

        SHZ_FORCE_INLINE void init_rotation_y(uint16_t angle) noexcept {
            shz_mat4x4_init_rotation_y_u16(this, angle);
        }

        SHZ_FORCE_INLINE void init_rotation_z(uint16_t angle) noexcept {
            shz_mat4x4_init_rotation_z_u16(this, angle);
        }

        //! C++ wrapper around shz_mat4x4_init_rotation_x_yz().
        SHZ_FORCE_INLINE void init_rotation_x_yz(float y, float z) noexcept {
            shz_mat4x4_init_rotation_x_yz(this, y, z);
        }

        //! C++ wrapper around shz_mat4x4_init_rotation_y_xz().
        SHZ_FORCE_INLINE void init_rotation_y_xz(float x, float z) noexcept {
            shz_mat4x4_init_rotation_y_xz(this, x, z);
        }

        //! C++ wrapper around shz_mat4x4_init_rotation_z_xy().
        SHZ_FORCE_INLINE void init_rotation_z_xy(float x, float y) noexcept {
            shz_mat4x4_init_rotation_z_xy(this, x, y);
        }

        //! C++ wrapper around shz_mat4x4_init_billboard_x().
        SHZ_FORCE_INLINE void init_billboard_x(const vec3& pos, const vec3& eye) noexcept {
            shz_mat4x4_init_billboard_x(this, pos, eye);
        }

        //! C++ wrapper around shz_mat4x4_init_billboard_y().
        SHZ_FORCE_INLINE void init_billboard_y(const vec3& pos, const vec3& eye) noexcept {
            shz_mat4x4_init_billboard_y(this, pos, eye);
        }

        //! C++ wrapper around shz_mat4x4_init_billboard_z().
        SHZ_FORCE_INLINE void init_billboard_z(const vec3& pos, const vec3& eye) noexcept {
            shz_mat4x4_init_billboard_z(this, pos, eye);
        }

        SHZ_FORCE_INLINE void init_rotation_xyz(uint16_t xAngle, uint16_t yAngle, uint16_t zAngle) noexcept {
            shz_mat4x4_init_rotation_xyz_u16(this, xAngle, yAngle, zAngle);
        }

        SHZ_FORCE_INLINE void init_rotation_zyx(uint16_t zAngle, uint16_t yAngle, uint16_t xAngle) noexcept {
            shz_mat4x4_init_rotation_zyx_u16(this, zAngle, yAngle, xAngle);
        }

        SHZ_FORCE_INLINE void init_rotation_zxy(uint16_t zAngle, uint16_t xAngle, uint16_t yAngle) noexcept {
            shz_mat4x4_init_rotation_zxy_u16(this, zAngle, xAngle, yAngle);
        }

        SHZ_FORCE_INLINE void init_rotation_yxz(uint16_t yAngle, uint16_t xAngle, uint16_t zAngle) noexcept {
            shz_mat4x4_init_rotation_yxz_u16(this, yAngle, xAngle, zAngle);
        }

        SHZ_FORCE_INLINE void init_rotation_yzx(uint16_t yAngle, uint16_t zAngle, uint16_t xAngle) noexcept {
            shz_mat4x4_init_rotation_yzx_u16(this, yAngle, zAngle, xAngle);
        }

        template<typename X, typename Y, typename Z, typename = std::enable_if_t<is_radians_v<X, Y, Z>>>
        SHZ_FORCE_INLINE void init_rotation_xyz(X xAngle, Y yAngle, Z zAngle) noexcept {
            shz_mat4x4_init_rotation_xyz(this, static_cast<float>(xAngle), static_cast<float>(yAngle), static_cast<float>(zAngle));
        }

        template<typename Z, typename Y, typename X, typename = std::enable_if_t<is_radians_v<Z, Y, X>>>
        SHZ_FORCE_INLINE void init_rotation_zyx(Z zAngle, Y yAngle, X xAngle) noexcept {
            shz_mat4x4_init_rotation_zyx(this, static_cast<float>(zAngle), static_cast<float>(yAngle), static_cast<float>(xAngle));
        }

        template<typename Z, typename X, typename Y, typename = std::enable_if_t<is_radians_v<Z, X, Y>>>
        SHZ_FORCE_INLINE void init_rotation_zxy(Z zAngle, X xAngle, Y yAngle) noexcept {
            shz_mat4x4_init_rotation_zxy(this, static_cast<float>(zAngle), static_cast<float>(xAngle), static_cast<float>(yAngle));
        }

        template<typename Y, typename X, typename Z, typename = std::enable_if_t<is_radians_v<Y, X, Z>>>
        SHZ_FORCE_INLINE void init_rotation_yxz(Y yAngle, X xAngle, Z zAngle) noexcept {
            shz_mat4x4_init_rotation_yxz(this, static_cast<float>(yAngle), static_cast<float>(xAngle), static_cast<float>(zAngle));
        }

        template<typename Y, typename Z, typename X, typename = std::enable_if_t<is_radians_v<Y, Z, X>>>
        SHZ_FORCE_INLINE void init_rotation_yzx(Y yAngle, Z zAngle, X xAngle) noexcept {
            shz_mat4x4_init_rotation_yzx(this, static_cast<float>(yAngle), static_cast<float>(zAngle), static_cast<float>(xAngle));
        }

        SHZ_FORCE_INLINE void init_rotation(float angle, float x, float y, float z) noexcept {
            shz_mat4x4_init_rotation(this, angle, x, y, z);
        }

        SHZ_FORCE_INLINE void init_rotation(float angle, const vec3& axis) noexcept {
            init_rotation(angle, axis.x, axis.y, axis.z);
        }

        SHZ_FORCE_INLINE void init_rotation_dir(float angle, float x, float y, float z) noexcept {
            shz_mat4x4_init_rotation_dir(this, angle, x, y, z);
        }

        SHZ_FORCE_INLINE void init_rotation_dir(float angle, const vec3& dir) noexcept {
            init_rotation_dir(angle, dir.x, dir.y, dir.z);
        }

        SHZ_FORCE_INLINE void init_rotation(const quat& q) noexcept {
            shz_mat4x4_init_rotation_quat(this, q);
        }

        SHZ_FORCE_INLINE void init_diagonal(float x, float y, float z, float w) noexcept {
            shz_mat4x4_init_diagonal(this, x, y, z, w);
        }

        SHZ_FORCE_INLINE void init_diagonal(const vec4& v) noexcept {
            init_diagonal(v.x, v.y, v.z, v.w);
        }

        SHZ_FORCE_INLINE void init_upper_triangular(float col1, const vec2& col2, const vec3& col3, const vec4& col4) noexcept{
            shz_mat4x4_init_upper_triangular(this, col1, col2, col3, col4);
        }

        SHZ_FORCE_INLINE void init_lower_triangular(const vec4& col1, const vec3& col2, const vec2& col3, float col4) noexcept {
            shz_mat4x4_init_lower_triangular(this, col1, col2, col3, col4);
        }

        SHZ_FORCE_INLINE void init_symmetric_skew(float x, float y, float z) noexcept {
            shz_mat4x4_init_symmetric_skew(this, x, y, z);
        }

        SHZ_FORCE_INLINE void init_symmetric_skew(const vec3& v) noexcept {
            init_symmetric_skew(v.x, v.y, v.z);
        }

        SHZ_FORCE_INLINE void init_outer_product(const vec4& v1, const vec4& v2) noexcept {
            shz_mat4x4_init_outer_product(this, v1, v2);
        }

        SHZ_FORCE_INLINE void init_permutation_wxyz() noexcept {
            shz_mat4x4_init_permutation_wxyz(this);
        }

        SHZ_FORCE_INLINE void init_permutation_yzwx() noexcept {
            shz_mat4x4_init_permutation_yzwx(this);
        }

        SHZ_FORCE_INLINE void init_screen(float width, float height) noexcept {
            shz_mat4x4_init_screen(this, width, height);
        }

        SHZ_FORCE_INLINE void init_lookat(const vec3& eye, const vec3& center, const vec3& up) noexcept {
            shz_mat4x4_init_lookat(this, eye, center, up);
        }

        SHZ_FORCE_INLINE void init_ortho(float left, float right, float bottom, float top, float znear, float zfar) noexcept {
            shz_mat4x4_init_ortho(this, left, right, bottom, top, znear, zfar);
        }

        SHZ_FORCE_INLINE void init_frustum(float left, float right, float bottom, float top, float znear, float zfar) noexcept {
            shz_mat4x4_init_frustum(this, left, right, bottom, top, znear, zfar);
        }

        SHZ_FORCE_INLINE void init_perspective(float fov, float aspect, float znear) noexcept {
            shz_mat4x4_init_perspective(this, fov, aspect, znear);
        }

        //! @}

        /*! \name  Getting
            \brief Routines for getting specific values within a matrix
            @{
        */

        //! C++ wrapper for shz_mat4x4_row().
        SHZ_FORCE_INLINE vec4 row(size_t index) const noexcept {
            return shz_mat4x4_row(this, index);
        }

        //! C++ wrapper for shz_mat4x4_col().
        SHZ_FORCE_INLINE vec4 col(size_t index) const noexcept {
            return shz_mat4x4_col(this, index);
        }

        SHZ_FORCE_INLINE vec3 get_translation() const noexcept {
            return shz_mat4x4_get_translation(this);
        }

        /*! Returns the scaling components from the inner 3x3 matrix of XMTRX, as a 3D vector.

            \warning This routine assumes XMTRX is a standard TRS-style transform matrix,
                     without shearing or reflection.
        */
        SHZ_FORCE_INLINE vec3 get_scale() const noexcept {
            return shz_mat4x4_get_scale(this);
        }

        //! Returns both the angle and axis of rotation through the pointer arguments.
        SHZ_FORCE_INLINE void get_rotation(float* radians, shz_vec3_t* axis) const noexcept {
            shz_mat4x4_get_rotation(this, radians, axis);
        }

        //! Returns both the angle and axis of rotation as a std::pair.
        SHZ_FORCE_INLINE auto get_rotation() const noexcept -> std::pair<float, vec3> {
            std::pair<float, vec3> aa;
            shz_mat4x4_get_rotation(this, &std::get<0>(aa), &std::get<1>(aa));
            return aa;
        }

        //! C++ wrapper for shz_mat4x4_get_rotation_quat().
        SHZ_FORCE_INLINE quat get_rotation_quat() const noexcept {
            return shz_mat4x4_get_rotation_quat(this);
        }

        //! C++ wrapper for shz_mat4x4_get_rotation_xyz().
        SHZ_FORCE_INLINE vec3 get_rotation_xyz() const noexcept {
            return shz_mat4x4_get_rotation_xyz(this);
        }

        //! C++ wrapper for shz_mat4x4_get_rotation_zyx().
        SHZ_FORCE_INLINE vec3 get_rotation_zyx() const noexcept {
            return shz_mat4x4_get_rotation_zyx(this);
        }

        //! C++ wrapper for shz_mat4x4_get_rotation_zxy().
        SHZ_FORCE_INLINE vec3 get_rotation_zxy() const noexcept {
            return shz_mat4x4_get_rotation_zxy(this);
        }

        //! C++ wrapper for shz_mat4x4_get_rotation_yxz().
        SHZ_FORCE_INLINE vec3 get_rotation_yxz() const noexcept {
            return shz_mat4x4_get_rotation_yxz(this);
        }

        //! C++ wrapper for shz_mat4x4_get_rotation_yzx().
        SHZ_FORCE_INLINE vec3 get_rotation_yzx() const noexcept {
            return shz_mat4x4_get_rotation_yzx(this);
        }

        //! @}

        /*! \name  Setting
            \brief Routines for setting specific values within a matrix
            @{
        */

        SHZ_FORCE_INLINE void set_row(size_t index, vec4 values) noexcept {
            shz_mat4x4_set_row(this, index, values);
        }

        SHZ_FORCE_INLINE void set_col(size_t index, vec4 values) noexcept {
            shz_mat4x4_set_col(this, index, values);
        }

        SHZ_FORCE_INLINE void swap_rows(size_t row1, size_t row2) noexcept {
            shz_mat4x4_swap_rows(this, row1, row2);
        }

        SHZ_FORCE_INLINE void swap_cols(size_t col1, size_t col2) noexcept {
            shz_mat4x4_swap_cols(this, col1, col2);
        }

        SHZ_FORCE_INLINE void set_translation(float x, float y, float z) noexcept {
            shz_mat4x4_set_translation(this, x, y, z);
        }

        SHZ_FORCE_INLINE void set_translation(const vec3& v) noexcept {
            set_translation(v.x, v.y, v.z);
        }

        SHZ_FORCE_INLINE void set_scale(float x, float y, float z) noexcept {
            shz_mat4x4_set_scale(this, x, y, z);
        }

        SHZ_FORCE_INLINE void set_scale(const vec3& v) noexcept {
            set_scale(v.x, v.y, v.z);
        }

        SHZ_FORCE_INLINE void set_rotation(const quat& rot) noexcept {
            shz_mat4x4_set_rotation_quat(this, rot);
        }

        SHZ_FORCE_INLINE void set_diagonal(float x, float y, float z, float w) noexcept {
            shz_mat4x4_set_diagonal(this, x, y, z, w);
        }

        SHZ_FORCE_INLINE void set_diagonal(const vec4& v) noexcept {
            set_diagonal(v.x, v.y, v.z, v.w);
        }

        //! @}

        /*! \name  Applying
            \brief Routines for multiplying and accumulating onto the given matrix.
            @{
        */

        SHZ_FORCE_INLINE void apply(const shz_mat4x4_t& mat) noexcept {
            shz_mat4x4_apply(this, &mat);
        }

        SHZ_FORCE_INLINE void apply(const float mat[16]) noexcept {
            shz_mat4x4_apply_unaligned(this, mat);
        }

        SHZ_FORCE_INLINE void apply_transpose(const shz_mat4x4_t& mat) noexcept {
            shz_mat4x4_apply_transpose(this, &mat);
        }

        SHZ_FORCE_INLINE void apply_transpose(const float mat[16]) noexcept {
            shz_mat4x4_apply_transpose_unaligned(this, mat);
        }

        SHZ_FORCE_INLINE void scale_3x3(float x, float y, float z) noexcept {
            shz_mat4x4_scale_3x3(this, x, y, z);
        }

        SHZ_FORCE_INLINE void scale_3x3(const vec3& v) noexcept {
            scale_3x3(v.x, v.y, v.z);
        }

        SHZ_FORCE_INLINE void add_translation(float x, float y, float z) noexcept {
            shz_mat4x4_add_translation(this, x, y, z);
        }

        SHZ_FORCE_INLINE void add_translation(const vec3& v) noexcept {
            add_translation(v.x, v.y, v.z);
        }

        SHZ_FORCE_INLINE void lookat(vec3 pos, vec3 target, vec3 up) noexcept {
            shz_mat4x4_lookat(this, pos, target, up);
        }

        SHZ_FORCE_INLINE void ortho(float left, float right, float bottom, float top, float znear, float zfar) noexcept {
            shz_mat4x4_ortho(this, left, right, bottom, top, znear, zfar);
        }

        SHZ_FORCE_INLINE void frustum(float left, float right, float bottom, float top, float znear, float zfar) noexcept {
            shz_mat4x4_frustum(this, left, right, bottom, top, znear, zfar);
        }

        SHZ_FORCE_INLINE void perspective(float fov, float aspect, float znear) noexcept {
            shz_mat4x4_perspective(this, fov, aspect, znear);
        }

        SHZ_FORCE_INLINE void screen(float width, float height) noexcept {
            shz_mat4x4_screen(this, width, height);
        }

        SHZ_FORCE_INLINE void skew_symmetric(float x, float y, float z) noexcept {
            shz_mat4x4_skew_symmetric(this, x, y, z);
        }

        SHZ_FORCE_INLINE void permute_wxyz() noexcept {
            shz_mat4x4_permute_wxyz(this);
        }

        SHZ_FORCE_INLINE void permute_yzwx() noexcept {
            shz_mat4x4_permute_yzwx(this);
        }

        SHZ_FORCE_INLINE void permute_wzyx() noexcept {
            shz_mat4x4_permute_wzyx(this);
        }

        SHZ_FORCE_INLINE void apply_self() noexcept {
            shz_mat4x4_apply_self(this);
        }

        //! @}

        /*! \name  GL Transformations
            \brief OpenGL-style 4x4 matrix transforms.
            @{
        */

        SHZ_FORCE_INLINE void translate(float x, float y, float z) noexcept {
            shz_mat4x4_translate(this, x, y, z);
        }

        SHZ_FORCE_INLINE void translate(vec3 v) noexcept {
            translate(v.x, v.y, v.z);
        }

        SHZ_FORCE_INLINE void scale(float x, float y, float z) noexcept {
            shz_mat4x4_scale(this, x, y, z);
        }

        SHZ_FORCE_INLINE void scale(vec3 v) noexcept {
            scale(v.x, v.y, v.z);
        }

        SHZ_FORCE_INLINE void rotate_x(float radians) noexcept {
            shz_mat4x4_rotate_x(this, radians);
        }

        SHZ_FORCE_INLINE void rotate_y(float radians) noexcept {
            shz_mat4x4_rotate_y(this, radians);
        }

        SHZ_FORCE_INLINE void rotate_z(float radians) noexcept {
            shz_mat4x4_rotate_z(this, radians);
        }

        template<typename T, typename = std::enable_if_t<is_radians_v<T>>>
        SHZ_FORCE_INLINE void rotate_x(T radians) noexcept {
            shz_mat4x4_rotate_x(this, static_cast<float>(radians));
        }

        template<typename T, typename = std::enable_if_t<is_radians_v<T>>>
        SHZ_FORCE_INLINE void rotate_y(T radians) noexcept {
            shz_mat4x4_rotate_y(this, static_cast<float>(radians));
        }

        template<typename T, typename = std::enable_if_t<is_radians_v<T>>>
        SHZ_FORCE_INLINE void rotate_z(T radians) noexcept {
            shz_mat4x4_rotate_z(this, static_cast<float>(radians));
        }

        SHZ_FORCE_INLINE void rotate_xyz(float xRadians, float yRadians, float zRadians) noexcept {
            shz_mat4x4_rotate_xyz(this, xRadians, yRadians, zRadians);
        }

        SHZ_FORCE_INLINE void rotate_zyx(float zRadians, float yRadians, float xRadians) noexcept {
            shz_mat4x4_rotate_zyx(this, zRadians, yRadians, xRadians);
        }

        SHZ_FORCE_INLINE void rotate_zxy(float zRadians, float xRadians, float yRadians) noexcept {
            shz_mat4x4_rotate_zxy(this, zRadians, xRadians, yRadians);
        }

        SHZ_FORCE_INLINE void rotate_yxz(float yRadians, float xRadians, float zRadians) noexcept {
            shz_mat4x4_rotate_yxz(this, yRadians, xRadians, zRadians);
        }

        SHZ_FORCE_INLINE void rotate_yzx(float yRadians, float zRadians, float xRadians) noexcept {
            shz_mat4x4_rotate_yzx(this, yRadians, zRadians, xRadians);
        }

        SHZ_FORCE_INLINE void rotate_xyz(const vec3& angles) noexcept {
            shz_mat4x4_rotate_xyz(this, angles.x, angles.y, angles.z);
        }

        SHZ_FORCE_INLINE void rotate_zyx(const vec3& angles) noexcept {
            shz_mat4x4_rotate_zyx(this, angles.z, angles.y, angles.x);
        }

        SHZ_FORCE_INLINE void rotate_zxy(const vec3& angles) noexcept {
            shz_mat4x4_rotate_zxy(this, angles.z, angles.x, angles.y);
        }

        SHZ_FORCE_INLINE void rotate_yxz(const vec3& angles) noexcept {
            shz_mat4x4_rotate_yxz(this, angles.y, angles.x, angles.z);
        }

        SHZ_FORCE_INLINE void rotate_yzx(const vec3& angles) noexcept {
            shz_mat4x4_rotate_yzx(this, angles.y, angles.z, angles.x);
        }

        SHZ_FORCE_INLINE void rotate_x(uint16_t radians16) noexcept {
            shz_mat4x4_rotate_x_u16(this, radians16);
        }

        SHZ_FORCE_INLINE void rotate_y(uint16_t radians16) noexcept {
            shz_mat4x4_rotate_y_u16(this, radians16);
        }

        SHZ_FORCE_INLINE void rotate_z(uint16_t radians16) noexcept {
            shz_mat4x4_rotate_z_u16(this, radians16);
        }

        //! C++ wrapper around shz_mat4x4_rotate_x_yz().
        SHZ_FORCE_INLINE void rotate_x_yz(float y, float z) noexcept {
            shz_mat4x4_rotate_x_yz(this, y, z);
        }

        //! C++ wrapper around shz_mat4x4_rotate_y_xz().
        SHZ_FORCE_INLINE void rotate_y_xz(float x, float z) noexcept {
            shz_mat4x4_rotate_y_xz(this, x, z);
        }

        //! C++ wrapper around shz_mat4x4_rotate_z_xy().
        SHZ_FORCE_INLINE void rotate_z_xy(float x, float y) noexcept {
            shz_mat4x4_rotate_z_xy(this, x, y);
        }

        //! C++ wrapper around shz_mat4x4_billboard_x().
        SHZ_FORCE_INLINE void billboard_x(const vec3& pos, const vec3& eye) noexcept {
            shz_mat4x4_billboard_x(this, pos, eye);
        }

        //! C++ wrapper around shz_mat4x4_billboard_y().
        SHZ_FORCE_INLINE void billboard_y(const vec3& pos, const vec3& eye) noexcept {
            shz_mat4x4_billboard_y(this, pos, eye);
        }

        //! C++ wrapper around shz_mat4x4_billboard_z().
        SHZ_FORCE_INLINE void billboard_z(const vec3& pos, const vec3& eye) noexcept {
            shz_mat4x4_billboard_z(this, pos, eye);
        }

        SHZ_FORCE_INLINE void rotate_xyz(uint16_t xAngle, uint16_t yAngle, uint16_t zAngle) noexcept {
            shz_mat4x4_rotate_xyz_u16(this, xAngle, yAngle, zAngle);
        }

        SHZ_FORCE_INLINE void rotate_zyx(uint16_t zAngle, uint16_t yAngle, uint16_t xAngle) noexcept {
            shz_mat4x4_rotate_zyx_u16(this, zAngle, yAngle, xAngle);
        }

        SHZ_FORCE_INLINE void rotate_zxy(uint16_t zAngle, uint16_t xAngle, uint16_t yAngle) noexcept {
            shz_mat4x4_rotate_zxy_u16(this, zAngle, xAngle, yAngle);
        }

        SHZ_FORCE_INLINE void rotate_yxz(uint16_t yAngle, uint16_t xAngle, uint16_t zAngle) noexcept {
            shz_mat4x4_rotate_yxz_u16(this, yAngle, xAngle, zAngle);
        }

        SHZ_FORCE_INLINE void rotate_yzx(uint16_t yAngle, uint16_t zAngle, uint16_t xAngle) noexcept {
            shz_mat4x4_rotate_yzx_u16(this, yAngle, zAngle, xAngle);
        }

        template<typename X, typename Y, typename Z, typename = std::enable_if_t<is_radians_v<X, Y, Z>>>
        SHZ_FORCE_INLINE void rotate_xyz(X xRadians, Y yRadians, Z zRadians) noexcept {
            shz_mat4x4_rotate_xyz(this, static_cast<float>(xRadians), static_cast<float>(yRadians), static_cast<float>(zRadians));
        }

        template<typename Z, typename Y, typename X, typename = std::enable_if_t<is_radians_v<Z, Y, X>>>
        SHZ_FORCE_INLINE void rotate_zyx(Z zRadians, Y yRadians, X xRadians) noexcept {
            shz_mat4x4_rotate_zyx(this, static_cast<float>(zRadians), static_cast<float>(yRadians), static_cast<float>(xRadians));
        }

        template<typename Z, typename X, typename Y, typename = std::enable_if_t<is_radians_v<Z, X, Y>>>
        SHZ_FORCE_INLINE void rotate_zxy(Z zRadians, X xRadians, Y yRadians) noexcept {
            shz_mat4x4_rotate_zxy(this, static_cast<float>(zRadians), static_cast<float>(xRadians), static_cast<float>(yRadians));
        }

        template<typename Y, typename X, typename Z, typename = std::enable_if_t<is_radians_v<Y, X, Z>>>
        SHZ_FORCE_INLINE void rotate_yxz(Y yRadians, X xRadians, Z zRadians) noexcept {
            shz_mat4x4_rotate_yxz(this, static_cast<float>(yRadians), static_cast<float>(xRadians), static_cast<float>(zRadians));
        }

        template<typename Y, typename Z, typename X, typename = std::enable_if_t<is_radians_v<Y, Z, X>>>
        SHZ_FORCE_INLINE void rotate_yzx(Y yRadians, Z zRadians, X xRadians) noexcept {
            shz_mat4x4_rotate_yzx(this, static_cast<float>(yRadians), static_cast<float>(zRadians), static_cast<float>(xRadians));
        }

        SHZ_FORCE_INLINE void rotate(float radians, float xAxis, float yAxis, float zAxis) noexcept {
            shz_mat4x4_rotate(this, radians, xAxis, yAxis, zAxis);
        }

        SHZ_FORCE_INLINE void rotate(float radians, vec3 axis) noexcept {
            rotate(radians, axis.x, axis.y, axis.z);
        }

        SHZ_FORCE_INLINE void rotate(const quat& q) noexcept {
            shz_mat4x4_rotate_quat(this, q);
        }

        SHZ_FORCE_INLINE void rotate_dir(float radians, float x, float y, float z) noexcept {
            shz_mat4x4_rotate_dir(this, radians, x, y, z);
        }

        SHZ_FORCE_INLINE void rotate_dir(float radians, vec3 dir) noexcept {
            rotate_dir(radians, dir.x, dir.y, dir.z);
        }

        //! C++ wrapper around shz_mat4x4_rotate_u16().
        SHZ_FORCE_INLINE void rotate(uint16_t radians16, float xAxis, float yAxis, float zAxis) noexcept {
            shz_mat4x4_rotate_u16(this, radians16, xAxis, yAxis, zAxis);
        }

        //! C++ wrapper around shz_mat4x4_rotate_u16().
        SHZ_FORCE_INLINE void rotate(uint16_t radians16, const vec3& axis) noexcept {
            rotate(radians16, axis.x, axis.y, axis.z);
        }

        //! C++ wrapper around shz_mat4x4_rotate_dir_u16(). The axis must be prenormalized!
        SHZ_FORCE_INLINE void rotate_dir(uint16_t radians16, float x, float y, float z) noexcept {
            shz_mat4x4_rotate_dir_u16(this, radians16, x, y, z);
        }

        //! C++ wrapper around shz_mat4x4_rotate_dir_u16(). The axis must be prenormalized!
        SHZ_FORCE_INLINE void rotate_dir(uint16_t radians16, const vec3& dir) noexcept {
            rotate_dir(radians16, dir.x, dir.y, dir.z);
        }

        //! @}

        /*! \name  Reverse GL Transformations
            \brief Pre-multiplication variants of OpenGL-style 4x4 matrix transforms.
            @{
        */

        /*! Pre-multiplies and accumulates the given matrix onto the 3D translation matrix with the given components.

            \warning This routin clobbers XMTRX.
        */
        SHZ_FORCE_INLINE void translate_reverse(float x, float y, float z) noexcept {
            shz_mat4x4_translate_reverse(this, x, y, z);
        }

        /*! Pre-multiplies and accumulates the given matrix onto the 3D translation matrix with the given position vector.

            \warning This routin clobbers XMTRX.
        */
        SHZ_FORCE_INLINE void translate_reverse(const shz::vec3& pos) noexcept {
            translate_reverse(pos.x, pos.y, pos.z);
        }

        /*! Pre-multiplies and accumulates the given matrix onto the 3D scaling matrix with the given components.

            \warning This routine clobbers XMTRX
        */
        SHZ_FORCE_INLINE void scale_reverse(float x, float y, float z) noexcept {
            shz_mat4x4_scale_reverse(this, x, y, z);
        }

        /*! Pre-multiplies and accumulates the given matrix onto the 3D scaling matrix with the given size vector.

            \warning This routine clobbers XMTRX
        */
        SHZ_FORCE_INLINE void scale_reverse(const shz::vec3& size) noexcept {
            scale_reverse(size.x, size.y, size.z);
        }

        //! @}

        /*! \name  Multiplication
            \brief Routines for multiplying two matrices and storing the result in a third.
            @{
        */

        SHZ_FORCE_INLINE static void mult(shz_mat4x4_t* dst, const shz_mat4x4_t& lhs, const shz_mat4x4_t& rhs) noexcept {
            shz_mat4x4_mult(dst, &lhs, &rhs);
        }

        SHZ_FORCE_INLINE static void mult(shz_mat4x4_t* dst, const shz_mat4x4_t& lhs, const float rhs[16]) noexcept {
            shz_mat4x4_mult_unaligned(dst, &lhs, rhs);
        }

        SHZ_FORCE_INLINE static void mult_transpose(shz_mat4x4_t* dst, const shz_mat4x4_t& lhs, const shz_mat4x4_t& rhs) noexcept {
            shz_mat4x4_mult_transpose(dst, &lhs, &rhs);
        }

        SHZ_FORCE_INLINE static void mult_transpose(shz_mat4x4_t* dst, const shz_mat4x4_t& lhs, const float rhs[16]) noexcept {
            shz_mat4x4_mult_transpose_unaligned(dst, &lhs, rhs);
        }

        //! @}

        /*! \name  Transforming
            \brief Routines for transforming vectors and points by a matrix.
            @{
        */

        SHZ_FORCE_INLINE vec2 transform(const vec2& in) const noexcept {
            return shz_mat4x4_transform_vec2(this, in);
        }

        SHZ_FORCE_INLINE vec3 transform(const vec3& in) const noexcept {
            return shz_mat4x4_transform_vec3(this, in);
        }

        SHZ_FORCE_INLINE vec4 transform(const vec4& in) const noexcept {
            return shz_mat4x4_transform_vec4(this, in);
        }

        SHZ_FORCE_INLINE vec2 transform_point(const vec2& pt) const noexcept {
            return shz_mat4x4_transform_point2(this, pt);
        }

        SHZ_FORCE_INLINE vec3 transform_point(const vec3& pt) const noexcept {
            return shz_mat4x4_transform_point3(this, pt);
        }

        SHZ_FORCE_INLINE vec2 transform_transpose(const vec2& in) const noexcept {
            return shz_mat4x4_transform_vec2_transpose(this, in);
        }

        SHZ_FORCE_INLINE vec3 transform_transpose(const vec3& in) const noexcept {
            return shz_mat4x4_transform_vec3_transpose(this, in);
        }

        SHZ_FORCE_INLINE vec4 transform_transpose(const vec4& in) const noexcept {
            return shz_mat4x4_transform_vec4_transpose(this, in);
        }

        SHZ_FORCE_INLINE vec2 transform_point_transpose(const vec2& pt) const noexcept {
            return shz_mat4x4_transform_point2_transpose(this, pt);
        }

        SHZ_FORCE_INLINE vec3 transform_point_transpose(const vec3& pt) const noexcept {
            return shz_mat4x4_transform_point3_transpose(this, pt);
        }

        //! @}

        /*! \name  Miscellaneous
            \brief Other matrix-related operations and routines
            @{
        */

        SHZ_FORCE_INLINE static void copy(shz_mat4x4_t* lhs, const shz_mat4x4_t& rhs) noexcept {
            shz_mat4x4_copy(lhs, &rhs);
        }

        SHZ_FORCE_INLINE static void copy(shz_mat4x4_t* lhs, const float rhs[16]) noexcept {
            shz_mat4x4_copy_unaligned(lhs, rhs);
        }

        friend SHZ_FORCE_INLINE void swap(shz_mat4x4_t& matA, shz_mat4x4_t& matB) noexcept {
            shz_mat4x4_swap(&matA, &matB);
        }

        SHZ_FORCE_INLINE float determinant() const noexcept {
            return shz_mat4x4_determinant(this);
        }

        SHZ_FORCE_INLINE float trace() const noexcept {
            return shz_mat4x4_trace(this);
        }

        SHZ_FORCE_INLINE void inverse(mat4x4* out) const noexcept {
            shz_mat4x4_inverse(this, out);
        }

        SHZ_FORCE_INLINE void inverse_block_triangular(mat4x4* out) const noexcept {
            shz_mat4x4_inverse_block_triangular(this, out);
        }

        SHZ_FORCE_INLINE void inverse_rigid(mat4x4* out) const noexcept {
            shz_mat4x4_inverse_rigid(this, out);
        }

        SHZ_FORCE_INLINE void decompose(vec3* translation, quat* rotation, vec3* scale) const noexcept {
            shz_mat4x4_decompose(this, translation, rotation, scale);
        }

        /*! Adds and accumulates a scaled 4x4 matrix into the given matrix.

            Each component of \p joint_matrix will be multiplied by \p weight, with the result
            being added to the existing value of that component in \p dst.

            This is useful for accumulating weighted joint matrices onto an initially
            zeroed-out matrix.

            \warning This routine clobbers XMTRX.

            \sa shz_mat4x4_init_zero()
        */
        SHZ_FORCE_INLINE void blend(const shz_mat4x4_t& matrix, float weight) noexcept {
            shz_mat4x4_blend(this, &matrix, weight);
        }

        //! @}

        /*! \name  Deprecated
            \brief Deprecated routines, kept only for backwards compatibility.
            @{
        */

        SHZ_DEPRECATED("Operation is always safe now. Use default version.")
        SHZ_FORCE_INLINE void init_identity_safe() noexcept {
            shz_mat4x4_init_identity(this);
        }

        //! Deprecated C++ wrapper around shz_mat4x4_to_quat(). Renamed to get_rotation_quat().
        SHZ_DEPRECATED("Renamed to shz::mat4x4::get_rotation_quat().")
        SHZ_FORCE_INLINE quat to_quat() const noexcept {
            return get_rotation_quat();
        }

        //! Deprecated C++ wrapper around shz_mat4x4_apply_scale(). Renamed to scale_3x3().
        SHZ_DEPRECATED("Renamed to shz::mat4x4::scale_3x3().")
        SHZ_FORCE_INLINE void apply_scale(float x, float y, float z) noexcept {
            scale_3x3(x, y, z);
        }

        //! Deprecated C++ wrapper around shz_mat4x4_apply_scale(). Renamed to scale_3x3().
        SHZ_DEPRECATED("Renamed to shz::mat4x4::scale_3x3().")
        SHZ_FORCE_INLINE void apply_scale(const vec3& v) noexcept {
            scale_3x3(v.x, v.y, v.z);
        }

        //! Deprecated C++ wrapper around shz_mat4x4_apply_translation(). Renamed to add_translation().
        SHZ_DEPRECATED("Renamed to shz::mat4x4::add_translation().")
        SHZ_FORCE_INLINE void apply_translation(float x, float y, float z) noexcept {
            add_translation(x, y, z);
        }

        //! Deprecated C++ wrapper around shz_mat4x4_apply_translation(). Renamed to add_translation().
        SHZ_DEPRECATED("Renamed to shz::mat4x4::add_translation().")
        SHZ_FORCE_INLINE void apply_translation(const vec3& v) noexcept {
            add_translation(v.x, v.y, v.z);
        }

        //! Deprecated C++ wrapper around shz_mat4x4_apply_rotation_x(). Renamed to rotate_x().
        SHZ_DEPRECATED("Renamed to shz::mat4x4::rotate_x().")
        SHZ_FORCE_INLINE void apply_rotation_x(float angle) noexcept {
            rotate_x(angle);
        }

        //! Deprecated C++ wrapper around shz_mat4x4_apply_rotation_y(). Renamed to rotate_y().
        SHZ_DEPRECATED("Renamed to shz::mat4x4::rotate_y().")
        SHZ_FORCE_INLINE void apply_rotation_y(float angle) noexcept {
            rotate_y(angle);
        }

        //! Deprecated C++ wrapper around shz_mat4x4_apply_rotation_z(). Renamed to rotate_z().
        SHZ_DEPRECATED("Renamed to shz::mat4x4::rotate_z().")
        SHZ_FORCE_INLINE void apply_rotation_z(float angle) noexcept {
            rotate_z(angle);
        }

        //! Deprecated C++ wrapper around shz_mat4x4_apply_rotation_xyz(). Renamed to rotate_xyz().
        SHZ_DEPRECATED("Renamed to shz::mat4x4::rotate_xyz().")
        SHZ_FORCE_INLINE void apply_rotation_xyz(float xAngle, float yAngle, float zAngle) noexcept {
            rotate_xyz(xAngle, yAngle, zAngle);
        }

        //! Deprecated C++ wrapper around shz_mat4x4_apply_rotation_zyx(). Renamed to rotate_zyx().
        SHZ_DEPRECATED("Renamed to shz::mat4x4::rotate_zyx().")
        SHZ_FORCE_INLINE void apply_rotation_zyx(float zAngle, float yAngle, float xAngle) noexcept {
            rotate_zyx(zAngle, yAngle, xAngle);
        }

        //! Deprecated C++ wrapper around shz_mat4x4_apply_rotation_zxy(). Renamed to rotate_zxy().
        SHZ_DEPRECATED("Renamed to shz::mat4x4::rotate_zxy().")
        SHZ_FORCE_INLINE void apply_rotation_zxy(float zAngle, float xAngle, float yAngle) noexcept {
            rotate_zxy(zAngle, xAngle, yAngle);
        }

        //! Deprecated C++ wrapper around shz_mat4x4_apply_rotation_yxz(). Renamed to rotate_yxz().
        SHZ_DEPRECATED("Renamed to shz::mat4x4::rotate_yxz().")
        SHZ_FORCE_INLINE void apply_rotation_yxz(float yAngle, float xAngle, float zAngle) noexcept {
            rotate_yxz(yAngle, xAngle, zAngle);
        }

        //! Deprecated C++ wrapper around shz_mat4x4_apply_rotation(). Renamed to rotate().
        SHZ_DEPRECATED("Renamed to shz::mat4x4::rotate().")
        SHZ_FORCE_INLINE void apply_rotation(float angle, float x, float y, float z) noexcept {
            rotate(angle, x, y, z);
        }

        //! Deprecated C++ wrapper around shz_mat4x4_apply_rotation(). Renamed to rotate().
        SHZ_DEPRECATED("Renamed to shz::mat4x4::rotate().")
        SHZ_FORCE_INLINE void apply_rotation(float angle, vec3 axis) noexcept {
            rotate(angle, axis.x, axis.y, axis.z);
        }

        //! Deprecated C++ wrapper around shz_mat4x4_apply_rotation_quat(). Renamed to rotate().
        SHZ_DEPRECATED("Renamed to shz::mat4x4::rotate().")
        SHZ_FORCE_INLINE void apply_rotation(const quat& q) noexcept {
            rotate(q);
        }

        //! Deprecated C++ wrapper around shz_mat4x4_apply_lookat(). Renamed to lookat().
        SHZ_DEPRECATED("Renamed to shz::mat4x4::lookat().")
        SHZ_FORCE_INLINE void apply_lookat(vec3 pos, vec3 target, vec3 up) noexcept {
            lookat(pos, target, up);
        }

        //! Deprecated C++ wrapper around shz_mat4x4_apply_ortho(). Renamed to ortho().
        SHZ_DEPRECATED("Renamed to shz::mat4x4::ortho().")
        SHZ_FORCE_INLINE void apply_ortho(float left, float right, float bottom, float top, float znear, float zfar) noexcept {
            ortho(left, right, bottom, top, znear, zfar);
        }

        //! Deprecated C++ wrapper around shz_mat4x4_apply_frustum(). Renamed to frustum().
        SHZ_DEPRECATED("Renamed to shz::mat4x4::frustum().")
        SHZ_FORCE_INLINE void apply_frustum(float left, float right, float bottom, float top, float znear, float zfar) noexcept {
            frustum(left, right, bottom, top, znear, zfar);
        }

        //! Deprecated C++ wrapper around shz_mat4x4_apply_perspective(). Renamed to perspective().
        SHZ_DEPRECATED("Renamed to shz::mat4x4::perspective().")
        SHZ_FORCE_INLINE void apply_perspective(float fov, float aspect, float znear) noexcept {
            perspective(fov, aspect, znear);
        }

        //! Deprecated C++ wrapper around shz_mat4x4_apply_screen(). Renamed to screen().
        SHZ_DEPRECATED("Renamed to shz::mat4x4::screen().")
        SHZ_FORCE_INLINE void apply_screen(float width, float height) noexcept {
            screen(width, height);
        }

        //! Deprecated C++ wrapper around shz_mat4x4_apply_symmetric_skew(). Renamed to skew_symmetric().
        SHZ_DEPRECATED("Renamed to shz::mat4x4::skew_symmetric().")
        SHZ_FORCE_INLINE void apply_symmetric_skew(float x, float y, float z) noexcept {
            skew_symmetric(x, y, z);
        }

        //! Deprecated C++ wrapper around shz_mat4x4_apply_permutation_wxyz(). Renamed to permute_wxyz().
        SHZ_DEPRECATED("Renamed to shz::mat4x4::permute_wxyz().")
        SHZ_FORCE_INLINE void apply_permutation_wxyz() noexcept {
            permute_wxyz();
        }

        //! Deprecated C++ wrapper around shz_mat4x4_apply_permutation_yzwx(). Renamed to permute_yzwx().
        SHZ_DEPRECATED("Renamed to shz::mat4x4::permute_yzwx().")
        SHZ_FORCE_INLINE void apply_permutation_yzwx() noexcept {
            permute_yzwx();
        }

        //! @}
    };

    //! Alternate mat4x4 C++ alias for those who like POSIX style.
    using mat4x4_t = mat4x4;
}

#endif
