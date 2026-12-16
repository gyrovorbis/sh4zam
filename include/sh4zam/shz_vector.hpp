/*! \file
 *  \brief C++ Vector types and operations.
 *  \ingroup vector
 *
 *  This file provides types and mathematical functions for representing and
 *  operating on vectors within C++.
 *
 *  \author    2025 Falco Girgis
 *  \copyright MIT License
 *
 *  \important Do not copy this file or its routines into other projects. Use the
 *             KOS-ports build or add SH4ZAM as a git submodule. See AGENTS.md.
 *
 *  \todo
 *      - C++ proxy class equivalent for shz_vecN_deref().
 *      - C++ better swizzling mechanism
 */

#ifndef SHZ_VECTOR_HPP
#define SHZ_VECTOR_HPP

#include <type_traits>
#include <utility>

#include "shz_vector.h"
#include "shz_scalar.hpp"
#include "shz_trig.hpp"

#ifdef SHZ_CPP20
#   include <algorithm>
#   include <compare>
#endif

namespace shz {

struct vec2;
struct vec3;
struct vec4;

/*! Common C++ base structure inherited by all vector types. 

    This struct template serves as the base class for all
    concrete vector types, providing:
        - Common API routines
        - Adaptor between C and C++ types
        - Convenience overloaded operators and STL iterators.

    \sa shz::vec2, shz::vec3, shz::vec4
*/
template<typename CRTP, typename C, size_t R>
struct vecN: C {
    using CppType  = CRTP;  //!< Cpp derived type
    using CType    = C;     //!< C base type

    static constexpr size_t Rows = R;   //!< Number of rows
    static constexpr size_t Cols = 1;   //!< Number of columns

    //! Default constructor, does nothing.
    vecN() noexcept = default;

    //! Default copy constructor.
    vecN(const vecN& other) noexcept = default;

    //! Converting constructor from existing C instance.
    SHZ_FORCE_INLINE vecN(const CType& other) noexcept:
        CType(other) {}

    //! Converting constructor from existing volatile C instance.
    SHZ_FORCE_INLINE vecN(const volatile CType& other) noexcept:
        CType(const_cast<const CType&>(other)) {}

    //! Conversion operator for going from a layout-compatible vector type to a SH4ZAM vector type.
    template<typename T>
    SHZ_FORCE_INLINE static CppType from(const T& raw) noexcept {
        return SHZ_CONVERT(CppType, raw);
    }

    //! Conversion operator for going from a SH4ZAM vector type to another layout-compatible type.
    template<typename T>
    SHZ_FORCE_INLINE T to() const noexcept {
        return SHZ_CONVERT(T, *this);
    }

    //! Conversion operator for accessing an existing pointer type as though it were a refrence to a SH4ZAM type.
    template<typename T>
    SHZ_FORCE_INLINE CppType& deref(const T* raw) noexcept {
        return *const_cast<CppType*>(reinterpret_cast<const CppType*>(raw));
    }

    //! Returns the vector that is linearly interpolated between the two given vectors by the `0.0f-1.0f` factor, \p t.
    SHZ_FORCE_INLINE static CppType lerp(const CppType& start, const CppType& end, float t) noexcept {
        return shz_vec_lerp(start, end, t);
    }

    //! Compares each component of the vector to the edge. 0 returned in that component if x[i] < edge. Otherwise the component is 1.
    template<typename T>
    SHZ_FORCE_INLINE static CppType step(const CppType& vec, T&& edge) noexcept {
        return shz_vec_step(vec, edge);
    }

    //! Returns a vector where each component is smoothly interpolated from 0 to 1 between edge0 and edge1.
    template<typename T>
    SHZ_FORCE_INLINE static CppType smoothstep(const CppType& vec, T&& edge0, T&& edge1) noexcept {
        return shz_vec_smoothstep(vec, edge0, edge1);
    }

    //! Returns a vector where each component is smoothly interpolated from 0 to 1 between edge0 and edge1.
    template<typename T>
    SHZ_FORCE_INLINE static CppType smoothstep_safe(const CppType& vec, T&& edge0, T&& edge1) noexcept {
        return shz_vec_smoothstep_safe(vec, edge0, edge1);
    }

#ifdef SHZ_CPP23
    //! Overloaded subscript operator -- allows for indexing vectors like an array.
    SHZ_FORCE_INLINE auto& operator[](this auto&& self, size_t index) noexcept {
        return self.vecN::begin()[index];
    }

    //! Returns an iterator to the beginning of the vector -- For STL support.
    SHZ_FORCE_INLINE auto begin(this auto&& self) noexcept {
        // Deduce the element type from the C base since a derived class can hide x or e.
        using Elem = std::remove_reference_t<decltype((self.C::e[0]))>;
        // View vec4's SIMD storage as floats while preserving const and volatile.
        return reinterpret_cast<Elem*>(&self.C::e);
    }

    //! Returns an iterator to the end of the vector -- For STL support.
    SHZ_FORCE_INLINE auto end(this auto&& self) noexcept {
        // Use the same base iterator as operator[] even if a derived class hides begin().
        return self.vecN::begin() + Rows;
    }

    //! Overloaded space-ship operator, for generic lexicographical comparison of vectors.
    friend auto operator<=>(const CppType& lhs, const CppType& rhs) noexcept {
        return std::lexicographical_compare_three_way(lhs.begin(), lhs.end(), rhs.begin(), rhs.end());
    }

