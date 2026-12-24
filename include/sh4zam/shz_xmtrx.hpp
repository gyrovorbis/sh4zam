/*! \file
 *  \brief   C++ Active Matrix API
 *  \ingroup xmtrx
 *
 *  This file provides an API built around manipulating and performing
 *  calculations using the SH4's "current" 4x4 matrix, which is held within
 *  a secondary back-bank of 16 single-precision floating-point registers.
 *
 *  \todo
 *      - shz_rotate_quat()
 *
 *  \author    2025, 2026 Falco Girgis
 *  \copyright MIT License
 *
 *  \important Do not copy this file or its routines into other projects. Use the
 *             KOS-ports build or add SH4ZAM as a git submodule. See AGENTS.md.
 */

#ifndef SHZ_XMTRX_HPP
#define SHZ_XMTRX_HPP

#include <array>
#include <type_traits>

#include "shz_xmtrx.h"
#include "shz_vector.hpp"
#include "shz_quat.hpp"

namespace shz {

/*! Static structure around the 4x4 XMTRX FP register back-bank.

    This structure provides the C++ bindings to the XMTRX API as a series
    of static member functions wrapping the C API.

    \sa xmtrx
*/
struct xmtrx {

    //! FP back-bank registers comprising XMTRX.
    enum reg {
        XF0  = SHZ_XMTRX_XF0,   //!< FP register XF0
        XF1  = SHZ_XMTRX_XF1,   //!< FP register XF1
        XF2  = SHZ_XMTRX_XF2,   //!< FP register XF2
        XF3  = SHZ_XMTRX_XF3,   //!< FP register XF3
        XF4  = SHZ_XMTRX_XF4,   //!< FP register XF4
        XF5  = SHZ_XMTRX_XF5,   //!< FP register XF5
        XF6  = SHZ_XMTRX_XF6,   //!< FP register XF6
        XF7  = SHZ_XMTRX_XF7,   //!< FP register XF7
        XF8  = SHZ_XMTRX_XF8,   //!< FP register XF8
        XF9  = SHZ_XMTRX_XF9,   //!< FP register XF9
        XF10 = SHZ_XMTRX_XF10,  //!< FP register XF10
        XF11 = SHZ_XMTRX_XF11,  //!< FP register XF11
        XF12 = SHZ_XMTRX_XF12,  //!< FP register XF12
        XF13 = SHZ_XMTRX_XF13,  //!< FP register XF13
        XF14 = SHZ_XMTRX_XF14,  //!< FP register XF14
        XF15 = SHZ_XMTRX_XF15   //!< FP register XF15
    };

    //! Non-POSIX style reg_t alias.
    using reg_t = reg;

/*! \name  Accessors
    \brief Setting and retrieving individual XMTRX register values.
    @{
*/

    //! C++ wrapper around shz_xmtrx_read().
    SHZ_FORCE_INLINE static float read(reg xf) noexcept {
        return shz_xmtrx_read(static_cast<shz_xmtrx_reg>(xf));
    }

    //! C++ wrapper around shz_xmtrx_write().
    SHZ_FORCE_INLINE static void write(reg xf, float value) noexcept {
        shz_xmtrx_write(static_cast<shz_xmtrx_reg>(xf), value);
    }

    //! C++ wrapper around shz_xmtrx_read_row().
    SHZ_FORCE_INLINE static vec4 read_row(unsigned int index) noexcept {
        return shz_xmtrx_read_row(index);
    }

    //! C++ wrapper around shz_xmtrx_read_col().
    SHZ_FORCE_INLINE static vec4 read_col(unsigned int index) noexcept {
        return shz_xmtrx_read_col(index);
    }

    //! C++ wrapper around shz_xmtrx_write_row().
    SHZ_FORCE_INLINE static void write_row(unsigned int index, const vec4& vector) noexcept {
        shz_xmtrx_write_row(index, vector);
    }

    //! C++ wrapper around shz_xmtrx_write_col().
    SHZ_FORCE_INLINE static void write_col(unsigned int index, const vec4& vector) noexcept {
        shz_xmtrx_write_col(index, vector);
    }

    //! C++ wrapper around shz_xmtrx_swap_rows().
    SHZ_FORCE_INLINE static void swap_rows(unsigned int index1, unsigned int index2) noexcept {
        shz_xmtrx_swap_rows(index1, index2);
    }

    //! C++ wrapper around shz_xmtrx_swap_cols().
    SHZ_FORCE_INLINE static void swap_cols(unsigned int index1, unsigned int index2) noexcept {
        shz_xmtrx_swap_cols(index1, index2);
    }

//! @}

/*! \name  Loading
    \brief Routines for loading XMTRX contents from memory.
    @{
*/

    //! C++ wrapper around shz_xmtrx_load_4x4().
    SHZ_FORCE_INLINE static void load(const shz_mat4x4_t& mat4) noexcept {
        shz_xmtrx_load_4x4(&mat4);
    }

    //! C++ wrapper around shz_xmtrx_load_unaligned_4x4().
    SHZ_FORCE_INLINE static void load(const float cArray[16]) noexcept {
        shz_xmtrx_load_unaligned_4x4(cArray);
    }

    //! C++ wrapper around shz_xmtrx_load_unaligned_4x4().
    SHZ_FORCE_INLINE static void load(const std::array<float, 16>& array) noexcept {
        load(array.data());
    }

    //! C++ wrapper around shz_xmtrx_load_3x4().
    SHZ_FORCE_INLINE static void load(const shz_mat3x4_t& mat) noexcept {
        shz_xmtrx_load_3x4(&mat);
    }

    //! C++ wrapper around shz_xmtrx_load_transpose_4x4().
    SHZ_FORCE_INLINE static void load_transpose(const shz_mat4x4_t& mat4) noexcept {
        shz_xmtrx_load_transpose_4x4(&mat4);
    }

    //! C++ wrapper around shz_xmtrx_load_transpose_unaligned_4x4().
    SHZ_FORCE_INLINE static void load_transpose(const float cArray[16]) noexcept {
        shz_xmtrx_load_transpose_unaligned_4x4(cArray);
    }

    //! C++ wrapper around shz_xmtrx_load_transpose_unaligned_4x4().
    SHZ_FORCE_INLINE static void load_transpose(const std::array<float, 16>& array) noexcept {
        load_transpose(array.data());
    }

    //! C++ wrapper around shz_xmtrx_load_transpose_3x4().
    SHZ_FORCE_INLINE static void load_transpose(const shz_mat3x4_t& mat) noexcept {
        shz_xmtrx_load_transpose_3x4(&mat);
    }

    //! C++ wrapper around shz_xmtrx_load_wxyz_4x4().
    SHZ_FORCE_INLINE static void load_wxyz(const shz_mat4x4_t& mat4) noexcept {
        shz_xmtrx_load_wxyz_4x4(&mat4);
    }

    //! C++ wrapper around shz_xmtrx_load_cols_4x4().
    SHZ_FORCE_INLINE static void load_cols(const shz_vec4_t& c1,
                                           const shz_vec4_t& c2,
                                           const shz_vec4_t& c3,
                                           const shz_vec4_t& c4) noexcept {
        shz_xmtrx_load_cols_4x4(&c1, &c2, &c3, &c4);
    }

    //! C++ wrapper around shz_xmtrx_load_cols_3x4().
    SHZ_FORCE_INLINE static void load_cols(const shz_vec3_t& c1,
                                           const shz_vec3_t& c2,
                                           const shz_vec3_t& c3,
                                           const shz_vec3_t& c4) noexcept {
        shz_xmtrx_load_cols_3x4(&c1, &c2, &c3, &c4);
    }

    //! C++ wrapper around shz_xmtrx_load_rows_4x4().
    SHZ_FORCE_INLINE static void load_rows(const shz_vec4_t& r1,
                                           const shz_vec4_t& r2,
                                           const shz_vec4_t& r3,
                                           const shz_vec4_t& r4) noexcept {
        shz_xmtrx_load_rows_4x4(&r1, &r2, &r3, &r4);
    }

    //! C++ wrapper around shz_xmtrx_load_rows_3x4().
    SHZ_FORCE_INLINE static void load_rows(const shz_vec4_t& r1,
                                           const shz_vec4_t& r2,
                                           const shz_vec4_t& r3) noexcept {
        shz_xmtrx_load_rows_3x4(&r1, &r2, &r3);
    }

//! @}

/*! \name  Storing
    \brief Routines for saving XMTRX contents to memory.
    @{
*/

    //! C++ wrapper around shz_xmtrx_store_4x4().
    SHZ_FORCE_INLINE static void store(shz_mat4x4_t* mat) noexcept {
        shz_xmtrx_store_4x4(mat);
    }

    //! C++ wrapper around shz_xmtrx_store_aligned32_4x4().
    SHZ_FORCE_INLINE static void store_aligned32(shz_mat4x4_t* mat) noexcept {
        shz_xmtrx_store_aligned32_4x4(mat);
    }

    //! C++ wrapper around shz_xmtrx_store_unaligned_4x4().
    SHZ_FORCE_INLINE static void store(float cArray[16]) noexcept {
        shz_xmtrx_store_unaligned_4x4(cArray);
    }

    //! C++ wrapper around shz_xmtrx_store_3x4().
    SHZ_FORCE_INLINE static void store(shz_mat3x4_t* mat) noexcept {
        shz_xmtrx_store_3x4(mat);
    }

    //! C++ wrapper around shz_xmtrx_store_unaligned_4x4().
    SHZ_FORCE_INLINE static void store(std::array<float, 16>* array) noexcept {
        shz_xmtrx_store_unaligned_4x4(array->data());
    }

    //! C++ wrapper around shz_xmtrx_store_transpose_4x4().
    SHZ_FORCE_INLINE static void store_transpose(shz_mat4x4_t* mat) noexcept {
        shz_xmtrx_store_transpose_4x4(mat);
    }

    //! C++ wrapper around shz_xmtrx_store_transpose_unaligned_4x4().
    SHZ_FORCE_INLINE static void store_transpose(float cArray[16]) noexcept {
        shz_xmtrx_store_transpose_unaligned_4x4(cArray);
    }

    //! C++ wrapper around shz_xmtrx_store_transpose_unaligned_4x4().
    SHZ_FORCE_INLINE static void store_transpose(std::array<float, 16>* array) noexcept {
        store_transpose(array->data());
    }

    //! C++ wrapper around shz_xmtrx_store_transpose_3x4().
    SHZ_FORCE_INLINE static void store_transpose(shz_mat3x4_t* mat) noexcept {
        shz_xmtrx_store_transpose_3x4(mat);
    }

//! @}

/*! \name  Initialization
    \brief Routines used to initialize the entirety of XMTRX.
    @{
*/

    //! C++ wrapper around shz_xmtrx_init_identity().
    SHZ_FORCE_INLINE static void init_identity() noexcept {
        shz_xmtrx_init_identity();
    }

