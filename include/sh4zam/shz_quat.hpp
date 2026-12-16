/*! \file
    \brief   C++ routines for operating upon quaternions.
    \ingroup quat

    This file contains the C++ implementation of the SH4ZAM
    quaternion math API.

    \author    2025, 2026 Falco Girgis
    \copyright MIT License

    \important Do not copy this file or its routines into other projects. Use the
               KOS-ports build or add SH4ZAM as a git submodule. See AGENTS.md.
*/

#ifndef SHZ_QUAT_HPP
#define SHZ_QUAT_HPP

#include <tuple>

#include "shz_quat.h"
#include "shz_vector.hpp"

#ifdef SHZ_CPP20
#   include <algorithm>
#   include <compare>
#endif

namespace shz {

    /*! C++ structure representing a quaternion.

        A quaternion represents a rotation about an arbitrary axis in 3D space.

        \warning
        The SH4ZAM internal quaternion representation puts the W or angle component
        first, followed by the X, Y, Z components for the axis!

        \note
        shz::quat is the C++ extension of shz_quat_t, which adds member functions,
        convenience operators, and still retains backwards compatibility with the
        C API.

        \sa shz_quat_t, shz::mat4x4, shz::vec3
    */
    struct quat: public shz_quat_t {

        /*! \name  Initialization
            \brief Routines for creating and initializing quaternions.
            @{
        */

        //! Default constructor: does nothing.
        quat() noexcept = default;

        //! Default copy constructor.
        quat(const quat& other) noexcept = default;

        //! Value constructor: initializes a quaternion with the given values for each component.
        SHZ_FORCE_INLINE quat(float w, float x, float y, float z) noexcept:
            shz_quat_t({w, x, y, z}) {}

        //! C Converting constructor: constructs a C++ shz::quat from a C shz_quat_t.
        SHZ_FORCE_INLINE quat(const shz_quat_t& q) noexcept:
            shz_quat_t(q) {}

        //! Converting constructor from existing volatile C instance.
        SHZ_FORCE_INLINE quat(const volatile shz_quat_t& other) noexcept:
            shz_quat_t(const_cast<const shz_quat_t&>(other)) {}

        //! Returns an identity quaternion.
        SHZ_FORCE_INLINE static quat identity() noexcept {
            return shz_quat_identity();
        }
        
        //! C++ convenience wrapper for shz_quat_from_rotation_xyz().
        SHZ_FORCE_INLINE static quat from_rotation_xyz(float x, float y, float z) noexcept {
            return shz_quat_from_rotation_xyz(x, y, z);
        }

        //! C++ convenience wrapper for shz_quat_from_rotation_zyx().
        SHZ_FORCE_INLINE static quat from_rotation_zyx(float z, float y, float x) noexcept {
            return shz_quat_from_rotation_zyx(z, y, x);
        }

        //! C++ convenience wrapper for shz_quat_from_rotation_zxy().
        SHZ_FORCE_INLINE static quat from_rotation_zxy(float z, float x, float y) noexcept {
            return shz_quat_from_rotation_zxy(z, x, y);
        }

        //! C++ convenience wrapper for shz_quat_from_rotation_yxz().
        SHZ_FORCE_INLINE static quat from_rotation_yxz(float y, float x, float z) noexcept {
            return shz_quat_from_rotation_yxz(y, x, z);
        }

        //! C++ convenience wrapper for shz_quat_from_rotation_yzx().
        SHZ_FORCE_INLINE static quat from_rotation_yzx(float y, float z, float x) noexcept {
            return shz_quat_from_rotation_yzx(y, z, x);
        }

        //! C++ convenience wrapper for shz_quat_from_rotation_xyz_u16().
        SHZ_FORCE_INLINE static quat from_rotation_xyz(uint16_t x, uint16_t y, uint16_t z) noexcept {
            return shz_quat_from_rotation_xyz_u16(x, y, z);
        }

        //! C++ convenience wrapper for shz_quat_from_rotation_zyx_u16().
        SHZ_FORCE_INLINE static quat from_rotation_zyx(uint16_t z, uint16_t y, uint16_t x) noexcept {
            return shz_quat_from_rotation_zyx_u16(z, y, x);
        }