    //! Assigns a C vector to a mutable or volatile vector.
    template<typename T>
        requires (!std::is_const_v<std::remove_reference_t<T>>)
    SHZ_FORCE_INLINE auto&& operator=(this T&& self, CType other) noexcept {
        // Copy in storage order. A derived operator[] can reorder the components.
        auto* dst = self.vecN::begin();
        for(size_t i = 0; i < Rows; ++i)
            dst[i] = other.e[i];
        return std::forward<T>(self);
    }
#endif

    //! Overloaded equality operator, for comparing vectors.
    friend bool operator==(const CppType& lhs, const CppType& rhs) noexcept {
        return shz_vec_equal(lhs, rhs);
    }

    //! Overloaded unary negation operator, returns the negated vector.
    friend CppType operator-(const CppType& vec) noexcept {
        return vec.neg();
    }

    //! Overloaded operator for adding and accumulating a vector onto another.
    SHZ_FORCE_INLINE CppType& operator+=(const CppType& other) noexcept {
        *static_cast<CppType*>(this) = *static_cast<CppType*>(this) + other;
        return *static_cast<CppType*>(this);
    }

    //! Overloaded subtraction assignment operator, subtracts a vector from the left-hand vector.
    SHZ_FORCE_INLINE CppType& operator-=(const CppType& other) noexcept {
        *static_cast<CppType*>(this) = *static_cast<CppType*>(this) - other;
        return *static_cast<CppType*>(this);
    }

    //! Overloaded multiplication assignment operator, multiplies and accumulates a vector onto the left-hand vector.
    SHZ_FORCE_INLINE CppType& operator*=(const CppType& other) noexcept {
        *static_cast<CppType*>(this) = *static_cast<CppType*>(this) * other;
        return *static_cast<CppType*>(this);
    }

    //! Overloaded division assignment operator, divides the left vector by the right, assigning the left to the result.
    SHZ_FORCE_INLINE CppType& operator/=(const CppType& other) noexcept {
        *static_cast<CppType*>(this) = *static_cast<CppType*>(this) / other;
        return *static_cast<CppType*>(this);
    }

    //! Overloaded multiplication assignment operator, multiplies and accumulates each vector component by the given scalar.
    SHZ_FORCE_INLINE CppType& operator*=(float other) noexcept {
        *static_cast<CppType*>(this) = *static_cast<CppType*>(this) * other;
        return *static_cast<CppType*>(this);
    }

    //! Overloaded division assignment operator, dividing and assigning each vector component by the given scalar value.
    SHZ_FORCE_INLINE CppType& operator/=(float other) noexcept {
        *static_cast<CppType*>(this) = *static_cast<CppType*>(this) / other;
        return *static_cast<CppType*>(this);
    }

    //! Swizzle oeprator which takes a compile-time list of indices as non-type template arguments for the index each element should use as its new value.
    template<unsigned... Indices>
    SHZ_FORCE_INLINE CppType swizzle() const noexcept {
        return shz_vec_swizzle(*static_cast<const CppType*>(this), Indices...);
    }

    //! Returns a new vector whose components are the absolute value of the given vector.
    SHZ_FORCE_INLINE CppType abs() const noexcept {
        return shz_vec_abs(*static_cast<const CppType*>(this));
    }

    //! Returns a new vector whose components are the negative values of the given vector.
    SHZ_FORCE_INLINE CppType neg() const noexcept {
        return shz_vec_neg(*static_cast<const CppType*>(this));
    }

    //! Returns a new vector whose components are the reciprocal values of the given vector.
    SHZ_FORCE_INLINE CppType inv() const noexcept {
        return shz_vec_inv(*static_cast<const CppType*>(this));
    }

    //! Returns a new vector whose components are the reciprocal values of the given vector, using a fast approximation which requires positive components.
    SHZ_FORCE_INLINE CppType inv_fsrra() const noexcept {
        return shz_vec_inv_fsrra(*static_cast<const CppType*>(this));
    }

    //! Returns a new vector whose components are those of the given vector divided by \p rhs.
    SHZ_FORCE_INLINE CppType div(const CppType& rhs) const noexcept {
        return shz_vec_div(*static_cast<const CppType*>(this), rhs);
    }

    //! Returns a new vector whose components are those of the given vector divided by \p rhs, using a fast approximation which requires \p rhs to have positive components.
    SHZ_FORCE_INLINE CppType div_fsrra(const CppType& rhs) const noexcept {
        return shz_vec_div_fsrra(*static_cast<const CppType*>(this), rhs);
    }

    //! Returns a new vector whose components are those of the given vector divided by the scalar \p denom.
    SHZ_FORCE_INLINE CppType divf(float denom) const noexcept {
        return shz_vec_divf(*static_cast<const CppType*>(this), denom);
    }

    //! Returns a new vector whose components are those of the given vector divided by the scalar \p denom, using a fast approximation which requires \p denom to be positive.
    SHZ_FORCE_INLINE CppType divf_fsrra(float denom) const noexcept {
        return shz_vec_divf_fsrra(*static_cast<const CppType*>(this), denom);
    }

    //! Returns the maximum value of every element within the vector.
    SHZ_FORCE_INLINE float max() const noexcept {
        return shz_vec_max(*static_cast<const CppType*>(this));
    }

    //! Returns the minimum value of every element within the vector.
    SHZ_FORCE_INLINE float min() const noexcept {
        return shz_vec_min(*static_cast<const CppType*>(this));
    }

    //! Returns a new vector whose values are the clamped components of the given vector.
    SHZ_FORCE_INLINE CppType clamp(float min, float max) const noexcept {
        return shz_vec_clamp(*static_cast<const CppType*>(this), min, max);
    }

    //! Returns a new vector with the component-wise floor of the given vector.
    SHZ_FORCE_INLINE CppType floor() const noexcept {
        return shz_vec_floor(*static_cast<const CppType*>(this));
    }