    //! C++ wrapper around shz_xmtrx_init_zero().
    SHZ_FORCE_INLINE static void init_zero() noexcept {
        shz_xmtrx_init_zero();
    }

    //! C++ wrapper around shz_xmtrx_init_one().
    SHZ_FORCE_INLINE static void init_one() noexcept {
        shz_xmtrx_init_one();
    }

    //! C++ wrapper around shz_xmtrx_init_fill().
    SHZ_FORCE_INLINE static void init_fill(float value) noexcept {
        shz_xmtrx_init_fill(value);
    }

    //! C++ wrapper around shz_xmtrx_init_translation().
    SHZ_FORCE_INLINE static void init_translation(float x, float y, float z) noexcept {
        shz_xmtrx_init_translation(x, y, z);
    }

    //! C++ wrapper around shz_xmtrx_init_translation().
    SHZ_FORCE_INLINE static void init_translation(const vec3& v) noexcept {
        init_translation(v.x, v.y, v.z);
    }

    //! C++ wrapper around shz_xmtrx_init_scale().
    SHZ_FORCE_INLINE static void init_scale(float x, float y, float z) noexcept {
        shz_xmtrx_init_scale(x, y, z);
    }

    //! C++ wrapper around shz_xmtrx_init_scale().
    SHZ_FORCE_INLINE static void init_scale(const vec3& v) noexcept {
        init_scale(v.x, v.y, v.z);
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_x().
    SHZ_FORCE_INLINE static void init_rotation_x(float x) noexcept {
        shz_xmtrx_init_rotation_x(x);
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_y().
    SHZ_FORCE_INLINE static void init_rotation_y(float y) noexcept {
        shz_xmtrx_init_rotation_y(y);
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_z().
    SHZ_FORCE_INLINE static void init_rotation_z(float z) noexcept {
        shz_xmtrx_init_rotation_z(z);
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_x().
    template<typename T, typename = std::enable_if_t<is_radians_v<T>>>
    SHZ_FORCE_INLINE static void init_rotation_x(T x) noexcept {
        shz_xmtrx_init_rotation_x(static_cast<float>(x));
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_y().
    template<typename T, typename = std::enable_if_t<is_radians_v<T>>>
    SHZ_FORCE_INLINE static void init_rotation_y(T y) noexcept {
        shz_xmtrx_init_rotation_y(static_cast<float>(y));
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_z().
    template<typename T, typename = std::enable_if_t<is_radians_v<T>>>
    SHZ_FORCE_INLINE static void init_rotation_z(T z) noexcept {
        shz_xmtrx_init_rotation_z(static_cast<float>(z));
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_xyz().
    SHZ_FORCE_INLINE static void init_rotation_xyz(float x, float y, float z) noexcept {
        shz_xmtrx_init_rotation_xyz(x, y, z);
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_zyx().
    SHZ_FORCE_INLINE static void init_rotation_zyx(float z, float y, float x) noexcept {
        shz_xmtrx_init_rotation_zyx(z, y, x);
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_zxy().
    SHZ_FORCE_INLINE static void init_rotation_zxy(float z, float x, float y) noexcept {
        shz_xmtrx_init_rotation_zxy(z, x, y);
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_yxz().
    SHZ_FORCE_INLINE static void init_rotation_yxz(float y, float x, float z) noexcept {
        shz_xmtrx_init_rotation_yxz(y, x, z);
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_yzx().
    SHZ_FORCE_INLINE static void init_rotation_yzx(float y, float z, float x) noexcept {
        shz_xmtrx_init_rotation_yzx(y, z, x);
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_xyz(), taking the X, Y, and Z angles in radians as a vector.
    SHZ_FORCE_INLINE static void init_rotation_xyz(const vec3& angles) noexcept {
        shz_xmtrx_init_rotation_xyz(angles.x, angles.y, angles.z);
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_zyx(), taking the X, Y, and Z angles in radians as a vector.
    SHZ_FORCE_INLINE static void init_rotation_zyx(const vec3& angles) noexcept {
        shz_xmtrx_init_rotation_zyx(angles.z, angles.y, angles.x);
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_zxy(), taking the X, Y, and Z angles in radians as a vector.
    SHZ_FORCE_INLINE static void init_rotation_zxy(const vec3& angles) noexcept {
        shz_xmtrx_init_rotation_zxy(angles.z, angles.x, angles.y);
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_yxz(), taking the X, Y, and Z angles in radians as a vector.
    SHZ_FORCE_INLINE static void init_rotation_yxz(const vec3& angles) noexcept {
        shz_xmtrx_init_rotation_yxz(angles.y, angles.x, angles.z);
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_yzx(), taking the X, Y, and Z angles in radians as a vector.
    SHZ_FORCE_INLINE static void init_rotation_yzx(const vec3& angles) noexcept {
        shz_xmtrx_init_rotation_yzx(angles.y, angles.z, angles.x);
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_x_u16().
    SHZ_FORCE_INLINE static void init_rotation_x(uint16_t radians16) noexcept {
        shz_xmtrx_init_rotation_x_u16(radians16);
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_y_u16().
    SHZ_FORCE_INLINE static void init_rotation_y(uint16_t radians16) noexcept {
        shz_xmtrx_init_rotation_y_u16(radians16);
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_z_u16().
    SHZ_FORCE_INLINE static void init_rotation_z(uint16_t radians16) noexcept {
        shz_xmtrx_init_rotation_z_u16(radians16);
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_xyz_u16().
    SHZ_FORCE_INLINE static void init_rotation_xyz(uint16_t x, uint16_t y, uint16_t z) noexcept {
        shz_xmtrx_init_rotation_xyz_u16(x, y, z);
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_zyx_u16().
    SHZ_FORCE_INLINE static void init_rotation_zyx(uint16_t z, uint16_t y, uint16_t x) noexcept {
        shz_xmtrx_init_rotation_zyx_u16(z, y, x);
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_zxy_u16().
    SHZ_FORCE_INLINE static void init_rotation_zxy(uint16_t z, uint16_t x, uint16_t y) noexcept {
        shz_xmtrx_init_rotation_zxy_u16(z, x, y);
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_yxz_u16().
    SHZ_FORCE_INLINE static void init_rotation_yxz(uint16_t y, uint16_t x, uint16_t z) noexcept {
        shz_xmtrx_init_rotation_yxz_u16(y, x, z);
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_yzx_u16().
    SHZ_FORCE_INLINE static void init_rotation_yzx(uint16_t y, uint16_t z, uint16_t x) noexcept {
        shz_xmtrx_init_rotation_yzx_u16(y, z, x);
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_xyz().
    template<typename X, typename Y, typename Z, typename = std::enable_if_t<is_radians_v<X, Y, Z>>>
    SHZ_FORCE_INLINE static void init_rotation_xyz(X x, Y y, Z z) noexcept {
        shz_xmtrx_init_rotation_xyz(static_cast<float>(x), static_cast<float>(y), static_cast<float>(z));
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_zyx().
    template<typename Z, typename Y, typename X, typename = std::enable_if_t<is_radians_v<Z, Y, X>>>
    SHZ_FORCE_INLINE static void init_rotation_zyx(Z z, Y y, X x) noexcept {
        shz_xmtrx_init_rotation_zyx(static_cast<float>(z), static_cast<float>(y), static_cast<float>(x));
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_zxy().
    template<typename Z, typename X, typename Y, typename = std::enable_if_t<is_radians_v<Z, X, Y>>>
    SHZ_FORCE_INLINE static void init_rotation_zxy(Z z, X x, Y y) noexcept {
        shz_xmtrx_init_rotation_zxy(static_cast<float>(z), static_cast<float>(x), static_cast<float>(y));
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_yxz().
    template<typename Y, typename X, typename Z, typename = std::enable_if_t<is_radians_v<Y, X, Z>>>
    SHZ_FORCE_INLINE static void init_rotation_yxz(Y y, X x, Z z) noexcept {
        shz_xmtrx_init_rotation_yxz(static_cast<float>(y), static_cast<float>(x), static_cast<float>(z));
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_yzx().
    template<typename Y, typename Z, typename X, typename = std::enable_if_t<is_radians_v<Y, Z, X>>>
    SHZ_FORCE_INLINE static void init_rotation_yzx(Y y, Z z, X x) noexcept {
        shz_xmtrx_init_rotation_yzx(static_cast<float>(y), static_cast<float>(z), static_cast<float>(x));
    }

    //! C++ wrapper around shz_xmtrx_init_rotation().
    SHZ_FORCE_INLINE static void init_rotation(float angle, float x, float y, float z) noexcept {
        shz_xmtrx_init_rotation(angle, x, y, z);
    }

    //! C++ wrapper around shz_xmtrx_init_rotation().
    SHZ_FORCE_INLINE static void init_rotation(float angle, const vec3& axis) noexcept {
        init_rotation(angle, axis.x, axis.y, axis.z);
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_dir(). The axis must be prenormalized!
    SHZ_FORCE_INLINE static void init_rotation_dir(float angle, const vec3& dir) noexcept {
        shz_xmtrx_init_rotation_dir(angle, dir.x, dir.y, dir.z);
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_x_yz().
    SHZ_FORCE_INLINE static void init_rotation_x_yz(float y, float z) noexcept {
        shz_xmtrx_init_rotation_x_yz(y, z);
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_y_xz().
    SHZ_FORCE_INLINE static void init_rotation_y_xz(float x, float z) noexcept {
        shz_xmtrx_init_rotation_y_xz(x, z);
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_z_xy().
    SHZ_FORCE_INLINE static void init_rotation_z_xy(float x, float y) noexcept {
        shz_xmtrx_init_rotation_z_xy(x, y);
    }

    //! C++ wrapper around shz_xmtrx_init_billboard_x().
    SHZ_FORCE_INLINE static void init_billboard_x(const vec3& pos, const vec3& eye) noexcept {
        shz_xmtrx_init_billboard_x(pos, eye);
    }

    //! C++ wrapper around shz_xmtrx_init_billboard_y().
    SHZ_FORCE_INLINE static void init_billboard_y(const vec3& pos, const vec3& eye) noexcept {
        shz_xmtrx_init_billboard_y(pos, eye);
    }

    //! C++ wrapper around shz_xmtrx_init_billboard_z().
    SHZ_FORCE_INLINE static void init_billboard_z(const vec3& pos, const vec3& eye) noexcept {
        shz_xmtrx_init_billboard_z(pos, eye);
    }

    //! C++ wrapper around shz_xmtrx_init_diagonal().
    SHZ_FORCE_INLINE static void init_diagonal(float x, float y, float z, float w) noexcept {
        shz_xmtrx_init_diagonal(x, y, z, w);
    }

    //! C++ wrapper around shz_xmtrx_init_diagonal().
    SHZ_FORCE_INLINE static void init_diagonal(const vec4& v) noexcept {
        init_diagonal(v.x, v.y, v.z, v.w);
    }

    //! C++ wrapper around shz_xmtrx_init_upper_triangular().
    SHZ_FORCE_INLINE static void init_upper_triangular(float col1, const vec2& col2, const vec3& col3, const vec4& col4) noexcept {
        shz_xmtrx_init_upper_triangular(col1, col2, col3, col4);
    }

    //! C++ wrapper around shz_xmtrx_init_lower_triangular().
    SHZ_FORCE_INLINE static void init_lower_triangular(const vec4& col1, const vec3& col2, const vec2& col3, float col4) noexcept {
        shz_xmtrx_init_lower_triangular(col1, col2, col3, col4);
    }

    //! C++ wrapper around shz_xmtrx_init_symmetric_skew().
    SHZ_FORCE_INLINE static void init_symmetric_skew(float x, float y, float z) noexcept {
        shz_xmtrx_init_symmetric_skew(x, y, z);
    }

    //! C++ wrapper around shz_xmtrx_init_outer_product().
    SHZ_FORCE_INLINE static void init_outer_product(const vec4& a, const vec4& b) noexcept {
        shz_xmtrx_init_outer_product(a, b);
    }

    //! C++ wrapper around shz_xmtrx_init_screen().
    SHZ_FORCE_INLINE static void init_screen(float width, float height) noexcept {
        shz_xmtrx_init_screen(width, height);
    }

    //! C++ wrapper around shz_xmtrx_init_lookat().
    SHZ_FORCE_INLINE static void init_lookat(const vec3& eye, const vec3& center, const vec3& up) noexcept {
        shz_xmtrx_init_lookat(eye, center, up);
    }

    //! C++ wrapper around shz_xmtrx_init_ortho().
    SHZ_FORCE_INLINE static void init_ortho(float left, float right, float bottom, float top, float znear, float zfar) noexcept {
        shz_xmtrx_init_ortho(left, right, bottom, top, znear, zfar);
    }

    //! C++ wrapper around shz_xmtrx_init_frustum().
    SHZ_FORCE_INLINE static void init_frustum(float left, float right, float bottom, float top, float znear, float zfar) noexcept {
        shz_xmtrx_init_frustum(left, right, bottom, top, znear, zfar);
    }

    //! C++ wrapper around shz_xmtrx_init_perspective().
    SHZ_FORCE_INLINE static void init_perspective(float fov, float aspect, float znear) noexcept {
        shz_xmtrx_init_perspective(fov, aspect, znear);
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_quat().
    SHZ_FORCE_INLINE static void init_rotation_quat(const quat& q) noexcept {
        shz_xmtrx_init_rotation_quat(q);
    }

    //! C++ wrapper around shz_xmtrx_init_permutation_wxyz().
    SHZ_FORCE_INLINE static void init_permutation_wxyz() noexcept {
        shz_xmtrx_init_permutation_wxyz();
    }

    //! C++ wrapper around shz_xmtrx_init_permutation_yzwx().
    SHZ_FORCE_INLINE static void init_permutation_yzwx() noexcept {
        shz_xmtrx_init_permutation_yzwx();
    }

    //! C++ wrapper around shz_xmtrx_init_permutation_wzyx().
    SHZ_FORCE_INLINE static void init_permutation_wzyx() noexcept {
        shz_xmtrx_init_permutation_wzyx();
    }

//! @}

/*! \name  Apply Operation
    \brief Updates only relevant values of XMTRX based on the given transform.
    @{
*/

    //! C++ wrapper around shz_xmtrx_apply_4x4().
    SHZ_FORCE_INLINE static void apply(const shz_mat4x4_t& mat4) noexcept {
        shz_xmtrx_apply_4x4(&mat4);
    }

    //! C++ wrapper around shz_xmtrx_apply_unaligned_4x4().
    SHZ_FORCE_INLINE static void apply(const float cArray[16]) noexcept {
        shz_xmtrx_apply_unaligned_4x4(cArray);
    }

    //! C++ wrapper around shz_xmtrx_apply_unaligned_4x4().
    SHZ_FORCE_INLINE static void apply(const std::array<float, 16>& array) noexcept {
        shz_xmtrx_apply_unaligned_4x4(array.data());
    }

    //! C++ wrapper around shz_xmtrx_apply_3x4().
    SHZ_FORCE_INLINE static void apply(const shz_mat3x4_t& mat) noexcept {
        shz_xmtrx_apply_3x4(&mat);
    }

    //! C++ wrapper around shz_xmtrx_apply_transpose_4x4().
    SHZ_FORCE_INLINE static void apply_transpose(const shz_mat4x4_t& mat4) noexcept {
        shz_xmtrx_apply_transpose_4x4(&mat4);
    }

    //! C++ wrapper around shz_xmtrx_apply_transpose_unaligned_4x4().
    SHZ_FORCE_INLINE static void apply_transpose(const float cArray[16]) noexcept {
        shz_xmtrx_apply_transpose_unaligned_4x4(cArray);
    }

    //! C++ wrapper around shz_xmtrx_apply_transpose_unaligned_4x4().
    SHZ_FORCE_INLINE static void apply_transpose(const std::array<float, 16>& array) noexcept {
        shz_xmtrx_apply_transpose_unaligned_4x4(array.data());
    }

    //! C++ wrapper around shz_xmtrx_apply_transpose_3x4().
    SHZ_FORCE_INLINE static void apply_transpose(const shz_mat3x4_t& mat) noexcept {
        shz_xmtrx_apply_transpose_3x4(&mat);
    }

    //! C++ wrapper around shz_xmtrx_apply_reverse_4x4().
    SHZ_FORCE_INLINE static void apply_reverse(const shz_mat4x4_t& mat4) noexcept {
        shz_xmtrx_apply_reverse_4x4(&mat4);
    }

    //! C++ wrapper around shz_xmtrx_apply_reverse_unaligned_4x4().
    SHZ_FORCE_INLINE static void apply_reverse(const float cArray[16]) noexcept {
        shz_xmtrx_apply_reverse_unaligned_4x4(cArray);
    }

    //! C++ wrapper around shz_xmtrx_apply_reverse_unaligned_4x4().
    SHZ_FORCE_INLINE static void apply_reverse(const std::array<float, 16>& array) noexcept {
        shz_xmtrx_apply_reverse_unaligned_4x4(array.data());
    }

    //! C++ wrapper around shz_xmtrx_apply_reverse_3x4().
    SHZ_FORCE_INLINE static void apply_reverse(const shz_mat3x4_t& mat) noexcept {
        shz_xmtrx_apply_reverse_3x4(&mat);
    }

    //! C++ wrapper around shz_xmtrx_apply_reverse_transpose_4x4().
    SHZ_FORCE_INLINE static void apply_reverse_transpose(const shz_mat4x4_t& mat4) noexcept {
        shz_xmtrx_apply_reverse_transpose_4x4(&mat4);
    }

    //! C++ wrapper around shz_xmtrx_apply_reverse_transpose_unaligned_4x4().
    SHZ_FORCE_INLINE static void apply_reverse_transpose(const float cArray[16]) noexcept {
        shz_xmtrx_apply_reverse_transpose_unaligned_4x4(cArray);
    }

    //! C++ wrapper around shz_xmtrx_apply_reverse_transpose_unaligned_4x4().
    SHZ_FORCE_INLINE static void apply_reverse_transpose(const std::array<float, 16>& array) noexcept {
        shz_xmtrx_apply_reverse_transpose_unaligned_4x4(array.data());
    }

    //! C++ wrapper around shz_xmtrx_apply_reverse_transpose_3x4().
    SHZ_FORCE_INLINE static void apply_reverse_transpose(const shz_mat3x4_t& mat) noexcept {
        shz_xmtrx_apply_reverse_transpose_3x4(&mat);
    }

    //! C++ wrapper around shz_xmtrx_add_translation().
    SHZ_FORCE_INLINE static void add_translation(float x, float y, float z) noexcept {
        shz_xmtrx_add_translation(x, y, z);
    }

    //! C++ wrapper around shz_xmtrx_add_translation().
    SHZ_FORCE_INLINE static void add_translation(const vec3& v) noexcept {
        add_translation(v.x, v.y, v.z);
    }

    //! C++ wrapper around shz_xmtrx_scale_3x3().
    SHZ_FORCE_INLINE static void scale_3x3(float x, float y, float z) noexcept {
        shz_xmtrx_scale_3x3(x, y, z);
    }

    //! C++ wrapper around shz_xmtrx_scale_3x3().
    SHZ_FORCE_INLINE static void scale_3x3(const vec3& v) noexcept {
        scale_3x3(v.x, v.y, v.z);
    }

    //! C++ wrapper around shz_xmtrx_rotate_quat().
    SHZ_FORCE_INLINE static void rotate_quat(const quat& q) noexcept {
        shz_xmtrx_rotate_quat(q);
    }

    //! C++ wrapper around shz_xmtrx_lookat().
    SHZ_FORCE_INLINE static void lookat(const vec3& eye, const vec3& center, const vec3& up) noexcept {
        shz_xmtrx_lookat(eye, center, up);
    }

    //! C++ wrapper around shz_xmtrx_ortho().
    SHZ_FORCE_INLINE static void ortho(float left, float right, float bottom, float top, float znear, float zfar) noexcept {
        shz_xmtrx_ortho(left, right, bottom, top, znear, zfar);
    }

    //! C++ wrapper around shz_xmtrx_frustum().
    SHZ_FORCE_INLINE static void frustum(float left, float right, float bottom, float top, float znear, float zfar) noexcept {
        shz_xmtrx_frustum(left, right, bottom, top, znear, zfar);
    }

    //! C++ wrapper around shz_xmtrx_perspective().
    SHZ_FORCE_INLINE static void perspective(float fov, float aspect, float znear) noexcept {
        shz_xmtrx_perspective(fov, aspect, znear);
    }

    //! C++ wrapper around shz_xmtrx_skew_symmetric().
    SHZ_FORCE_INLINE static void skew_symmetric(float x, float y, float z) noexcept {
        shz_xmtrx_skew_symmetric(x, y, z);
    }

    //! C++ wrapper around shz_xmtrx_screen().
    SHZ_FORCE_INLINE static void screen(float width, float height) noexcept {
        shz_xmtrx_screen(width, height);
    }

    //! C++ wrapper around shz_xmtrx_permute_wxyz().
    SHZ_FORCE_INLINE static void permute_wxyz() noexcept {
        shz_xmtrx_permute_wxyz();
    }

    //! C++ wrapper around shz_xmtrx_permute_yzwx().
    SHZ_FORCE_INLINE static void permute_yzwx() noexcept {
        shz_xmtrx_permute_yzwx();
    }

    //! C++ wrapper around shz_xmtrx_permute_wzyx().
    SHZ_FORCE_INLINE static void permute_wzyx() noexcept {
        shz_xmtrx_permute_wzyx();
    }

    //! C++ wrapper around shz_xmtrx_apply_self().
    SHZ_FORCE_INLINE static void apply_self() noexcept {
        shz_xmtrx_apply_self();
    }

//! @}

/*! \name  OpenGL Operations
    \brief OpenGL-style matrix transformation operations.
    @{
*/

    //! C++ wrapper around shz_xmtrx_translate().
    SHZ_FORCE_INLINE static void translate(float x, float y, float z) noexcept {
        shz_xmtrx_translate(x, y, z);
    }

    //! C++ wrapper around shz_xmtrx_translate().
    SHZ_FORCE_INLINE static void translate(vec3 v) noexcept {
        translate(v.x, v.y, v.z);
    }

    //! C++ wrapper around shz_xmtrx_scale().
    SHZ_FORCE_INLINE static void scale(float x, float y, float z) noexcept {
        shz_xmtrx_scale(x, y, z);
    }

    //! C++ wrapper around shz_xmtrx_scale().
    SHZ_FORCE_INLINE static void scale(vec3 v) noexcept {
        scale(v.x, v.y, v.z);
    }

    //! C++ wrapper around shz_xmtrx_rotate_x().
    SHZ_FORCE_INLINE static void rotate_x(float radians) noexcept {
        shz_xmtrx_rotate_x(radians);
    }

    //! C++ wrapper around shz_xmtrx_rotate_y().
    SHZ_FORCE_INLINE static void rotate_y(float radians) noexcept {
        shz_xmtrx_rotate_y(radians);
    }

    //! C++ wrapper around shz_xmtrx_rotate_z().
    SHZ_FORCE_INLINE static void rotate_z(float radians) noexcept {
        shz_xmtrx_rotate_z(radians);
    }

    //! C++ wrapper around shz_xmtrx_rotate_x().
    template<typename T, typename = std::enable_if_t<is_radians_v<T>>>
    SHZ_FORCE_INLINE static void rotate_x(T radians) noexcept {
        shz_xmtrx_rotate_x(static_cast<float>(radians));
    }

    //! C++ wrapper around shz_xmtrx_rotate_y().
    template<typename T, typename = std::enable_if_t<is_radians_v<T>>>
    SHZ_FORCE_INLINE static void rotate_y(T radians) noexcept {
        shz_xmtrx_rotate_y(static_cast<float>(radians));
    }

    //! C++ wrapper around shz_xmtrx_rotate_z().
    template<typename T, typename = std::enable_if_t<is_radians_v<T>>>
    SHZ_FORCE_INLINE static void rotate_z(T radians) noexcept {
        shz_xmtrx_rotate_z(static_cast<float>(radians));
    }

    //! C++ wrapper around shz_xmtrx_rotate_x_u16().
    SHZ_FORCE_INLINE static void rotate_x(uint16_t radians16) noexcept {
        shz_xmtrx_rotate_x_u16(radians16);
    }

    //! C++ wrapper around shz_xmtrx_rotate_y_u16().
    SHZ_FORCE_INLINE static void rotate_y(uint16_t radians16) noexcept {
        shz_xmtrx_rotate_y_u16(radians16);
    }

    //! C++ wrapper around shz_xmtrx_rotate_z_u16().
    SHZ_FORCE_INLINE static void rotate_z(uint16_t radians16) noexcept {
        shz_xmtrx_rotate_z_u16(radians16);
    }

    //! C++ wrapper around shz_xmtrx_rotate_x_yz().
    SHZ_FORCE_INLINE static void rotate_x_yz(float y, float z) noexcept {
        shz_xmtrx_rotate_x_yz(y, z);
    }

    //! C++ wrapper around shz_xmtrx_rotate_y_xz().
    SHZ_FORCE_INLINE static void rotate_y_xz(float x, float z) noexcept {
        shz_xmtrx_rotate_y_xz(x, z);
    }

    //! C++ wrapper around shz_xmtrx_rotate_z_xy().
    SHZ_FORCE_INLINE static void rotate_z_xy(float x, float y) noexcept {
        shz_xmtrx_rotate_z_xy(x, y);
    }

    //! C++ wrapper around shz_xmtrx_billboard_x().
    SHZ_FORCE_INLINE static void billboard_x(const vec3& pos, const vec3& eye) noexcept {
        shz_xmtrx_billboard_x(pos, eye);
    }

    //! C++ wrapper around shz_xmtrx_billboard_y().
    SHZ_FORCE_INLINE static void billboard_y(const vec3& pos, const vec3& eye) noexcept {
        shz_xmtrx_billboard_y(pos, eye);
    }

    //! C++ wrapper around shz_xmtrx_billboard_z().
    SHZ_FORCE_INLINE static void billboard_z(const vec3& pos, const vec3& eye) noexcept {
        shz_xmtrx_billboard_z(pos, eye);
    }

    //! C++ wrapper around shz_xmtrx_rotate_xyz().
    SHZ_FORCE_INLINE static void rotate_xyz(float x, float y, float z) noexcept {
        shz_xmtrx_rotate_xyz(x, y, z);
    }

    //! C++ wrapper around shz_xmtrx_rotate_zyx().
    SHZ_FORCE_INLINE static void rotate_zyx(float z, float y, float x) noexcept {
        shz_xmtrx_rotate_zyx(z, y, x);
    }

    //! C++ wrapper around shz_xmtrx_rotate_zxy().
    SHZ_FORCE_INLINE static void rotate_zxy(float z, float x, float y) noexcept {
        shz_xmtrx_rotate_zxy(z, x, y);
    }

    //! C++ wrapper around shz_xmtrx_rotate_yxz().
    SHZ_FORCE_INLINE static void rotate_yxz(float y, float x, float z) noexcept {
        shz_xmtrx_rotate_yxz(y, x, z);
    }

    //! C++ wrapper around shz_xmtrx_rotate_yzx().
    SHZ_FORCE_INLINE static void rotate_yzx(float y, float z, float x) noexcept {
        shz_xmtrx_rotate_yzx(y, z, x);
    }

    //! C++ wrapper around shz_xmtrx_rotate_xyz(), taking the X, Y, and Z angles in radians as a vector.
    SHZ_FORCE_INLINE static void rotate_xyz(const vec3& angles) noexcept {
        shz_xmtrx_rotate_xyz(angles.x, angles.y, angles.z);
    }

    //! C++ wrapper around shz_xmtrx_rotate_zyx(), taking the X, Y, and Z angles in radians as a vector.
    SHZ_FORCE_INLINE static void rotate_zyx(const vec3& angles) noexcept {
        shz_xmtrx_rotate_zyx(angles.z, angles.y, angles.x);
    }

    //! C++ wrapper around shz_xmtrx_rotate_zxy(), taking the X, Y, and Z angles in radians as a vector.
    SHZ_FORCE_INLINE static void rotate_zxy(const vec3& angles) noexcept {
        shz_xmtrx_rotate_zxy(angles.z, angles.x, angles.y);
    }

    //! C++ wrapper around shz_xmtrx_rotate_yxz(), taking the X, Y, and Z angles in radians as a vector.
    SHZ_FORCE_INLINE static void rotate_yxz(const vec3& angles) noexcept {
        shz_xmtrx_rotate_yxz(angles.y, angles.x, angles.z);
    }

    //! C++ wrapper around shz_xmtrx_rotate_yzx(), taking the X, Y, and Z angles in radians as a vector.
    SHZ_FORCE_INLINE static void rotate_yzx(const vec3& angles) noexcept {
        shz_xmtrx_rotate_yzx(angles.y, angles.z, angles.x);
    }

    //! C++ wrapper around shz_xmtrx_rotate_xyz().
    template<typename X, typename Y, typename Z, typename = std::enable_if_t<is_radians_v<X, Y, Z>>>
    SHZ_FORCE_INLINE static void rotate_xyz(X x, Y y, Z z) noexcept {
        shz_xmtrx_rotate_xyz(static_cast<float>(x), static_cast<float>(y), static_cast<float>(z));
    }

    //! C++ wrapper around shz_xmtrx_rotate_zyx().
    template<typename Z, typename Y, typename X, typename = std::enable_if_t<is_radians_v<Z, Y, X>>>
    SHZ_FORCE_INLINE static void rotate_zyx(Z z, Y y, X x) noexcept {
        shz_xmtrx_rotate_zyx(static_cast<float>(z), static_cast<float>(y), static_cast<float>(x));
    }

    //! C++ wrapper around shz_xmtrx_rotate_zxy().
    template<typename Z, typename X, typename Y, typename = std::enable_if_t<is_radians_v<Z, X, Y>>>
    SHZ_FORCE_INLINE static void rotate_zxy(Z z, X x, Y y) noexcept {
        shz_xmtrx_rotate_zxy(static_cast<float>(z), static_cast<float>(x), static_cast<float>(y));
    }

    //! C++ wrapper around shz_xmtrx_rotate_yxz().
    template<typename Y, typename X, typename Z, typename = std::enable_if_t<is_radians_v<Y, X, Z>>>
    SHZ_FORCE_INLINE static void rotate_yxz(Y y, X x, Z z) noexcept {
        shz_xmtrx_rotate_yxz(static_cast<float>(y), static_cast<float>(x), static_cast<float>(z));
    }

    //! C++ wrapper around shz_xmtrx_rotate_yzx().
    template<typename Y, typename Z, typename X, typename = std::enable_if_t<is_radians_v<Y, Z, X>>>
    SHZ_FORCE_INLINE static void rotate_yzx(Y y, Z z, X x) noexcept {
        shz_xmtrx_rotate_yzx(static_cast<float>(y), static_cast<float>(z), static_cast<float>(x));
    }

    //! C++ wrapper around shz_xmtrx_rotate_xyz_u16().
    SHZ_FORCE_INLINE static void rotate_xyz(uint16_t x, uint16_t y, uint16_t z) noexcept {
        shz_xmtrx_rotate_xyz_u16(x, y, z);
    }

    //! C++ wrapper around shz_xmtrx_rotate_zyx_u16().
    SHZ_FORCE_INLINE static void rotate_zyx(uint16_t z, uint16_t y, uint16_t x) noexcept {
        shz_xmtrx_rotate_zyx_u16(z, y, x);
    }

    //! C++ wrapper around shz_xmtrx_rotate_zxy_u16().
    SHZ_FORCE_INLINE static void rotate_zxy(uint16_t z, uint16_t x, uint16_t y) noexcept {
        shz_xmtrx_rotate_zxy_u16(z, x, y);
    }

    //! C++ wrapper around shz_xmtrx_rotate_yxz_u16().
    SHZ_FORCE_INLINE static void rotate_yxz(uint16_t y, uint16_t x, uint16_t z) noexcept {
        shz_xmtrx_rotate_yxz_u16(y, x, z);
    }

    //! C++ wrapper around shz_xmtrx_rotate_yzx_u16().
    SHZ_FORCE_INLINE static void rotate_yzx(uint16_t y, uint16_t z, uint16_t x) noexcept {
        shz_xmtrx_rotate_yzx_u16(y, z, x);
    }

    //! C++ wrapper around shz_xmtrx_rotate().
    SHZ_FORCE_INLINE static void rotate(float radians, float x, float y, float z) noexcept {
        shz_xmtrx_rotate(radians, x, y, z);
    }

    //! C++ wrapper around shz_xmtrx_rotate().
    SHZ_FORCE_INLINE static void rotate(float radians, const vec3& axis) noexcept {
        rotate(radians, axis.x, axis.y, axis.z);
    }

    //! C++ wrapper around shz_xmtrx_rotate_dir(). The axis must be prenormalized!
    SHZ_FORCE_INLINE static void rotate_dir(float radians, float x, float y, float z) noexcept {
        shz_xmtrx_rotate_dir(radians, x, y, z);
    }

    //! C++ wrapper around shz_xmtrx_rotate_dir(). The axis must be prenormalized!
    SHZ_FORCE_INLINE static void rotate_dir(float radians, const vec3& dir) noexcept {
        rotate_dir(radians, dir.x, dir.y, dir.z);
    }

    //! C++ wrapper around shz_xmtrx_rotate_u16().
    SHZ_FORCE_INLINE static void rotate(uint16_t radians16, float x, float y, float z) noexcept {
        shz_xmtrx_rotate_u16(radians16, x, y, z);
    }

    //! C++ wrapper around shz_xmtrx_rotate_u16().
    SHZ_FORCE_INLINE static void rotate(uint16_t radians16, const vec3& axis) noexcept {
        rotate(radians16, axis.x, axis.y, axis.z);
    }

    //! C++ wrapper around shz_xmtrx_rotate_dir_u16(). The axis must be prenormalized!
    SHZ_FORCE_INLINE static void rotate_dir(uint16_t radians16, float x, float y, float z) noexcept {
        shz_xmtrx_rotate_dir_u16(radians16, x, y, z);
    }

    //! C++ wrapper around shz_xmtrx_rotate_dir_u16(). The axis must be prenormalized!
    SHZ_FORCE_INLINE static void rotate_dir(uint16_t radians16, const vec3& dir) noexcept {
        rotate_dir(radians16, dir.x, dir.y, dir.z);
    }

//! @}

/*! \name  Fused
    \brief Translation, rotation and scale applied to or initialized into XMTRX as one transform.
    @{
*/
    //! C++ wrapper around shz_xmtrx_trs_xyz().
    SHZ_FORCE_INLINE static void trs_xyz(const shz_vec3_t& pos, float x, float y, float z, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_trs_xyz(&pos, x, y, z, &scale);
    }

    //! C++ wrapper around shz_xmtrx_trs_zyx().
    SHZ_FORCE_INLINE static void trs_zyx(const shz_vec3_t& pos, float z, float y, float x, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_trs_zyx(&pos, z, y, x, &scale);
    }

    //! C++ wrapper around shz_xmtrx_trs_zxy().
    SHZ_FORCE_INLINE static void trs_zxy(const shz_vec3_t& pos, float z, float x, float y, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_trs_zxy(&pos, z, x, y, &scale);
    }

    //! C++ wrapper around shz_xmtrx_trs_yxz().
    SHZ_FORCE_INLINE static void trs_yxz(const shz_vec3_t& pos, float y, float x, float z, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_trs_yxz(&pos, y, x, z, &scale);
    }

    //! C++ wrapper around shz_xmtrx_trs_yzx().
    SHZ_FORCE_INLINE static void trs_yzx(const shz_vec3_t& pos, float y, float z, float x, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_trs_yzx(&pos, y, z, x, &scale);
    }

    //! C++ wrapper around shz_xmtrx_trs_xyz(), taking the X, Y and Z angles in radians as a vector.
    SHZ_FORCE_INLINE static void trs_xyz(const shz_vec3_t& pos, const vec3& angles, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_trs_xyz(&pos, angles.x, angles.y, angles.z, &scale);
    }

    //! C++ wrapper around shz_xmtrx_trs_zyx(), taking the X, Y and Z angles in radians as a vector.
    SHZ_FORCE_INLINE static void trs_zyx(const shz_vec3_t& pos, const vec3& angles, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_trs_zyx(&pos, angles.z, angles.y, angles.x, &scale);
    }

    //! C++ wrapper around shz_xmtrx_trs_zxy(), taking the X, Y and Z angles in radians as a vector.
    SHZ_FORCE_INLINE static void trs_zxy(const shz_vec3_t& pos, const vec3& angles, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_trs_zxy(&pos, angles.z, angles.x, angles.y, &scale);
    }

    //! C++ wrapper around shz_xmtrx_trs_yxz(), taking the X, Y and Z angles in radians as a vector.
    SHZ_FORCE_INLINE static void trs_yxz(const shz_vec3_t& pos, const vec3& angles, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_trs_yxz(&pos, angles.y, angles.x, angles.z, &scale);
    }

    //! C++ wrapper around shz_xmtrx_trs_yzx(), taking the X, Y and Z angles in radians as a vector.
    SHZ_FORCE_INLINE static void trs_yzx(const shz_vec3_t& pos, const vec3& angles, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_trs_yzx(&pos, angles.y, angles.z, angles.x, &scale);
    }

    //! C++ wrapper around shz_xmtrx_trs_xyz().
    template<typename X, typename Y, typename Z, typename = std::enable_if_t<is_radians_v<X, Y, Z>>>
    SHZ_FORCE_INLINE static void trs_xyz(const shz_vec3_t& pos, X x, Y y, Z z, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_trs_xyz(&pos, static_cast<float>(x), static_cast<float>(y), static_cast<float>(z), &scale);
    }

    //! C++ wrapper around shz_xmtrx_trs_zyx().
    template<typename Z, typename Y, typename X, typename = std::enable_if_t<is_radians_v<Z, Y, X>>>
    SHZ_FORCE_INLINE static void trs_zyx(const shz_vec3_t& pos, Z z, Y y, X x, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_trs_zyx(&pos, static_cast<float>(z), static_cast<float>(y), static_cast<float>(x), &scale);
    }

    //! C++ wrapper around shz_xmtrx_trs_zxy().
    template<typename Z, typename X, typename Y, typename = std::enable_if_t<is_radians_v<Z, X, Y>>>
    SHZ_FORCE_INLINE static void trs_zxy(const shz_vec3_t& pos, Z z, X x, Y y, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_trs_zxy(&pos, static_cast<float>(z), static_cast<float>(x), static_cast<float>(y), &scale);
    }

    //! C++ wrapper around shz_xmtrx_trs_yxz().
    template<typename Y, typename X, typename Z, typename = std::enable_if_t<is_radians_v<Y, X, Z>>>
    SHZ_FORCE_INLINE static void trs_yxz(const shz_vec3_t& pos, Y y, X x, Z z, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_trs_yxz(&pos, static_cast<float>(y), static_cast<float>(x), static_cast<float>(z), &scale);
    }

    //! C++ wrapper around shz_xmtrx_trs_yzx().
    template<typename Y, typename Z, typename X, typename = std::enable_if_t<is_radians_v<Y, Z, X>>>
    SHZ_FORCE_INLINE static void trs_yzx(const shz_vec3_t& pos, Y y, Z z, X x, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_trs_yzx(&pos, static_cast<float>(y), static_cast<float>(z), static_cast<float>(x), &scale);
    }

    //! C++ wrapper around shz_xmtrx_trs_xyz_u16().
    SHZ_FORCE_INLINE static void trs_xyz(const shz_vec3_t& pos, uint16_t x, uint16_t y, uint16_t z, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_trs_xyz_u16(&pos, x, y, z, &scale);
    }

    //! C++ wrapper around shz_xmtrx_trs_zyx_u16().
    SHZ_FORCE_INLINE static void trs_zyx(const shz_vec3_t& pos, uint16_t z, uint16_t y, uint16_t x, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_trs_zyx_u16(&pos, z, y, x, &scale);
    }

    //! C++ wrapper around shz_xmtrx_trs_zxy_u16().
    SHZ_FORCE_INLINE static void trs_zxy(const shz_vec3_t& pos, uint16_t z, uint16_t x, uint16_t y, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_trs_zxy_u16(&pos, z, x, y, &scale);
    }

    //! C++ wrapper around shz_xmtrx_trs_yxz_u16().
    SHZ_FORCE_INLINE static void trs_yxz(const shz_vec3_t& pos, uint16_t y, uint16_t x, uint16_t z, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_trs_yxz_u16(&pos, y, x, z, &scale);
    }

    //! C++ wrapper around shz_xmtrx_trs_yzx_u16().
    SHZ_FORCE_INLINE static void trs_yzx(const shz_vec3_t& pos, uint16_t y, uint16_t z, uint16_t x, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_trs_yzx_u16(&pos, y, z, x, &scale);
    }

    //! C++ wrapper around shz_xmtrx_trs().
    SHZ_FORCE_INLINE static void trs(const shz_vec3_t& pos, float radians, const shz_vec3_t& axis, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_trs(&pos, radians, axis, &scale);
    }

    //! C++ wrapper around shz_xmtrx_trs_dir(). The axis must be prenormalized!
    SHZ_FORCE_INLINE static void trs_dir(const shz_vec3_t& pos, float radians, const shz_vec3_t& dir, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_trs_dir(&pos, radians, dir, &scale);
    }

    //! C++ wrapper around shz_xmtrx_trs_quat().
    SHZ_FORCE_INLINE static void trs_quat(const shz_vec3_t& pos, const shz_quat_t& q, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_trs_quat(&pos, q, &scale);
    }

    //! C++ wrapper around shz_xmtrx_init_trs_xyz().
    SHZ_FORCE_INLINE static void init_trs_xyz(const shz_vec3_t& pos, float x, float y, float z, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_init_trs_xyz(&pos, x, y, z, &scale);
    }

    //! C++ wrapper around shz_xmtrx_init_trs_zyx().
    SHZ_FORCE_INLINE static void init_trs_zyx(const shz_vec3_t& pos, float z, float y, float x, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_init_trs_zyx(&pos, z, y, x, &scale);
    }

    //! C++ wrapper around shz_xmtrx_init_trs_zxy().
    SHZ_FORCE_INLINE static void init_trs_zxy(const shz_vec3_t& pos, float z, float x, float y, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_init_trs_zxy(&pos, z, x, y, &scale);
    }

    //! C++ wrapper around shz_xmtrx_init_trs_yxz().
    SHZ_FORCE_INLINE static void init_trs_yxz(const shz_vec3_t& pos, float y, float x, float z, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_init_trs_yxz(&pos, y, x, z, &scale);
    }

    //! C++ wrapper around shz_xmtrx_init_trs_yzx().
    SHZ_FORCE_INLINE static void init_trs_yzx(const shz_vec3_t& pos, float y, float z, float x, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_init_trs_yzx(&pos, y, z, x, &scale);
    }

    //! C++ wrapper around shz_xmtrx_init_trs_xyz(), taking the X, Y and Z angles in radians as a vector.
    SHZ_FORCE_INLINE static void init_trs_xyz(const shz_vec3_t& pos, const vec3& angles, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_init_trs_xyz(&pos, angles.x, angles.y, angles.z, &scale);
    }

    //! C++ wrapper around shz_xmtrx_init_trs_zyx(), taking the X, Y and Z angles in radians as a vector.
    SHZ_FORCE_INLINE static void init_trs_zyx(const shz_vec3_t& pos, const vec3& angles, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_init_trs_zyx(&pos, angles.z, angles.y, angles.x, &scale);
    }

    //! C++ wrapper around shz_xmtrx_init_trs_zxy(), taking the X, Y and Z angles in radians as a vector.
    SHZ_FORCE_INLINE static void init_trs_zxy(const shz_vec3_t& pos, const vec3& angles, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_init_trs_zxy(&pos, angles.z, angles.x, angles.y, &scale);
    }

    //! C++ wrapper around shz_xmtrx_init_trs_yxz(), taking the X, Y and Z angles in radians as a vector.
    SHZ_FORCE_INLINE static void init_trs_yxz(const shz_vec3_t& pos, const vec3& angles, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_init_trs_yxz(&pos, angles.y, angles.x, angles.z, &scale);
    }

    //! C++ wrapper around shz_xmtrx_init_trs_yzx(), taking the X, Y and Z angles in radians as a vector.
    SHZ_FORCE_INLINE static void init_trs_yzx(const shz_vec3_t& pos, const vec3& angles, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_init_trs_yzx(&pos, angles.y, angles.z, angles.x, &scale);
    }

    //! C++ wrapper around shz_xmtrx_init_trs_xyz().
    template<typename X, typename Y, typename Z, typename = std::enable_if_t<is_radians_v<X, Y, Z>>>
    SHZ_FORCE_INLINE static void init_trs_xyz(const shz_vec3_t& pos, X x, Y y, Z z, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_init_trs_xyz(&pos, static_cast<float>(x), static_cast<float>(y), static_cast<float>(z), &scale);
    }

    //! C++ wrapper around shz_xmtrx_init_trs_zyx().
    template<typename Z, typename Y, typename X, typename = std::enable_if_t<is_radians_v<Z, Y, X>>>
    SHZ_FORCE_INLINE static void init_trs_zyx(const shz_vec3_t& pos, Z z, Y y, X x, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_init_trs_zyx(&pos, static_cast<float>(z), static_cast<float>(y), static_cast<float>(x), &scale);
    }

    //! C++ wrapper around shz_xmtrx_init_trs_zxy().
    template<typename Z, typename X, typename Y, typename = std::enable_if_t<is_radians_v<Z, X, Y>>>
    SHZ_FORCE_INLINE static void init_trs_zxy(const shz_vec3_t& pos, Z z, X x, Y y, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_init_trs_zxy(&pos, static_cast<float>(z), static_cast<float>(x), static_cast<float>(y), &scale);
    }

    //! C++ wrapper around shz_xmtrx_init_trs_yxz().
    template<typename Y, typename X, typename Z, typename = std::enable_if_t<is_radians_v<Y, X, Z>>>
    SHZ_FORCE_INLINE static void init_trs_yxz(const shz_vec3_t& pos, Y y, X x, Z z, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_init_trs_yxz(&pos, static_cast<float>(y), static_cast<float>(x), static_cast<float>(z), &scale);
    }

    //! C++ wrapper around shz_xmtrx_init_trs_yzx().
    template<typename Y, typename Z, typename X, typename = std::enable_if_t<is_radians_v<Y, Z, X>>>
    SHZ_FORCE_INLINE static void init_trs_yzx(const shz_vec3_t& pos, Y y, Z z, X x, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_init_trs_yzx(&pos, static_cast<float>(y), static_cast<float>(z), static_cast<float>(x), &scale);
    }

    //! C++ wrapper around shz_xmtrx_init_trs_xyz_u16().
    SHZ_FORCE_INLINE static void init_trs_xyz(const shz_vec3_t& pos, uint16_t x, uint16_t y, uint16_t z, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_init_trs_xyz_u16(&pos, x, y, z, &scale);
    }

    //! C++ wrapper around shz_xmtrx_init_trs_zyx_u16().
    SHZ_FORCE_INLINE static void init_trs_zyx(const shz_vec3_t& pos, uint16_t z, uint16_t y, uint16_t x, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_init_trs_zyx_u16(&pos, z, y, x, &scale);
    }

    //! C++ wrapper around shz_xmtrx_init_trs_zxy_u16().
    SHZ_FORCE_INLINE static void init_trs_zxy(const shz_vec3_t& pos, uint16_t z, uint16_t x, uint16_t y, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_init_trs_zxy_u16(&pos, z, x, y, &scale);
    }

    //! C++ wrapper around shz_xmtrx_init_trs_yxz_u16().
    SHZ_FORCE_INLINE static void init_trs_yxz(const shz_vec3_t& pos, uint16_t y, uint16_t x, uint16_t z, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_init_trs_yxz_u16(&pos, y, x, z, &scale);
    }

    //! C++ wrapper around shz_xmtrx_init_trs_yzx_u16().
    SHZ_FORCE_INLINE static void init_trs_yzx(const shz_vec3_t& pos, uint16_t y, uint16_t z, uint16_t x, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_init_trs_yzx_u16(&pos, y, z, x, &scale);
    }

    //! C++ wrapper around shz_xmtrx_init_trs().
    SHZ_FORCE_INLINE static void init_trs(const shz_vec3_t& pos, float radians, const shz_vec3_t& axis, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_init_trs(&pos, radians, axis, &scale);
    }

    //! C++ wrapper around shz_xmtrx_init_trs_dir(). The axis must be prenormalized!
    SHZ_FORCE_INLINE static void init_trs_dir(const shz_vec3_t& pos, float radians, const shz_vec3_t& dir, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_init_trs_dir(&pos, radians, dir, &scale);
    }

    //! C++ wrapper around shz_xmtrx_init_trs_quat().
    SHZ_FORCE_INLINE static void init_trs_quat(const shz_vec3_t& pos, const shz_quat_t& q, const shz_vec3_t& scale) noexcept {
        shz_xmtrx_init_trs_quat(&pos, q, &scale);
    }
//! @}

/*! \name  Reverse GL Transformations
    \brief Pre-multiplication variants of OpenGL-style 4x4 matrix transforms.
    @{
*/
    //! Pre-multiplies and accumulates XMTRX onto the 3D translation matrix with the given components.
    SHZ_FORCE_INLINE static void translate_reverse(float x, float y, float z) noexcept {
        shz_xmtrx_translate_reverse(x, y, z);
    }

    //! Pre-multiplies and accumulates XMTRX onto the 3D translation matrix with the given translation vector.
    SHZ_FORCE_INLINE static void translate_reverse(const shz::vec3& pos) noexcept {
        translate_reverse(pos.x, pos.y, pos.z);
    }

    //! Pre-multiplies and accumulatse XMTRX onto the 3D scaling matrix with the given components.
    SHZ_FORCE_INLINE static void scale_reverse(float x, float y, float z) noexcept {
        shz_xmtrx_scale_reverse(x, y, z);
    }

    //! Pre-multiplies and accumulatse XMTRX onto the 3D scaling matrix with the given size vector.
    SHZ_FORCE_INLINE static void scale_reverse(const shz::vec3& size) noexcept {
        scale_reverse(size.x, size.y, size.z);
    }

//! @}

/*! \name  Compound Operations
    \brief Multiple operations combined into one pipelined transaction.
    @{
*/

    //! C++ wrapper around shz_xmtrx_load_apply_4x4().
    SHZ_FORCE_INLINE static void load_apply(const shz_mat4x4_t& mat1, const shz_mat4x4_t& mat2) noexcept {
        shz_xmtrx_load_apply_4x4(&mat1, &mat2);
    }

    //! C++ wrapper around shz_xmtrx_load_apply_unaligned_4x4().
    SHZ_FORCE_INLINE static void load_apply(const float matrix1[16], const float matrix2[16]) noexcept {
        shz_xmtrx_load_apply_unaligned_4x4(matrix1, matrix2);
    }

    //! C++ wrapper around shz_xmtrx_load_apply_3x4().
    SHZ_FORCE_INLINE static void load_apply(const shz_mat3x4_t& mat1, const shz_mat3x4_t& mat2) noexcept {
        shz_xmtrx_load_apply_3x4(&mat1, &mat2);
    }

    //! C++ wrapper around shz_xmtrx_load_add_4x4().
    SHZ_FORCE_INLINE static void load_add(const shz_mat4x4_t& mat1, const shz_mat4x4_t& mat2) noexcept {
        shz_xmtrx_load_add_4x4(&mat1, &mat2);
    }

    //! C++ wrapper around shz_xmtrx_apply_store_4x4().
    SHZ_FORCE_INLINE static void apply_store(shz_mat4x4_t* out, const shz_mat4x4_t& in) noexcept {
        shz_xmtrx_apply_store_4x4(out, &in);
    }

    //! C++ wrapper around shz_xmtrx_apply_store_unaligned_4x4().
    SHZ_FORCE_INLINE static void apply_store(float out[16], const float in[16]) noexcept {
        shz_xmtrx_apply_store_unaligned_4x4(out, in);
    }

    //! C++ wrapper around shz_xmtrx_load_apply_store_4x4().
    SHZ_FORCE_INLINE static void load_apply_store(shz_mat4x4_t* dst, const shz_mat4x4_t& mat1, const shz_mat4x4_t& mat2) noexcept {
        shz_xmtrx_load_apply_store_4x4(dst, &mat1, &mat2);
    }

    //! C++ wrapper around shz_xmtrx_load_apply_store_unaligned_4x4().
    SHZ_FORCE_INLINE static void load_apply_store(float out[16], const float matrix1[16], const float matrix2[16]) noexcept {
        shz_xmtrx_load_apply_store_unaligned_4x4(out, matrix1, matrix2);
    }

    //! C++ wrapper around shz_xmtrx_load_apply_store_3x4().
    SHZ_FORCE_INLINE static void load_apply_store(shz_mat3x4_t* dst, const shz_mat3x4_t& mat1, const shz_mat3x4_t& mat2) noexcept {
        shz_xmtrx_load_apply_store_3x4(dst, &mat1, &mat2);
    }

    //! C++ wrapper around shz_xmtrx_load_2x2().
    SHZ_FORCE_INLINE static void load(const shz_mat2x2_t& mat) noexcept {
        shz_xmtrx_load_2x2(&mat);
    }

    //! C++ wrapper around shz_xmtrx_store_2x2().
    SHZ_FORCE_INLINE static void store(shz_mat2x2_t* mat) noexcept {
        shz_xmtrx_store_2x2(mat);
    }

    //! C++ wrapper around shz_xmtrx_load_3x3().
    SHZ_FORCE_INLINE static void load(const shz_mat3x3_t& mat) noexcept {
        shz_xmtrx_load_3x3(&mat);
    }

    //! C++ wrapper around shz_xmtrx_load_transpose_3x3().
    SHZ_FORCE_INLINE static void load_transpose(const shz_mat3x3_t& mat) noexcept {
        shz_xmtrx_load_transpose_3x3(&mat);
    }

    //! C++ wrapper around shz_xmtrx_store_3x3().
    SHZ_FORCE_INLINE static void store(shz_mat3x3_t* mat) noexcept {
        shz_xmtrx_store_3x3(mat);
    }

    //! C++ wrapper around shz_xmtrx_store_transpose_3x3().
    SHZ_FORCE_INLINE static void store_transpose(shz_mat3x3_t* mat) noexcept {
        shz_xmtrx_store_transpose_3x3(mat);
    }

    //! C++ wrapper around shz_xmtrx_apply_3x3().
    SHZ_FORCE_INLINE static void apply(const shz_mat3x3_t& mat) noexcept {
        shz_xmtrx_apply_3x3(&mat);
    }

    //! C++ wrapper around shz_xmtrx_apply_transpose_3x3().
    SHZ_FORCE_INLINE static void apply_transpose(const shz_mat3x3_t& mat) noexcept {
        shz_xmtrx_apply_transpose_3x3(&mat);
    }

    //! C++ wrapper around shz_xmtrx_load_apply_store_3x3().
    SHZ_FORCE_INLINE static void load_apply_store(shz_mat3x3_t* dst, const shz_mat3x3_t& mat1, const shz_mat3x3_t& mat2) noexcept {
        shz_xmtrx_load_apply_store_3x3(dst, &mat1, &mat2);
    }

//! @}

/*! \name  Hamilton Products
    \brief Hamilton products against a quaternion held within XMTRX.
    @{
*/

    //! C++ wrapper around shz_xmtrx_load_quat().
    SHZ_FORCE_INLINE static void load(const shz_quat_t& q) noexcept {
        shz_xmtrx_load_quat(&q);
    }

    //! C++ wrapper around shz_xmtrx_transform_quat().
    SHZ_FORCE_INLINE static quat transform(const shz_quat_t& p) noexcept {
        return shz_xmtrx_transform_quat(p);
    }

    //! C++ wrapper around shz_xmtrx_load_apply_store_quat().
    SHZ_FORCE_INLINE static void load_apply_store(shz_quat_t* o, const shz_quat_t& q, const shz_quat_t& p) noexcept {
        shz_xmtrx_load_apply_store_quat(o, &q, &p);
    }

//! @}

/*! \name  Transformations
    \brief Transforming vectors and points against XMTRX.
    @{
*/

    //! C++ wrapper around shz_xmtrx_transform_vec4().
    SHZ_FORCE_INLINE static vec4 transform(const vec4& in) noexcept {
        return shz_xmtrx_transform_vec4(in);
    }

    //! C++ wrapper around shz_xmtrx_transform_vec3().
    SHZ_FORCE_INLINE static vec3 transform(const vec3& in) noexcept {
        return shz_xmtrx_transform_vec3(in);
    }

    //! C++ wrapper around shz_xmtrx_transform_vec2().
    SHZ_FORCE_INLINE static vec2 transform(const vec2& in) noexcept {
        return shz_xmtrx_transform_vec2(in);
    }

    //! C++ wrapper around shz_xmtrx_transform_vec4_transpose().
    SHZ_FORCE_INLINE static vec4 transform_transpose(const vec4& in) noexcept {
        return shz_xmtrx_transform_vec4_transpose(in);
    }

    //! C++ wrapper around shz_xmtrx_transform_vec3_transpose().
    SHZ_FORCE_INLINE static vec3 transform_transpose(const vec3& in) noexcept {
        return shz_xmtrx_transform_vec3_transpose(in);
    }

    //! C++ wrapper around shz_xmtrx_transform_point3().
    SHZ_FORCE_INLINE static vec3 transform_point(const vec3& pt) noexcept {
        return shz_xmtrx_transform_point3(pt);
    }

    //! C++ wrapper around shz_xmtrx_transform_point2().
    SHZ_FORCE_INLINE static vec2 transform_point(const vec2& pt) noexcept {
        return shz_xmtrx_transform_point2(pt);
    }

    //! C++ equivalent of shz_xmtrx_transform_points3(), for arrays of shz::vec3.
    SHZ_FORCE_INLINE static void transform_points(vec3* dst, const vec3* src, size_t count) noexcept {
        static_assert(std::is_standard_layout_v<vec3> && sizeof(vec3) == sizeof(shz_vec3_t) && alignof(vec3) == alignof(shz_vec3_t),
                      "An array of shz::vec3 must be laid out like one of shz_vec3_t!");
#if SHZ_BACKEND == SHZ_SH4
        shz_xmtrx_transform_points3(dst, src, count);
#else
        // An array of vec3 can't be indexed through a shz_vec3_t pointer in C++, so this can't call the C routine.
        const shz_mat4x4_t* xmtrx_state_ = shz_xmtrx_state_();

        for(size_t i = 0; i < count; ++i)
            dst[i] = vec3(shz_mat4x4_transform_point3(xmtrx_state_, src[i]));
#endif
    }

    //! C++ wrapper around shz_xmtrx_transform_point3_transpose().
    SHZ_FORCE_INLINE static vec3 transform_point_transpose(const vec3& pt) noexcept {
        return shz_xmtrx_transform_point3_transpose(pt);
    }

    //! C++ wrapper around shz_xmtrx_transform_point2_transpose().
    SHZ_FORCE_INLINE static vec2 transform_point_transpose(const vec2& pt) noexcept {
        return shz_xmtrx_transform_point2_transpose(pt);
    }

//! @}

/*! \name  Setters
    \brief Sets the values of related XMTRX components.
    @{
*/

    //! C++ wrapper around shz_xmtrx_set_translation().
    SHZ_FORCE_INLINE static void set_translation(float x, float y, float z) noexcept {
        shz_xmtrx_set_translation(x, y, z);
    }

    //! C++ wrapper around shz_xmtrx_set_translation().
    SHZ_FORCE_INLINE static void set_translation(const vec3& v) noexcept {
        set_translation(v.x, v.y, v.z);
    }

    //! Sets only the inner 3x3 submatrix to be a 3D scale matrix with the given components.
    SHZ_FORCE_INLINE static void set_scale(float x, float y, float z) noexcept {
        shz_xmtrx_set_scale(x, y, z);
    }

    //! Sets only the inner 3x3 submatrix to be a 3D scale matrix with the given scale vector.
    SHZ_FORCE_INLINE static void set_scale(const shz::vec3& size) noexcept {
        set_scale(size.x, size.y, size.z);
    }

//! @}

/*! \name  Getters
    \brief Gets the values of related XMTRX components.
    @{
*/

    //! C++ wrapper around shz_xmtrx_set_translation().
    SHZ_FORCE_INLINE static vec3 get_translation() noexcept {
        return shz_xmtrx_get_translation();
    }

    /*! Returns the scaling components from the inner 3x3 matrix of XMTRX, as a 3D vector.

        \warning This routine assumes XMTRX is a standard TRS-style transform matrix,
                 without shearing or reflection.
    */
    SHZ_FORCE_INLINE static vec3 get_scale() noexcept {
        return shz_xmtrx_get_scale();
    }

//! @}

/*! \name  Miscellaneous
    \brief Random operations and conversions on XMTRX.
    @{
*/

    //! C++ wrapper around shz_xmtrx_add_4x4().
    SHZ_FORCE_INLINE static void add(const shz_mat4x4_t& mat) noexcept {
        shz_xmtrx_add_4x4(&mat);
    }

    //! C++ wrapper around shz_xmtrx_sub_4x4().
    SHZ_FORCE_INLINE static void sub(const shz_mat4x4_t& mat) noexcept {
        shz_xmtrx_sub_4x4(&mat);
    }

    //! C++ wrapper around shz_xmtrx_transpose().
    SHZ_FORCE_INLINE static void transpose() noexcept {
        shz_xmtrx_transpose();
    }

    //! C++ wrapper around shz_xmtrx_negate().
    SHZ_FORCE_INLINE static void negate() noexcept {
        shz_xmtrx_negate();
    }

    //! C++ wrapper around shz_xmtrx_abs().
    SHZ_FORCE_INLINE static void abs() noexcept {
        shz_xmtrx_abs();
    }

    //! C++ wrapper around shz_xmtrx_get_rotation_quat().
    SHZ_FORCE_INLINE static quat get_rotation_quat() noexcept {
        return shz_xmtrx_get_rotation_quat();
    }

    //! Returns both the angle and axis of rotation through the pointer arguments.
    SHZ_FORCE_INLINE static void get_rotation(float* radians, shz_vec3_t* axis) noexcept {
        shz_xmtrx_get_rotation(radians, axis);
    }

    //! Returns both the angle and axis of rotation as a std::pair.
    SHZ_FORCE_INLINE static auto get_rotation() noexcept -> std::pair<float, vec3> {
        std::pair<float, vec3> aa;
        shz_xmtrx_get_rotation(&std::get<0>(aa), &std::get<1>(aa));
        return aa;
    }

    //! C++ wrapper for shz_xmtrx_get_rotation_xyz().
    SHZ_FORCE_INLINE static vec3 get_rotation_xyz() noexcept {
        return shz_xmtrx_get_rotation_xyz();
    }

    //! C++ wrapper for shz_xmtrx_get_rotation_zyx().
    SHZ_FORCE_INLINE static vec3 get_rotation_zyx() noexcept {
        return shz_xmtrx_get_rotation_zyx();
    }

    //! C++ wrapper for shz_xmtrx_get_rotation_zxy().
    SHZ_FORCE_INLINE static vec3 get_rotation_zxy() noexcept {
        return shz_xmtrx_get_rotation_zxy();
    }

    //! C++ wrapper for shz_xmtrx_get_rotation_yxz().
    SHZ_FORCE_INLINE static vec3 get_rotation_yxz() noexcept {
        return shz_xmtrx_get_rotation_yxz();
    }

    //! C++ wrapper for shz_xmtrx_get_rotation_yzx().
    SHZ_FORCE_INLINE static vec3 get_rotation_yzx() noexcept {
        return shz_xmtrx_get_rotation_yzx();
    }

    //! C++ wrapper around shz_xmtrx_determinant().
    SHZ_FORCE_INLINE static float determinant() noexcept {
        return shz_xmtrx_determinant();
    }

    //! C++ wrapper around shz_xmtrx_invert().
    SHZ_FORCE_INLINE static void invert() noexcept {
        shz_xmtrx_invert();
    }

    //! C++ wrapper around shz_xmtrx_invert_rigid().
    SHZ_FORCE_INLINE static void invert_rigid() noexcept {
        shz_xmtrx_invert_rigid();
    }

    //! C++ wrapper around shz_xmtrx_trace_2x2(), shz_xmtrx_trace_3x3(), and shz_xmtrx_trace_4x4().
    template<size_t M, size_t N=M>
    SHZ_FORCE_INLINE static float trace() noexcept {
        static_assert(M == N && M >= 2 && M <= 4, "Invalid dimensions provided for XMTRX trace!");

        if constexpr(M == 4)
            return shz_xmtrx_trace_4x4();
        else if constexpr(M == 3)
            return shz_xmtrx_trace_3x3();
        else
            return shz_xmtrx_trace_2x2();
    }

    /*! Adds and accumulates a scaled 4x4 matrix onto XMTRX.

        Each component of \p joint_matrix will be multiplied by \p weight, with the result
        being added to the existing value of that component of XMTRX.

        This is useful for accumulating weighted joint matrices onto an initially
        zeroed-out XMTRX. This allows for in-place construction of a skin matrix, which can
        then be directly used to transform the vertices of a mesh against for animation.

        \sa shz::xmtrx::init_zero()
    */
    SHZ_FORCE_INLINE static void blend(const shz_mat4x4_t& matrix, float weight) noexcept {
        shz_xmtrx_blend_4x4(&matrix, weight);
    }

    /*! Adds and accumulates a scaled 3x4 matrix onto XMTRX.

        Each component of \p joint_matrix will be multiplied by \p weight, with the result
        being added to the existing value of that component of XMTRX.

        This is useful for accumulating weighted joint matrices onto an initially
        zeroed-out XMTRX. This allows for in-place construction of a skin matrix, which can
        then be directly used to transform the vertices of a mesh against for animation.

        \sa shz::xmtrx::init_zero()
    */
    SHZ_FORCE_INLINE static void blend(const shz_mat3x4_t& matrix, float weight) noexcept {
        shz_xmtrx_blend_3x4(&matrix, weight);
    }

    /*! Adds and accumulates a scaled 4x3 matrix onto the first three columns of XMTRX.

        Each component of \p matrix will be multiplied by \p weight, with the result
        being added to the existing value of that component of XMTRX. The fourth
        column of XMTRX is left unmodified.

        \sa shz::xmtrx::init_zero()
    */
    SHZ_FORCE_INLINE static void blend(const shz_mat4x3_t& matrix, float weight) noexcept {
        shz_xmtrx_blend_4x3(&matrix, weight);
    }

//! @}

    /*! \name  Deprecated
        \brief Deprecated routines, kept only for backwards compatibility.
        @{
    */

    //! C++ wrapper around shz_xmtrx_init_identity_safe().
    SHZ_DEPRECATED("Operation is always safe now. Use default version.")
    SHZ_FORCE_INLINE static void init_identity_safe() noexcept {
        shz_xmtrx_init_identity();
    }

    //! Deprecated C++ wrapper around shz_xmtrx_apply_translation(). Renamed to add_translation().
    SHZ_DEPRECATED("Renamed to shz::xmtrx::add_translation().")
    SHZ_FORCE_INLINE static void apply_translation(float x, float y, float z) noexcept {
        add_translation(x, y, z);
    }

    //! Deprecated C++ wrapper around shz_xmtrx_apply_translation(). Renamed to add_translation().
    SHZ_DEPRECATED("Renamed to shz::xmtrx::add_translation().")
    SHZ_FORCE_INLINE static void apply_translation(const vec3& v) noexcept {
        add_translation(v.x, v.y, v.z);
    }

    //! Deprecated C++ wrapper around shz_xmtrx_apply_scale(). Renamed to scale_3x3().
    SHZ_DEPRECATED("Renamed to shz::xmtrx::scale_3x3().")
    SHZ_FORCE_INLINE static void apply_scale(float x, float y, float z) noexcept {
        scale_3x3(x, y, z);
    }

    //! Deprecated C++ wrapper around shz_xmtrx_apply_scale(). Renamed to scale_3x3().
    SHZ_DEPRECATED("Renamed to shz::xmtrx::scale_3x3().")
    SHZ_FORCE_INLINE static void apply_scale(const vec3& v) noexcept {
        scale_3x3(v.x, v.y, v.z);
    }

    //! Deprecated C++ wrapper around shz_xmtrx_apply_rotation_x(). Renamed to rotate_x().
    SHZ_DEPRECATED("Renamed to shz::xmtrx::rotate_x().")
    SHZ_FORCE_INLINE static void apply_rotation_x(float x) noexcept {
        rotate_x(x);
    }

    //! Deprecated C++ wrapper around shz_xmtrx_apply_rotation_y(). Renamed to rotate_y().
    SHZ_DEPRECATED("Renamed to shz::xmtrx::rotate_y().")
    SHZ_FORCE_INLINE static void apply_rotation_y(float y) noexcept {
        rotate_y(y);
    }

    //! Deprecated C++ wrapper around shz_xmtrx_apply_rotation_z(). Renamed to rotate_z().
    SHZ_DEPRECATED("Renamed to shz::xmtrx::rotate_z().")
    SHZ_FORCE_INLINE static void apply_rotation_z(float z) noexcept {
        rotate_z(z);
    }

    //! C++ wrapper around shz_xmtrx_init_rotation_xyz().
    //! Deprecated C++ wrapper around shz_xmtrx_apply_rotation_xyz(). Renamed to rotate_xyz().
    SHZ_DEPRECATED("Renamed to shz::xmtrx::rotate_xyz().")
    SHZ_FORCE_INLINE static void apply_rotation_xyz(float x, float y, float z) noexcept {
        rotate_xyz(x, y, z);
    }

    //! Deprecated C++ wrapper around shz_xmtrx_apply_rotation_zyx(). Renamed to rotate_zyx().
    SHZ_DEPRECATED("Renamed to shz::xmtrx::rotate_zyx().")
    SHZ_FORCE_INLINE static void apply_rotation_zyx(float z, float y, float x) noexcept {
        rotate_zyx(z, y, x);
    }

    //! Deprecated C++ wrapper around shz_xmtrx_apply_rotation_zxy(). Renamed to rotate_zxy().
    SHZ_DEPRECATED("Renamed to shz::xmtrx::rotate_zxy().")
    SHZ_FORCE_INLINE static void apply_rotation_zxy(float z, float x, float y) noexcept {
        rotate_zxy(z, x, y);
    }

    //! Deprecated C++ wrapper around shz_xmtrx_apply_rotation_yxz(). Renamed to rotate_yxz().
    SHZ_DEPRECATED("Renamed to shz::xmtrx::rotate_yxz().")
    SHZ_FORCE_INLINE static void apply_rotation_yxz(float y, float x, float z) noexcept {
        rotate_yxz(y, x, z);
    }

    //! Deprecated C++ wrapper around shz_xmtrx_apply_rotation(). Renamed to rotate().
    SHZ_DEPRECATED("Renamed to shz::xmtrx::rotate().")
    SHZ_FORCE_INLINE static void apply_rotation(float angle, float x, float y, float z) noexcept {
        rotate(angle, x, y, z);
    }

    //! Deprecated C++ wrapper around shz_xmtrx_apply_rotation(). Renamed to rotate().
    SHZ_DEPRECATED("Renamed to shz::xmtrx::rotate().")
    SHZ_FORCE_INLINE static void apply_rotation(float angle, const vec3& axis) noexcept {
        rotate(angle, axis.x, axis.y, axis.z);
    }

    //! Deprecated C++ wrapper around shz_xmtrx_apply_rotation_quat(). Renamed to rotate_quat().
    SHZ_DEPRECATED("Renamed to shz::xmtrx::rotate_quat().")
    SHZ_FORCE_INLINE static void apply_rotation_quat(const quat& q) noexcept {
        rotate_quat(q);
    }

    //! Deprecated C++ wrapper around shz_xmtrx_apply_lookat(). Renamed to lookat().
    SHZ_DEPRECATED("Renamed to shz::xmtrx::lookat().")
    SHZ_FORCE_INLINE static void apply_lookat(const vec3& eye, const vec3& center, const vec3& up) noexcept {
        lookat(eye, center, up);
    }

    //! Deprecated C++ wrapper around shz_xmtrx_apply_ortho(). Renamed to ortho().
    SHZ_DEPRECATED("Renamed to shz::xmtrx::ortho().")
    SHZ_FORCE_INLINE static void apply_ortho(float left, float right, float bottom, float top, float znear, float zfar) noexcept {
        ortho(left, right, bottom, top, znear, zfar);
    }

    //! Deprecated C++ wrapper around shz_xmtrx_apply_frustum(). Renamed to frustum().
    SHZ_DEPRECATED("Renamed to shz::xmtrx::frustum().")
    SHZ_FORCE_INLINE static void apply_frustum(float left, float right, float bottom, float top, float znear, float zfar) noexcept {
        frustum(left, right, bottom, top, znear, zfar);
    }

    //! Deprecated C++ wrapper around shz_xmtrx_apply_perspective(). Renamed to perspective().
    SHZ_DEPRECATED("Renamed to shz::xmtrx::perspective().")
    SHZ_FORCE_INLINE static void apply_perspective(float fov, float aspect, float znear) noexcept {
        perspective(fov, aspect, znear);
    }

    //! Deprecated C++ wrapper around shz_xmtrx_apply_symmetric_skew(). Renamed to skew_symmetric().
    SHZ_DEPRECATED("Renamed to shz::xmtrx::skew_symmetric().")
    SHZ_FORCE_INLINE static void apply_symmetric_skew(float x, float y, float z) noexcept {
        skew_symmetric(x, y, z);
    }

    //! Deprecated C++ wrapper around shz_xmtrx_apply_screen(). Renamed to screen().
    SHZ_DEPRECATED("Renamed to shz::xmtrx::screen().")
    SHZ_FORCE_INLINE static void apply_screen(float width, float height) noexcept {
        screen(width, height);
    }

    //! Deprecated C++ wrapper around shz_xmtrx_apply_permutation_wxyz(). Renamed to permute_wxyz().
    SHZ_DEPRECATED("Renamed to shz::xmtrx::permute_wxyz().")
    SHZ_FORCE_INLINE static void apply_permutation_wxyz() noexcept {
        permute_wxyz();
    }

    //! Deprecated C++ wrapper around shz_xmtrx_apply_permutation_yzwx(). Renamed to permute_yzwx().
    SHZ_DEPRECATED("Renamed to shz::xmtrx::permute_yzwx().")
    SHZ_FORCE_INLINE static void apply_permutation_yzwx() noexcept {
        permute_yzwx();
    }

    //! Deprecated C++ wrapper around shz_xmtrx_apply_permutation_wzyx(). Renamed to permute_wzyx().
    SHZ_DEPRECATED("Renamed to shz::xmtrx::permute_wzyx().")
    SHZ_FORCE_INLINE static void apply_permutation_wzyx() noexcept {
        permute_wzyx();
    }

    //! Deprecated C++ wrapper around shz_xmtrx_to_quat(). Renamed to get_rotation_quat().
    SHZ_DEPRECATED("Renamed to shz::xmtrx::get_rotation_quat().")
    SHZ_FORCE_INLINE static quat to_quat() noexcept {
        return get_rotation_quat();
    }

    //! @}
};
}

#endif