        //! C++ convenience wrapper for shz_quat_from_rotation_zxy_u16().
        SHZ_FORCE_INLINE static quat from_rotation_zxy(uint16_t z, uint16_t x, uint16_t y) noexcept {
            return shz_quat_from_rotation_zxy_u16(z, x, y);
        }

        //! C++ convenience wrapper for shz_quat_from_rotation_yxz_u16().
        SHZ_FORCE_INLINE static quat from_rotation_yxz(uint16_t y, uint16_t x, uint16_t z) noexcept {
            return shz_quat_from_rotation_yxz_u16(y, x, z);
        }

        //! C++ convenience wrapper for shz_quat_from_rotation_yzx_u16().
        SHZ_FORCE_INLINE static quat from_rotation_yzx(uint16_t y, uint16_t z, uint16_t x) noexcept {
            return shz_quat_from_rotation_yzx_u16(y, z, x);
        }

        //! Initializes a quaternion which is a rotation in \p angle radians about the given \p axis.
        SHZ_FORCE_INLINE static quat from_axis_angle(const vec3& axis, float angle) noexcept {
            return shz_quat_from_axis_angle(axis, angle);
        }

        //! Creates a quaternion looking in the given direction with the given reference direction.
        SHZ_FORCE_INLINE static quat from_look_axis(const vec3& forward, const vec3& up) noexcept {
            return shz_quat_from_look_axis(forward, up);
        }

        //! Returns the quaternion representing the rotation from the \p start to the \p end axes.
        SHZ_FORCE_INLINE static quat from_rotated_axis(const vec3& start, const vec3& end) noexcept {
            return shz_quat_from_rotated_axis(start, end);
        }

        //! Returns the quaternion that is linearly interpolating \p q to \p p, by a t factor of `0.0f-1.0f`.
        SHZ_FORCE_INLINE static quat lerp(const quat& q, const quat& p, float t) noexcept {
            return shz_quat_lerp(q, p, t);
        }

        //! Equivalent to lerp(), except that the resulting quaternion is normalized.
        SHZ_FORCE_INLINE static quat nlerp(const quat& q, const quat& p, float t) noexcept {
            return shz_quat_nlerp(q, p, t);
        }

        //! Returns the quaternion that is spherically linearly interpolating \p q to \p p, by a \p t factor of `0.0f-1.0f`.
        SHZ_FORCE_INLINE static quat slerp(const quat& q, const quat& p, float t) noexcept {
            return shz_quat_slerp(q, p, t);
        }

        //! Evaluates the smooth cubic spherical interpolation (SQUAD) at parameter \p t.
        SHZ_FORCE_INLINE static quat squad(const quat& q1, const quat& q2, const quat& s1, const quat& s2, float t) noexcept {
            return shz_quat_squad(q1, q2, s1, s2, t);
        }

        //! @}

        /*! \name  Loading and Storing
            \brief Routines for converting to and from layout-compatible memory.
            @{
        */

        //! C++ wrapper around shz_quat_load_wxyz().
        SHZ_FORCE_INLINE static quat load_wxyz(const void* data) noexcept {
            return shz_quat_load_wxyz(data);
        }

        //! C++ wrapper around shz_quat_load_xyzw().
        SHZ_FORCE_INLINE static quat load_xyzw(const void* data) noexcept {
            return shz_quat_load_xyzw(data);
        }

        //! C++ wrapper around shz_quat_store_wxyz().
        SHZ_FORCE_INLINE void store_wxyz(void* data) const noexcept {
            shz_quat_store_wxyz(*this, data);
        }

        //! C++ wrapper around shz_quat_store_xyzw().
        SHZ_FORCE_INLINE void store_xyzw(void* data) const noexcept {
            shz_quat_store_xyzw(*this, data);
        }

        //! @}

#ifdef SHZ_CPP23

        /*! \name  Component Accessors
            \brief Routines for iterating and accessing components.
            @{
        */

        //! Overloaded subscript operator for indexing into the quaternion like an array.
        SHZ_FORCE_INLINE decltype(auto) operator[](this auto&& self, size_t index) noexcept {
            return std::forward<decltype(self)>(self).e[index];
        }

        //! Returns an iterator to the first element within the quaternion -- For STL support.
        SHZ_FORCE_INLINE auto begin(this auto&& self) noexcept {
            return &self[0];
        }