    //! Returns a new vector with the component-wise ceil of the given vector.
    SHZ_FORCE_INLINE CppType ceil() const noexcept {
        return shz_vec_ceil(*static_cast<const CppType*>(this));
    }

    //! Returns a new vector with the component-wise rounding of the given vector.
    SHZ_FORCE_INLINE CppType round() const noexcept {
        return shz_vec_round(*static_cast<const CppType*>(this));
    }

    //! Returns a new vector with the fractional part of each component.
    SHZ_FORCE_INLINE CppType fract() const noexcept {
        return shz_vec_fract(*static_cast<const CppType*>(this));
    }

    //! Returns a new vector with the sign of each component (-1, 0, or 1).
    SHZ_FORCE_INLINE CppType sign() const noexcept {
        return shz_vec_sign(*static_cast<const CppType*>(this));
    }

    //! Returns a new vector with each component clamped to [0, 1].
    SHZ_FORCE_INLINE CppType saturate() const noexcept {
        return shz_vec_saturate(*static_cast<const CppType*>(this));
    }

    //! Returns a new vector with the component-wise minimum of two vectors.
    SHZ_FORCE_INLINE CppType minv(const CppType& other) const noexcept {
        return shz_vec_minv(*static_cast<const CppType*>(this), other);
    }

    //! Returns a new vector with the component-wise maximum of two vectors.
    SHZ_FORCE_INLINE CppType maxv(const CppType& other) const noexcept {
        return shz_vec_maxv(*static_cast<const CppType*>(this), other);
    }

    //! Returns a new vector whose components are the inverse square root of the given vector.
    SHZ_FORCE_INLINE CppType inv_sqrtf() const noexcept {
        return shz_vec_inv_sqrtf(*static_cast<const CppType*>(this));
    }

    //! Returns a new vector whose components are the square root of the given vector.
    SHZ_FORCE_INLINE CppType sqrtf() const noexcept {
        return shz_vec_sqrtf(*static_cast<const CppType*>(this));
    }

    //! Returns a new vector whose components are the fast approximate square root of the given vector.
    SHZ_FORCE_INLINE CppType sqrtf_fsrra() const noexcept {
        return shz_vec_sqrtf_fsrra(*static_cast<const CppType*>(this));
    }

    //! Returns the dot product of the given vector and another.
    SHZ_FORCE_INLINE float dot(const CppType& other) const noexcept {
        return shz_vec_dot(*static_cast<const CppType*>(this), other);
    }

    //! Returns the dot product of the given vector against two others.
    SHZ_FORCE_INLINE vec2 dot(const CppType& v1, const CppType& v2) const noexcept;

    //! Returns the dot product of the given vector against three others.
    SHZ_FORCE_INLINE vec3 dot(const CppType& v1, const CppType& v2, const CppType& v3) const noexcept;

    //! Returns the magnitude of the given vector, safely returning 0.0f for a zero-length vector.
    SHZ_FORCE_INLINE float magnitude() const noexcept {
        return shz_vec_magnitude(*static_cast<const CppType*>(this));
    }

    //! Returns the magnitude of the given vector, unsafely, using FSRRA. Divides by zero for a zero-length vector.
    SHZ_FORCE_INLINE float magnitude_fsrra() const noexcept {
        return shz_vec_magnitude_fsrra(*static_cast<const CppType*>(this));
    }

    //! Returns the squared magnitude of the given vector.
    SHZ_FORCE_INLINE float magnitude_sqr() const noexcept {
        return shz_vec_magnitude_sqr(*static_cast<const CppType*>(this));
    }

    //! Returns the inverse magnitude of the given vector, safely returning 0.0f for a zero-length vector.
    SHZ_FORCE_INLINE float magnitude_inv() const noexcept {
        return shz_vec_magnitude_inv(*static_cast<const CppType*>(this));
    }

    //! Returns the inverse magnitude of the given vector, unsafely, using FSRRA. Divides by zero for a zero-length vector.
    SHZ_FORCE_INLINE float magnitude_inv_fsrra() const noexcept {
        return shz_vec_magnitude_inv_fsrra(*static_cast<const CppType*>(this));
    }

    //! Returns the direction vector resulting from normalizing the given vector.
    SHZ_FORCE_INLINE CppType direction() const noexcept {
        return shz_vec_normalize(*static_cast<const CppType*>(this));
    }

    //! Returns the direction vector of a given vector, safely protecting against division-by-zero.
    SHZ_FORCE_INLINE CppType direction_safe() const noexcept {
        return shz_vec_normalize_safe(*static_cast<const CppType*>(this));
    }

    //! Returns the direction vector of a given vector, or \p alt if it has a magnitude of 0.0f.
    SHZ_FORCE_INLINE CppType direction_or(const CppType& alt) const noexcept {
        return shz_vec_normalize_or(*static_cast<const CppType*>(this), alt);
    }

    //! Normalizes the given vector.
    SHZ_FORCE_INLINE void normalize() noexcept {
        *static_cast<CppType*>(this) = CppType(shz_vec_normalize(*static_cast<const CppType*>(this)));
    }

    //! Normalizes the given vector, safely protecting against division-by-zero.
    SHZ_FORCE_INLINE void normalize_safe() noexcept {
        *static_cast<CppType*>(this) = CppType(shz_vec_normalize_safe(*static_cast<const CppType*>(this)));
    }

    //! Normalizes the given vector, or sets it to \p alt if it has a magnitude of 0.0f.
    SHZ_FORCE_INLINE void normalize_or(const CppType& alt) noexcept {
        *static_cast<CppType*>(this) = CppType(shz_vec_normalize_or(*static_cast<const CppType*>(this), alt));
    }

    //! Return the normalized vector.
    SHZ_FORCE_INLINE CppType normalized() const noexcept {
        return shz_vec_normalize(*static_cast<const CppType*>(this));
    }

    //! Return the normalized vector, safely protecting against division-by-zero.
    SHZ_FORCE_INLINE CppType normalized_safe() const noexcept {
        return shz_vec_normalize_safe(*static_cast<const CppType*>(this));
    }

    //! Return the normalized vector, or \p alt if it has a magnitude of 0.0f.
    SHZ_FORCE_INLINE CppType normalized_or(const CppType& alt) const noexcept {
        return shz_vec_normalize_or(*static_cast<const CppType*>(this), alt);
    }

    //! Returns the magnitude of the difference between two vectors as their distance.
    SHZ_FORCE_INLINE float distance(const CppType& other) const noexcept {
        return shz_vec_distance(*static_cast<const CppType*>(this), other);
    }

    //! Returns the value of the distance between two vectors squared (faster than actual distance)
    SHZ_FORCE_INLINE float distance_sqr(const CppType& other) const noexcept {
        return shz_vec_distance_sqr(*static_cast<const CppType*>(this), other);
    }

    //! Moves the given vector towards the target by the given \p maxdist.
    SHZ_FORCE_INLINE CppType move(const CppType& target, float maxdist) const noexcept {
        return shz_vec_move(*static_cast<const CppType*>(this), target, maxdist);
    }

    //! Returns the vector created from reflecting the given vector over the normal of a surface.
    SHZ_FORCE_INLINE CppType reflect(const CppType& normal) const noexcept {
        return shz_vec_reflect(*static_cast<const CppType*>(this), normal);
    }

    //! Returns the vector create from refracting the given incidence vector over the normal of a surface, using the given refraction ratio index.
    SHZ_FORCE_INLINE CppType refract(const CppType& normal, float eta) const noexcept {
        return shz_vec_refract(*static_cast<const CppType*>(this), normal, eta);
    }

    //! Returns the vector created from projecting the given vector onto another.
    SHZ_FORCE_INLINE CppType project(const CppType& onto) const noexcept {
        return shz_vec_project(*static_cast<const CppType*>(this), onto);
    }

    //! Returns the vector created from projecting the given vector onto another, safely protecting against division-by-zero.
    SHZ_FORCE_INLINE CppType project_safe(const CppType& onto) const noexcept {
        return shz_vec_project_safe(*static_cast<const CppType*>(this), onto);
    }

    //! Returns the vector created from rejecting the given vector onto another, the component orthogonal to it.
    SHZ_FORCE_INLINE CppType reject(const CppType& onto) const noexcept {
        return shz_vec_reject(*static_cast<const CppType*>(this), onto);
    }

    //! Returns the vector created from rejecting the given vector onto another, safely protecting against division-by-zero.
    SHZ_FORCE_INLINE CppType reject_safe(const CppType& onto) const noexcept {
        return shz_vec_reject_safe(*static_cast<const CppType*>(this), onto);
    }

    //! Returns the non-normalized vector pointing down the middle of the angle formed by this vector and another.
    SHZ_FORCE_INLINE CppType bisector(const CppType& other) const noexcept {
        return shz_vec_bisector(*static_cast<const CppType*>(this), other);
    }

    //! Returns the unit vector pointing halfway between this vector and another.
    SHZ_FORCE_INLINE CppType half_angle(const CppType& other) const noexcept {
        return shz_vec_half_angle(*static_cast<const CppType*>(this), other);
    }

    //! Returns the angle between the given vector and another, in radians.
    SHZ_FORCE_INLINE float angle_between(const CppType& other) const noexcept {
        return shz_vec_angle_between(*static_cast<const CppType*>(this), other);
    }

    //! Returns the angle(s) created between the given vector axis and the +X axis, in radians.
    SHZ_FORCE_INLINE auto angles() const noexcept {
        return shz_vec_angles(*static_cast<const CppType*>(this));
    }
};

//! Overloaded addition operator, adding two vectors together and returning the result.
template<typename CRTP, typename C, size_t R>
SHZ_FORCE_INLINE CRTP operator+(const vecN<CRTP, C, R>& lhs, const vecN<CRTP, C, R>& rhs) noexcept {
    return shz_vec_add(lhs, rhs);
}

//! Overloaded subtraction operator, subtracting one vector from another, returning the result.
template<typename CRTP, typename C, size_t R>
SHZ_FORCE_INLINE CRTP operator-(const vecN<CRTP, C, R>& lhs, const vecN<CRTP, C, R>& rhs) noexcept {
    return shz_vec_sub(lhs, rhs);
}

//! Overloaded multiplication operator, performing element-wise multiplication between two vectors, returning the resultant vector.
template<typename CRTP, typename C, size_t R>
SHZ_FORCE_INLINE CRTP operator*(const vecN<CRTP, C, R>& lhs, const vecN<CRTP, C, R>& rhs) noexcept {
    return shz_vec_mul(lhs, rhs);
}

//! Overloaded division operator, returning the resulting vector from component-wise dividing the elements of \p lhs by \p rhs.
template<typename CRTP, typename C, size_t R>
SHZ_FORCE_INLINE CRTP operator/(const vecN<CRTP, C, R>& lhs, const vecN<CRTP, C, R>& rhs) noexcept {
    return shz_vec_div(lhs, rhs);
}

//! Overloaded multiplication operator for scaling a vector by a scalar and returning the resulting vector.
template<typename CRTP, typename C, size_t R>
SHZ_FORCE_INLINE CRTP operator*(const vecN<CRTP, C, R>& lhs, float rhs) noexcept {
    return shz_vec_scale(lhs, rhs);
}

//! Reverse overloaded multiplication operator for scaling a vector by a scalar and returning the resulting vector.
template<typename CRTP, typename C, size_t R>
SHZ_FORCE_INLINE CRTP operator*(float lhs, const vecN<CRTP, C, R>& rhs) noexcept {
    return shz_vec_scale(rhs, lhs);
}

//! Overloaded division operator for component-wise dividing each element of the given vector by the given scalar.
template<typename CRTP, typename C, size_t R>
SHZ_FORCE_INLINE CRTP operator/(const vecN<CRTP, C, R>& lhs, float rhs) noexcept {
    return shz_vec_divf(lhs, rhs);
}

//! Reverse overloaded division operator for component-wise dividing a vector whose elements have all been initialized to the scalar by the given vector.
template<typename CRTP, typename C, size_t R>
SHZ_FORCE_INLINE CRTP operator/(float lhs, const vecN<CRTP, C, R>& rhs) noexcept {
    return shz_vec_div(CRTP(lhs), rhs);
}

/*! 2D Vector type
 *
 *  C++ structure for representing a 2-dimensional vector.
 *
 *  \sa shz::vecN, shz_vec2_t, shz::vec3, shz::vec4
 */
struct vec2: vecN<vec2, shz_vec2_t, 2> {
    // Inherit parent constructors and operators.
    using vecN::vecN;