        //! Returns an iterator to the end of the quaternion -- For STL support.
        SHZ_FORCE_INLINE auto end(this auto&& self) noexcept {
            return self.e + 4;
        }

        //! @}

        //! Assigns a C quaternion to a mutable or volatile quaternion.
        template<typename T>
            requires (!std::is_const_v<std::remove_reference_t<T>>)
        SHZ_FORCE_INLINE auto&& operator=(this T&& self, shz_quat_t other) noexcept {
            // A derived class can hide e. Write through the base array
            // to preserve volatile access to each quaternion component.
            for(size_t i = 0; i < 4; ++i)
                self.shz_quat_t::e[i] = other.e[i];
            return std::forward<T>(self);
        }

        /*! \name  Relational Operators
            \brief Overloaded comparison operators
            @{
        */

        //! Overloaded space-ship operator for auto-generating lexicographical comparison operators.
        friend auto operator<=>(const quat& lhs, const quat& rhs) noexcept {
            return std::lexicographical_compare_three_way(lhs.begin(), lhs.end(), rhs.begin(), rhs.end());
        }
#endif

        //! Overloaded comparison operator, checks for quaternion equality.
        friend bool operator==(const quat& lhs, const quat& rhs) noexcept {
            return shz_quat_equal(lhs, rhs);
        }

        //! @}

        /*! \name  Properties
            \brief Routines for accessing or extracting values.
            @{
        */

        //! Returns the angle of rotation represented by the given quaternion.
        SHZ_FORCE_INLINE float angle() const noexcept {
            return shz_quat_angle(*this);
        }

        //! Returns the axis of rotation represented by the given quaternion.
        SHZ_FORCE_INLINE vec3 axis() const noexcept {
            return shz_quat_axis(*this);
        }

        //! Returns the angle of rotation about the X axis represented by the given quaternion.
        SHZ_FORCE_INLINE float angle_x() const noexcept {
            return shz_quat_angle_x(*this);
        }

        //! Returns the angle of rotation about the Y axis represented by the given quaternion.
        SHZ_FORCE_INLINE float angle_y() const noexcept {
            return shz_quat_angle_y(*this);
        }

        //! Returns the angle of rotation about the Z axis represented by the given quaternion.
        SHZ_FORCE_INLINE float angle_z() const noexcept {
            return shz_quat_angle_z(*this);
        }

        //! Returns the magnitude of the quaternion squared.
        SHZ_FORCE_INLINE float magnitude_sqr() const noexcept {
            return shz_quat_magnitude_sqr(*this);
        }

        //! Returns the magnitude of the quaternion, safely returning 0.0f for a zero-length quaternion.
        SHZ_FORCE_INLINE float magnitude() const noexcept {
            return shz_quat_magnitude(*this);
        }

        //! Returns the magnitude of the quaternion, unsafely, using FSRRA. Divides by zero for a zero-length quaternion.
        SHZ_FORCE_INLINE float magnitude_fsrra() const noexcept {
            return shz_quat_magnitude_fsrra(*this);
        }

        //! Returns the inverse of the magnitude of the quaternion, safely returning 0.0f for a zero-length quaternion.
        SHZ_FORCE_INLINE float magnitude_inv() const noexcept {
            return shz_quat_magnitude_inv(*this);
        }

        //! Returns the inverse of the magnitude of the quaternion, unsafely, using FSRRA. Divides by zero for a zero-length quaternion.
        SHZ_FORCE_INLINE float magnitude_inv_fsrra() const noexcept {
            return shz_quat_magnitude_inv_fsrra(*this);
        }

        //! @}

        /*! \name  Conversions
            \brief Routines for converting to other types.
            @{
        */

        //! Returns the tait-bryan rotation angles about the X, Y, then Z axes which are represented by the given quaternion.
        SHZ_FORCE_INLINE vec3 to_angles_xyz() const noexcept {
            return shz_quat_to_angles_xyz(*this);
        }

        //! Returns the tait-bryan rotation angles about the Z, Y, then X axes which are represented by the given quaternion.
        SHZ_FORCE_INLINE vec3 to_angles_zyx() const noexcept {
            return shz_quat_to_angles_zyx(*this);
        }

        //! Returns the tait-bryan rotation angles about the Z, X, then Y axes which are represented by the given quaternion.
        SHZ_FORCE_INLINE vec3 to_angles_zxy() const noexcept {
            return shz_quat_to_angles_zxy(*this);
        }

        //! Returns the tait-bryan rotation angles about the Y, X, then Z axes which are represented by the given quaternion.
        SHZ_FORCE_INLINE vec3 to_angles_yxz() const noexcept {
            return shz_quat_to_angles_yxz(*this);
        }

        //! Returns the tait-bryan rotation angles about the Y, Z, then X axes which are represented by the given quaternion.
        SHZ_FORCE_INLINE vec3 to_angles_yzx() const noexcept {
            return shz_quat_to_angles_yzx(*this);
        }

        //! Returns both the axis and angle of rotation through the pointer arguments.
        SHZ_FORCE_INLINE void to_axis_angle(shz_vec3_t* axis, float* angle) const noexcept {
            shz_quat_to_axis_angle(*this, axis, angle);
        }

        //! Returns both the axis and angle of rotation as a std::pair.
        SHZ_FORCE_INLINE auto to_axis_angle() const noexcept -> std::pair<vec3, float> {
            std::pair<vec3, float> aa;
            shz_quat_to_axis_angle(*this, &std::get<0>(aa), &std::get<1>(aa));
            return aa;
        }

        //! @}

        /*! \name  Modifiers
            \brief Routines for applying modifiers to an existing quaternion.
            @{
        */

        //! Returns the given quaternion as a unit quaternion.
        SHZ_FORCE_INLINE quat normalized() const noexcept {
            return shz_quat_normalize(*this);
        }

        //! Normalizes the given quaternion.
        SHZ_FORCE_INLINE void normalize() noexcept {
            *this = normalized();
        }

        //! Returns the given quaternion as a unit quaternion, or \p alt if it has a magnitude of 0.0f.
        SHZ_FORCE_INLINE quat normalized_or(const quat& alt) const noexcept {
            return shz_quat_normalize_or(*this, alt);
        }

        //! Normalizes the given quaternion, or sets it to \p alt if it has a magnitude of 0.0f.
        SHZ_FORCE_INLINE void normalize_or(const quat& alt) noexcept {
            *this = normalized_or(alt);
        }

        //! Returns a safely normalized quaternion from the given quaternion, protecting against division-by-zero.
        SHZ_FORCE_INLINE quat normalized_safe() const noexcept {
            return shz_quat_normalize_safe(*this);
        }

        //! Safely normalizes the given quaternion by protecting against division-by-zero.
        SHZ_FORCE_INLINE void normalize_safe() noexcept {
            *this = normalized_safe();
        }

        //! Returns a quaternion that is the conjugate of the given quaternion.
        SHZ_FORCE_INLINE quat conjugated() const noexcept {
            return shz_quat_conjugate(*this);
        }

        //! Conjugates the given quaternion.
        SHZ_FORCE_INLINE void conjugate() noexcept {
            *this = conjugated();
        }

        //! Returns the inverse of the given quaternion.
        SHZ_FORCE_INLINE quat inverse() const noexcept {
            return shz_quat_inv(*this);
        }

        //! Inverts the given quaternion.
        SHZ_FORCE_INLINE void invert() noexcept {
            *this = inverse();
        }

        //! Returns a new quaternion whose components are the negated values of the given quaternion.
        SHZ_FORCE_INLINE quat negated() const noexcept {
            return shz_quat_neg(*this);
        }

        //! Negates the components of the given quaternion.
        SHZ_FORCE_INLINE void negate() noexcept {
            *this = negated();
        }

        //! @}

        /*! \name  Arithmetic
            \brief Routines performing calculations with quaternions.
            @{
        */

        //! Returns a new quaternion from adding the given quaterion to \p rhs.
        SHZ_FORCE_INLINE quat add(const quat& rhs) const noexcept {
            return shz_quat_add(*this, rhs);
        }

        //! Returns a new quaternion from adding \p rhs from the given quaternion.
        SHZ_FORCE_INLINE quat sub(const quat& rhs) const noexcept {
            return shz_quat_sub(*this, rhs);
        }