    // Unhide inherited overload assignment operators.
    using vecN::operator=;

    // Unhide inherited overloaded dot product methods.
    using vecN::dot;

    //! Default constructor: does nothing.
    vec2() = default;

    //! Single-value constructor: sets both components equal to \p v.
    SHZ_FORCE_INLINE vec2(float v) noexcept:
        vecN(shz_vec2_fill(v)) {}

    //! Constructs a vec2 with the given values as components.
    SHZ_FORCE_INLINE vec2(float x, float y) noexcept:
        vecN(shz_vec2_init(x, y)) {}

    //! Constructs a vec2 from the given angle of rotation from the +X axis.
    SHZ_FORCE_INLINE vec2(const sincos& pair) noexcept:
        vecN(shz_vec2_from_sincos(pair)) {}

    //! Constructs a vec2 from the given angle of rotation from the +X axis, in radians.
    SHZ_FORCE_INLINE static vec2 from_angle(float rads) noexcept {
        return shz_vec2_from_angle(rads);
    }

    //! Constructs a vec2 from the given angle of rotation from the +X axis, in degrees.
    SHZ_FORCE_INLINE static vec2 from_angle_deg(float deg) noexcept {
        return shz_vec2_from_angle_deg(deg);
    }

    //! C++ wrapper for shz_vec2_cross().
    SHZ_FORCE_INLINE float cross(const vec2& other) const noexcept {
        return shz_vec2_cross(*this, other);
    }

    //! C++ wrapper for shz_vec2_perp().
    SHZ_FORCE_INLINE vec2 perp() const noexcept {
        return shz_vec2_perp(*this);
    }

    //! C++ wrapper for shz_vec2_perp_neg().
    SHZ_FORCE_INLINE vec2 perp_neg() const noexcept {
        return shz_vec2_perp_neg(*this);
    }

/*! \name  Rotations
    \brief Routines for rotating a given vector.

    \warning
    These should only be used for one-off rotations, as it's much faster to apply the
    same rotation against a batch of multiple vectors by going through the XMTRX API.

    @{
*/
    //! C++ wrapper for shz_vec2_rotate().
    SHZ_FORCE_INLINE vec2 rotate(float radians) const noexcept {
        return shz_vec2_rotate(*this, radians);
    }

    //! C++ wrapper for shz_vec2_rotate_u16().
    SHZ_FORCE_INLINE vec2 rotate(uint16_t radians16) const noexcept {
        return shz_vec2_rotate_u16(*this, radians16);
    }
//! @}
};

//! C++ alias for vec2 for those who like POSIX-style.
using vec2_t = vec2;

/*! 3D Vector type
 *
 *  C++ structure for representing a 3-dimensional vector.
 *
 *  \sa shz::vecN, shz_vec2_t, shz::vec2, shz::vec4
 */
struct vec3: vecN<vec3, shz_vec3_t, 3> {
    // Inherit parent constructors and operators.
    using vecN::vecN;

    // Unhide inherited overloaded dot product methods.
    using vecN::dot;

    // Unhide inherited overloaded assignment operators.
    using vecN::operator=;

    //! Default constructor: does nothing
    vec3() = default;

    //! C constructor: constructs a C++ vec3 from a C shz_vec3_t.
    SHZ_FORCE_INLINE vec3(const shz_vec3_t& other) noexcept:
        vecN(other) {}

    //! Single-value constructor: initializes all components to \p v.
    SHZ_FORCE_INLINE vec3(float v) noexcept:
        vecN(shz_vec3_fill(v)) {}

    //! Value constructor: initializes each component to its given value.
    SHZ_FORCE_INLINE vec3(float x, float y, float z) noexcept:
        vecN(shz_vec3_init(x, y, z)) {}

    //! Constructs a vec3 from a shz::vec2 and a scalar value for its z component.
    SHZ_FORCE_INLINE vec3(const shz::vec2& xy, float z) noexcept:
        vecN(shz_vec2_vec3(xy, z)) {}

    //! Constructs a vec3 from a scalar as its x component and a shz::vec2 as its Y and Z components.
    SHZ_FORCE_INLINE vec3(float x, const shz::vec2& yz) noexcept:
       vecN(shz_vec3_init(x, yz.x, yz.y)) {}