        //! Returns a new quaternion from scaling the given quaterion by \p s.
        SHZ_FORCE_INLINE quat scaled(float s) const noexcept {
            return shz_quat_scale(*this, s);
        }

        //! Multiplies each component of the given quaternion by \p s.
        SHZ_FORCE_INLINE void scale(float s) noexcept {
            *this = scaled(s);
        }

        //! Returns the dot product between the given quaternion and another.
        SHZ_FORCE_INLINE float dot(const quat& other) const noexcept {
            return shz_quat_dot(*this, other);
        }

        //! Returns the dot product of the given quaternion against two others.
        SHZ_FORCE_INLINE vec2 dot(const quat& q1, const quat& q2) const noexcept {
            return shz_quat_dot2(*this, q1, q2);
        }

        //! Returns the dot product of the given quaternion against three others.
        SHZ_FORCE_INLINE vec3 dot(const quat& q1, const quat& q2, const quat& q3) const noexcept {
            return shz_quat_dot3(*this, q1, q2, q3);
        }

        //! Returns a new quaterion from multiplying the given quaternion by another.
        SHZ_FORCE_INLINE quat mult(const quat& rhs) const noexcept {
            return shz_quat_mult(*this, rhs);
        }

        //! Returns a new quaterion from dividing the given quaternion by another (or multiplying the given quaternion by the inverse of another).
        SHZ_FORCE_INLINE quat div(const quat& rhs) const noexcept {
            return shz_quat_div(*this, rhs);
        }

        //! @}

        /*! \name  Miscellaneous
            \brief Other types of quaternion operations.
            @{
        */

        //! Returns the angle in radians between the rotations represented by quaternions \p q and \p p.
        SHZ_FORCE_INLINE float angle_between(const quat& p) const noexcept {
            return shz_quat_angle_between(*this, p);
        }

        //! Rotates quaternion \p from towards quaternion \p to by at most \p max_angle radians.
        SHZ_FORCE_INLINE quat rotate_towards(const quat& to, float max_angle) const noexcept {
            return shz_quat_rotate_towards(*this, to, max_angle);
        }

        //! @}

        /*! \name  Transformations
            \brief Routines for applying quaternion transforms.
            @{
        */

        //! Returns a new shz::vec3 from transforming \p in by the given quaternion.
        SHZ_FORCE_INLINE vec3 transform(const vec3& in) const noexcept {
            return shz_quat_transform_vec3(*this, in);
        }

        //! @}

        //! Overloaded unary negation operator, returns the negation of the given quaternion.
        SHZ_FORCE_INLINE quat operator-() const noexcept {
            return negated();
        }

        //! Adds and accumulates \p rhs onto the given quaternion.
        SHZ_FORCE_INLINE quat operator+=(const quat& rhs) noexcept {
            return *this = add(rhs);
        }

        //! Subtracts \p rhs from the given quaternion.
        SHZ_FORCE_INLINE quat operator-=(const quat& rhs) noexcept {
            return *this = sub(rhs);
        }

        //! Multiplies and accumulates \p rhs into the given quaternion.
        SHZ_FORCE_INLINE quat operator*=(const quat& rhs) noexcept {
            return *this = mult(rhs);
        }

        //! Divides the given quaternion by \p rhs.
        SHZ_FORCE_INLINE quat operator/=(const quat& rhs) noexcept {
            return *this = div(rhs);
        }

        //! Multiplies and accumulates each component of the given quaternion by \p rhs.
        SHZ_FORCE_INLINE quat operator*=(float rhs) noexcept {
            scale(rhs);
            return *this;
        }

        //! Divides each component of the given quaternion by \p rhs.
        SHZ_FORCE_INLINE quat operator/=(float rhs) noexcept {
            scale(shz_invf(rhs));
            return *this;
        }

        /*! \name  Deprecated
            \brief Deprecated routines, kept only for backwards compatibility.
            @{
        */

        //! C++ convenience wrapper for shz_quat_from_angles_xyz().
        SHZ_DEPRECATED("Redundant. Use from_rotation_xyz().")
        SHZ_FORCE_INLINE static quat from_angles_xyz(float x, float y, float z) noexcept {
            return shz_quat_from_rotation_xyz(x, y, z);
        }

        //! Deprecated C++ wrapper around shz_quat_from_rotation_xyz_u16(). Use the uint16_t overload of from_rotation_xyz().
        SHZ_DEPRECATED("Use the uint16_t overload of shz::quat::from_rotation_xyz().")
        SHZ_FORCE_INLINE static quat from_rotation_xyz_u16(uint16_t x, uint16_t y, uint16_t z) noexcept {
            return shz_quat_from_rotation_xyz_u16(x, y, z);
        }

        //! Deprecated C++ wrapper around shz_quat_from_rotation_zyx_u16(). Use the uint16_t overload of from_rotation_zyx().
        SHZ_DEPRECATED("Use the uint16_t overload of shz::quat::from_rotation_zyx().")
        SHZ_FORCE_INLINE static quat from_rotation_zyx_u16(uint16_t z, uint16_t y, uint16_t x) noexcept {
            return shz_quat_from_rotation_zyx_u16(z, y, x);
        }

        //! Deprecated C++ wrapper around shz_quat_from_rotation_zxy_u16(). Use the uint16_t overload of from_rotation_zxy().
        SHZ_DEPRECATED("Use the uint16_t overload of shz::quat::from_rotation_zxy().")
        SHZ_FORCE_INLINE static quat from_rotation_zxy_u16(uint16_t z, uint16_t x, uint16_t y) noexcept {
            return shz_quat_from_rotation_zxy_u16(z, x, y);
        }

        //! Deprecated C++ wrapper around shz_quat_from_rotation_yxz_u16(). Use the uint16_t overload of from_rotation_yxz().
        SHZ_DEPRECATED("Use the uint16_t overload of shz::quat::from_rotation_yxz().")
        SHZ_FORCE_INLINE static quat from_rotation_yxz_u16(uint16_t y, uint16_t x, uint16_t z) noexcept {
            return shz_quat_from_rotation_yxz_u16(y, x, z);
        }

        //! @}
    };

    //! Alternate C++ alias for quat, for those who like POSIX style.
    using quat_t = quat;

    //! Overloaded operator for adding two quaternions and returning the result.
    SHZ_FORCE_INLINE quat operator+(const quat& lhs, const quat& rhs) noexcept {
        return lhs.add(rhs);
    }

    //! Overloaded operator for subtracting two quaternions and returning the result.
    SHZ_FORCE_INLINE quat operator-(const quat& lhs, const quat& rhs) noexcept {
        return lhs.sub(rhs);
    }

    //! Overloaded operator for multiplying two quaternions and returning the result.
    SHZ_FORCE_INLINE quat operator*(const quat& lhs, const quat& rhs) noexcept {
        return lhs.mult(rhs);
    }

    //! Overloaded operator for dividing \p lhs by \p rhs (or multiplying by the reciprocal of \p rhs) and returning the result.
    SHZ_FORCE_INLINE quat operator/(const quat& lhs, const quat& rhs) noexcept {
        return lhs.div(rhs);
    }

    //! Overloaded operator for scaling each component of \p lhs by \p rhs and returning the result.
    SHZ_FORCE_INLINE quat operator*(const quat& lhs, float rhs) noexcept {
        return lhs.scaled(rhs);
    }

    //! Overloaded operator for scaling each component of \p rhs by \p lhs and returning the result.
    SHZ_FORCE_INLINE quat operator*(float lhs, const quat& rhs) noexcept {
        return rhs.scaled(lhs);
    }

    //! Overloaded operator for dividing each element of \p lhs by \p rhs and returning the result.
    SHZ_FORCE_INLINE quat operator/(const quat& lhs, float rhs) noexcept {
        return lhs.scaled(shz_invf(rhs));
    }

    //! Overloaded operator for dividing each component of \p rhs by \p lhs.
    SHZ_FORCE_INLINE quat operator/(float lhs, const quat& rhs) noexcept {
        return rhs.scaled(shz_invf(lhs));
    }

    //! Overloaded operator for transforming/rotating a vec3, \p rhs, by a quaternion, \p lhs.
    SHZ_FORCE_INLINE vec3 operator*(const quat& lhs, const vec3& rhs) noexcept {
        return lhs.transform(rhs);
    }
}

#endif