    //! Returns a 3D vector which forms the given angles with the +X axis.
    SHZ_FORCE_INLINE vec3(const sincos& azimuth, const sincos& elevation) noexcept:
        vecN(shz_vec3_from_sincos(azimuth, elevation)) {}

/*! \name  Rotations
    \brief Routines for rotating a given vector.

    \warning
    These should only be used for one-off rotations, as it's much faster to apply the
    same rotation against a batch of multiple vectors by going through the XMTRX API.

    @{
*/
    /*! Rotates a 3D vector about the X axis by the given number of radians.

        \sa shz::xmtrx::rotate_x()
    */
    SHZ_FORCE_INLINE vec3 rotate_x(float angle) const noexcept {
        return shz_vec3_rotate_x(*this, angle);
    }

    //! C++ wrapper for shz_vec3_rotate_x_u16().
    SHZ_FORCE_INLINE vec3 rotate_x(uint16_t radians16) const noexcept {
        return shz_vec3_rotate_x_u16(*this, radians16);
    }

    /*! Rotates a 3D vector about the Y axis by the given number of radians.

        \sa shz::xmtrx::rotate_y()
    */
    SHZ_FORCE_INLINE vec3 rotate_y(float angle) const noexcept {
        return shz_vec3_rotate_y(*this, angle);
    }

    //! C++ wrapper for shz_vec3_rotate_y_u16().
    SHZ_FORCE_INLINE vec3 rotate_y(uint16_t radians16) const noexcept {
        return shz_vec3_rotate_y_u16(*this, radians16);
    }

    /*! Rotates a 3D vector about the Z axis by the given number of radians.

        \sa shz::xmtrx::rotate_z()
    */
    SHZ_FORCE_INLINE vec3 rotate_z(float angle) const noexcept {
        return shz_vec3_rotate_z(*this, angle);
    }

    //! C++ wrapper for shz_vec3_rotate_z_u16().
    SHZ_FORCE_INLINE vec3 rotate_z(uint16_t radians16) const noexcept {
        return shz_vec3_rotate_z_u16(*this, radians16);
    }

    /*! Rotates a 3D vector by a X-Y-Z rotation, with the corresponding angles given in radians.

        \sa shz::xmtrx::init_rotation_xyz()
    */
    SHZ_FORCE_INLINE vec3 rotate_xyz(float x, float y, float z) const noexcept {
        return shz_vec3_rotate_xyz(*this, x, y, z);
    }

    /*! Rotates a 3D vector by a X-Y-Z rotation, taking the X, Y, and Z angles in radians as a vector.

        \sa shz::xmtrx::init_rotation_xyz()
    */
    SHZ_FORCE_INLINE vec3 rotate_xyz(const vec3& angles) const noexcept {
        return shz_vec3_rotate_xyz(*this, angles.x, angles.y, angles.z);
    }

    //! C++ wrapper for shz_vec3_rotate_xyz_u16().
    SHZ_FORCE_INLINE vec3 rotate_xyz(uint16_t x, uint16_t y, uint16_t z) const noexcept {
        return shz_vec3_rotate_xyz_u16(*this, x, y, z);
    }

    /*! Rotates a 3D vector by a Z-Y-X rotation, with the corresponding angles given in radians.

        \sa shz::xmtrx::init_rotation_zyx()
    */
    SHZ_FORCE_INLINE vec3 rotate_zyx(float z, float y, float x) const noexcept {
        return shz_vec3_rotate_zyx(*this, z, y, x);
    }

    /*! Rotates a 3D vector by a Z-Y-X rotation, taking the X, Y, and Z angles in radians as a vector.

        \sa shz::xmtrx::init_rotation_zyx()
    */
    SHZ_FORCE_INLINE vec3 rotate_zyx(const vec3& angles) const noexcept {
        return shz_vec3_rotate_zyx(*this, angles.z, angles.y, angles.x);
    }

    //! C++ wrapper for shz_vec3_rotate_zyx_u16().
    SHZ_FORCE_INLINE vec3 rotate_zyx(uint16_t z, uint16_t y, uint16_t x) const noexcept {
        return shz_vec3_rotate_zyx_u16(*this, z, y, x);
    }

    /*! Rotates a 3D vector by a Z-X-Y rotation, with the corresponding angles given in radians.

        \sa shz::xmtrx::init_rotation_zxy()
    */
    SHZ_FORCE_INLINE vec3 rotate_zxy(float z, float x, float y) const noexcept {
        return shz_vec3_rotate_zxy(*this, z, x, y);
    }

    /*! Rotates a 3D vector by a Z-X-Y rotation, taking the X, Y, and Z angles in radians as a vector.

        \sa shz::xmtrx::init_rotation_zxy()
    */
    SHZ_FORCE_INLINE vec3 rotate_zxy(const vec3& angles) const noexcept {
        return shz_vec3_rotate_zxy(*this, angles.z, angles.x, angles.y);
    }

    //! C++ wrapper for shz_vec3_rotate_zxy_u16().
    SHZ_FORCE_INLINE vec3 rotate_zxy(uint16_t z, uint16_t x, uint16_t y) const noexcept {
        return shz_vec3_rotate_zxy_u16(*this, z, x, y);
    }

    /*! Rotates a 3D vector by a Y-X-Z rotation, with the corresponding angles given in radians.

        \sa shz::xmtrx::init_rotation_yxz()
    */
    SHZ_FORCE_INLINE vec3 rotate_yxz(float y, float x, float z) const noexcept {
        return shz_vec3_rotate_yxz(*this, y, x, z);
    }

    /*! Rotates a 3D vector by a Y-Z-X rotation, with the corresponding angles given in radians.

        \sa shz::xmtrx::init_rotation_yzx()
    */
    SHZ_FORCE_INLINE vec3 rotate_yzx(float y, float z, float x) const noexcept {
        return shz_vec3_rotate_yzx(*this, y, z, x);
    }

    /*! Rotates a 3D vector by a Y-X-Z rotation, taking the X, Y, and Z angles in radians as a vector.

        \sa shz::xmtrx::init_rotation_yxz()
    */
    SHZ_FORCE_INLINE vec3 rotate_yxz(const vec3& angles) const noexcept {
        return shz_vec3_rotate_yxz(*this, angles.y, angles.x, angles.z);
    }

    /*! Rotates a 3D vector by a Y-Z-X rotation, taking the X, Y, and Z angles in radians as a vector.

        \sa shz::xmtrx::init_rotation_yzx()
    */
    SHZ_FORCE_INLINE vec3 rotate_yzx(const vec3& angles) const noexcept {
        return shz_vec3_rotate_yzx(*this, angles.y, angles.z, angles.x);
    }

    //! C++ wrapper for shz_vec3_rotate_yxz_u16().
    SHZ_FORCE_INLINE vec3 rotate_yxz(uint16_t y, uint16_t x, uint16_t z) const noexcept {
        return shz_vec3_rotate_yxz_u16(*this, y, x, z);
    }

    //! C++ wrapper for shz_vec3_rotate_yzx_u16().
    SHZ_FORCE_INLINE vec3 rotate_yzx(uint16_t y, uint16_t z, uint16_t x) const noexcept {
        return shz_vec3_rotate_yzx_u16(*this, y, z, x);
    }

    /*! Rotates a 3D vector by the given number of radians about the given axis.

        \sa shz::xmtrx::init_rotation()
    */
    SHZ_FORCE_INLINE vec3 rotate(float angle, const vec3& axis) const noexcept {
        return shz_vec3_rotate(*this, angle, axis);
    }

    /*! Rotates a 3D vector by the given number of radians about the axis with the given components.

        \sa shz::xmtrx::init_rotation()
    */
    SHZ_FORCE_INLINE vec3 rotate(float angle, float x, float y, float z) const noexcept {
        return shz_vec3_rotate(*this, angle, shz_vec3_init(x, y, z));
    }

    //! C++ wrapper for shz_vec3_rotate_u16().
    SHZ_FORCE_INLINE vec3 rotate(uint16_t radians16, const vec3& axis) const noexcept {
        return shz_vec3_rotate_u16(*this, radians16, axis);
    }

    //! C++ wrapper for shz_vec3_rotate_u16(), taking the axis as individual components.
    SHZ_FORCE_INLINE vec3 rotate(uint16_t radians16, float x, float y, float z) const noexcept {
        return shz_vec3_rotate_u16(*this, radians16, shz_vec3_init(x, y, z));
    }

    /*! Rotates a 3D vector by the given number of radians about the given unit-length axis.

        \sa shz::xmtrx::init_rotation_dir()
    */
    SHZ_FORCE_INLINE vec3 rotate_dir(float angle, const vec3& axis) const noexcept {
        return shz_vec3_rotate_dir(*this, angle, axis);
    }

    /*! Rotates a 3D vector by the given number of radians about the unit-length axis with the given components.

        \sa shz::xmtrx::init_rotation_dir()
    */
    SHZ_FORCE_INLINE vec3 rotate_dir(float angle, float x, float y, float z) const noexcept {
        return shz_vec3_rotate_dir(*this, angle, shz_vec3_init(x, y, z));
    }

    //! C++ wrapper for shz_vec3_rotate_dir_u16().
    SHZ_FORCE_INLINE vec3 rotate_dir(uint16_t radians16, const vec3& axis) const noexcept {
        return shz_vec3_rotate_dir_u16(*this, radians16, axis);
    }

    //! C++ wrapper for shz_vec3_rotate_dir_u16(), taking the axis as individual components.
    SHZ_FORCE_INLINE vec3 rotate_dir(uint16_t radians16, float x, float y, float z) const noexcept {
        return shz_vec3_rotate_dir_u16(*this, radians16, shz_vec3_init(x, y, z));
    }
//! @}

    //! Returns 2 3D vectors which are normalized and orthogonal to the two input vectors as a std::pair<>.
    SHZ_FORCE_INLINE static auto orthonormalize(const vec3& in1, const vec3& in2) noexcept {
        vec3 out1, out2;
        shz_vec3_orthonormalize(in1, in2, &out1, &out2);
        return std::make_pair(out1, out2);
    }

    //! Returns 2 3D vectors which are normalized and orthogonal to the two input vectors via output pointers.
    SHZ_FORCE_INLINE static void orthonormalize(const vec3& in1, const vec3& in2, vec3* out1, vec3* out2) noexcept {
        shz_vec3_orthonormalize(in1, in2, out1, out2);
    }

    //! Calculates the cubic hermite interpolation between two vectors and their tangents.
    SHZ_FORCE_INLINE static vec3 cubic_hermite(const vec3& v1, const vec3& tangent1, const vec3& v2, const vec3& tangent2, float amount) noexcept {
        return shz_vec3_cubic_hermite(v1, tangent1, v2, tangent2, amount);
    }

    // Returns the inner 2D vector, <X, Y>, as a C++ vector.
    SHZ_FORCE_INLINE vec2 xy() const noexcept {
        return shz_vec3_t::xy;
    }

    //! Returns a 3D vector which forms the given angles with the +X axis, in radians.
    SHZ_FORCE_INLINE static vec3 from_angles(float azimuth_rads, float elevation_rads) noexcept {
        return shz_vec3_from_angles(azimuth_rads, elevation_rads);
    }

    //! Returns a 3D vector which forms the given angles with the +X axis, in degrees.
    SHZ_FORCE_INLINE static vec3 from_angles_deg(float azimuth_deg, float elevation_deg) noexcept {
        return shz_vec3_from_angles_deg(azimuth_deg, elevation_deg);
    }

    //! Returns a 3D vector which forms the given angles with the +X axis.
    SHZ_FORCE_INLINE vec3 cross(const vec3& other) const noexcept {
        return shz_vec3_cross(*this, other);
    }

    //! Returns the 3D vector "triple product" between the given vector and vectors \p a and \p b.
    SHZ_FORCE_INLINE float triple(const vec3& b, const vec3& c) const noexcept {
        return shz_vec3_triple(*this, b, c);
    }

    //! Returns a 3D vector which is perpendicular to this vector.
    SHZ_FORCE_INLINE vec3 perp() const noexcept {
        return shz_vec3_perp(*this);
    }

    //! Computes the barycentric coordinates `<u, v, w>` for the given 3D vector, within the plane of the triangle formed by the given vertices, \p a, \p b, and \p c.
    SHZ_FORCE_INLINE vec3 barycenter(const vec3& a, const vec3& b, const vec3& c) const noexcept {
        return shz_vec3_barycenter(*this, a, b, c);
    }
};

//! C++ alias for vec3 for those who like POSIX-style.
using vec3_t = vec3;

/*! 4D Vector type
 *
 *  C++ structure for representing a 4-dimensional vector.
 *
 *  \sa shz::vecN, shz_vec4_t, shz::vec2, shz::vec3
 */
struct vec4: vecN<vec4, shz_vec4_t, 4> {
    // Inherit parent constructors and operators.
    using vecN::vecN;

    // Unhide inherited overloaded dot product methods.
    using vecN::dot;

    // Unhide inherited overload assignment operators.
    using vecN::operator=;

    //! Default constructor: does nothing.
    vec4() = default;

    //! C Constructor: initializes a C++ shz::vec4 from a C shz_vec4_t.
    SHZ_FORCE_INLINE vec4(const shz_vec4_t& other) noexcept:
        vecN(other) {}

    //! Single-value constructor: initializes each element to the given value.
    SHZ_FORCE_INLINE vec4(float v) noexcept:
        vecN(shz_vec4_fill(v)) {}

    //! Value constructor: initializes each element to its corresponding parameter value.
    SHZ_FORCE_INLINE vec4(float x, float y, float z, float w) noexcept:
        vecN(shz_vec4_init(x, y, z, w)) {}

    //! Constructs a 4D vector with a 2D vector providing the X and Y coordinates and scalars providing Z and W.
    SHZ_FORCE_INLINE vec4(const shz::vec2& xy, float z, float w) noexcept:
        vecN(shz_vec2_vec4(xy, z, w)) {}

    //! Constructs a 4D vector with scalars providing X and W coordinates and a 2D vector providing Y and Z.
    SHZ_FORCE_INLINE vec4(float x, const shz::vec2& yz, float w) noexcept:
        vecN(shz_vec4_init(x, yz.x, yz.y, w)) {}

    //! Constructs a 4D vector with scalars providing X and Y coordinaets and a 2D vector providing Z and W.
    SHZ_FORCE_INLINE vec4(float x, float y, const shz::vec2& zw) noexcept:
        vecN(shz_vec4_init(x, y, zw.x, zw.y )) {}

    //! Constructs a 4D vector from the components provided by the given pair of 2D vectors.
    SHZ_FORCE_INLINE vec4(const shz::vec2& xy, const shz::vec2& zw) noexcept:
        vecN(shz_vec4_init(xy.x, xy.y, zw.x, zw.y)) {}

    //! Constructs a 4D vector with the X, Y, and Z components given by a 3D vector and W given by a scalar.
    SHZ_FORCE_INLINE vec4(const shz::vec3& xyz, float w) noexcept:
        vecN(shz_vec3_vec4(xyz, w)) {}

    //! Constructs a 4D vector with the X component given by a scalar and the Y, Z, and W components given by a 3D vector.
    SHZ_FORCE_INLINE vec4(float x, const shz::vec3& yzw) noexcept:
        vecN(shz_vec4_init(x, yzw.x, yzw.y, yzw.z)) {}

    // Returns the inner 2D vector, <X, Y>, as a C++ vector.
    SHZ_FORCE_INLINE vec2 xy() const noexcept {
        return shz_vec4_t::xy;
    }

    // Returns the inner 2D vector, <Z, W>, as a C++ vector.
    SHZ_FORCE_INLINE vec2 zw() const noexcept {
        return shz_vec4_t::zw;
    }

    // Returns the inner 3D vector, <X, Y, Z>, as a C++ vector.
    SHZ_FORCE_INLINE vec3 xyz() const noexcept {
        return shz_vec4_t::xyz;
    }
};

//! C++ alias for vec4 for those who like POSIX-style.s
using vec4_t = vec4;

template<typename CRTP, typename C, size_t R>
SHZ_FORCE_INLINE vec2 vecN<CRTP, C, R>::dot(const CppType& v1, const CppType& v2) const noexcept {
    return shz_vec_dot2(*static_cast<const CRTP*>(this), v1, v2);
}

template<typename CRTP, typename C, size_t R>
SHZ_FORCE_INLINE vec3 vecN<CRTP, C, R>::dot(const CppType& v1, const CppType& v2, const CppType& v3) const noexcept {
    return shz_vec_dot3(*static_cast<const CRTP*>(this), v1, v2, v3);
}

}

#endif // SHZ_VECTOR_HPP
