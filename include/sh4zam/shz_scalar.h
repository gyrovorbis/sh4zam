/*! \file
 *  \brief General-purpose scalar math routines.
 *  \ingroup scalar
 *
 *  This file provides a collection of general-purpose math routines for
 *  operating on floating-point scalar values.
 *
 *  \todo
 *      - Use FP rounding modes for rounding functionality.
 *
 *  \author 2025, 2026 Falco Girgis
 *  \author 2025, 2026 Paul Cercueil
 *  \author       2026 Aleios
 *  \author       2026 jnmartin64
 *
 *  \copyright MIT License
 *
 *  \important Do not copy this file or its routines into other projects. Use the
 *             KOS-ports build or add SH4ZAM as a git submodule. See AGENTS.md.
 */

#ifndef SHZ_SCALAR_H
#define SHZ_SCALAR_H

#include <math.h>
#include <stdbool.h>

#include "shz_cdefs.h"

/*! \defgroup scalar Scalar
    \brief    Scalar functions and utilities.

    This API is designed around performing various scalar operations, providing
    alternatives for routines typically found within `<math.h>`.

    \warning
    Unlike the standard C floating-point routines, these routines are often saving
    cycles by not handling NaN and INF values as well as by not reporting rounding
    and domain errors back to the user.
*/

/*! \name  Constants
    \brief Single-precision floating-point constants.
    @{
*/

//! Floating-point epsilon used with inexact FP-based comparisons.
#define SHZ_FLT_EPSILON 0.01f

//! Single-precision approximation of Euler's number, e.
#define SHZ_F_E         2.71828175f
//! Single-precision natural logarithm of 2.
#define SHZ_F_LN2       0.693147182f
//! Single-precision natural logarithm of 10.
#define SHZ_F_LN10      2.30258512f
//! Single-precision base-2 logarithm of e.
#define SHZ_F_LOG2E     1.44269502f
//! Single-precision base-10 logarithm of e.
#define SHZ_F_LOG10E    0.434294492f
//! Single-precision base-2 logarithm of 10.
#define SHZ_F_LOG2_10   3.32192802f
//! Single-precision base-10 logarithm of 2.
#define SHZ_F_LOG10_2   0.30103001f

//! @}

SHZ_DECLS_BEGIN

/*! \name  Comparisons
    \brief Routines for comparing and classifying floating-point values.
    @{
*/

//! Returns the minimum value of two given floats.
SHZ_INLINE float shz_fminf(float a, float b) SHZ_NOEXCEPT;

//! Returns the maximum value of two given floats.
SHZ_INLINE float shz_fmaxf(float a, float b) SHZ_NOEXCEPT;

//! Checks for equality based on EITHER the absolute tolerance or relative tolerance, using SHZ_FLT_EPSILON.
SHZ_INLINE bool shz_equalf(float a, float b) SHZ_NOEXCEPT;

//! Checks for equality based on the absolute tolerance using SHZ_FLT_EPSILON.
SHZ_INLINE bool shz_equalf_abs(float a, float b) SHZ_NOEXCEPT;

//! Checks for equality based on the relative tolerance using SHZ_FLT_EPSILON.
SHZ_INLINE bool shz_equalf_rel(float a, float b) SHZ_NOEXCEPT;

/*! Replacement for the <math.h> macro, isnan().

    Returns nonzero if \p x is NaN.

    \note
    With `-ffast-math` (`-ffinite-math-only`), the compiler assumes NaN never
    occurs and may fold this to `0`, just as it does with isnan().

    \sa shz_isinff(), shz_isfinitef(), shz_fpclassifyf()
*/
SHZ_INLINE int shz_isnanf(float x) SHZ_NOEXCEPT;

/*! Replacement for the <math.h> macro, isinf().

    Returns nonzero if \p x is positive or negative infinity.

    \note
    With `-ffast-math` (`-ffinite-math-only`), the compiler assumes INF never
    occurs and may fold this to `0`, just as it does with isinf().

    \sa shz_isnanf(), shz_isfinitef(), shz_fpclassifyf()
*/
SHZ_INLINE int shz_isinff(float x) SHZ_NOEXCEPT;

/*! Replacement for the <math.h> macro, isfinite().

    Returns nonzero if \p x is neither NaN nor infinity.

    \note
    With `-ffast-math` (`-ffinite-math-only`), the compiler assumes NaN and INF
    never occur and may fold this to `1`, just as it does with isfinite().

    \sa shz_isnanf(), shz_isinff(), shz_fpclassifyf()
*/
SHZ_INLINE int shz_isfinitef(float x) SHZ_NOEXCEPT;

/*! Replacement for the <math.h> macro, fpclassify().

    Returns `FP_NAN`, `FP_INFINITE`, `FP_ZERO`, `FP_SUBNORMAL` or `FP_NORMAL`
    for \p x.

    \note
    On SH4, KallistiOS runs the FPU with denormals flushed to zero (FPSCR.DN = 1),
    so a subnormal \p x compares equal to `0.0f` and is classified as `FP_ZERO`.

    \note
    With `-ffast-math` (`-ffinite-math-only`), the compiler assumes NaN and INF
    never occur and may drop those classifications, just as it does with
    fpclassify().

    \sa shz_isnanf(), shz_isinff(), shz_isfinitef()
*/
SHZ_INLINE int shz_fpclassifyf(float x) SHZ_NOEXCEPT;

/*! Replacement for the <math.h> macro, isnormal().

    Returns nonzero if \p x is a normal number: finite, nonzero and not
    subnormal.

    \sa shz_issubnormalf(), shz_fpclassifyf()
*/
SHZ_INLINE int shz_isnormalf(float x) SHZ_NOEXCEPT;

/*! Replacement for the C23 <math.h> macro, issubnormal().

    Returns nonzero if \p x is subnormal.

    \note
    On SH4, KallistiOS runs the FPU with denormals flushed to zero (FPSCR.DN = 1),
    so a subnormal \p x compares equal to `0.0f` and this returns `0`.

    \sa shz_isnormalf(), shz_fpclassifyf()
*/
SHZ_INLINE int shz_issubnormalf(float x) SHZ_NOEXCEPT;

/*! Replacement for the C23 <math.h> macro, iszero().

    Returns nonzero if \p x is positive or negative zero.

    \note
    On SH4, KallistiOS runs the FPU with denormals flushed to zero (FPSCR.DN = 1),
    so a subnormal \p x compares equal to `0.0f` and this returns nonzero.

    \sa shz_issubnormalf(), shz_fpclassifyf()
*/
SHZ_INLINE int shz_iszerof(float x) SHZ_NOEXCEPT;

/*! Replacement for the <math.h> macro, signbit().

    Returns nonzero if the sign bit of \p x is set, including for `-0.0f`
    and negative NaNs, by reading the bit itself rather than comparing.

    \sa shz_signf()
*/
SHZ_INLINE int shz_signbitf(float x) SHZ_NOEXCEPT;

//! @}

/*! \name  Rounding
    \brief Routines for rounding and manipulating floats.
    @{
 */

/*! Replacement for the <math.h> routine, floorf().

    Returns the closest integral value to \p x, rounded down, as a float.

    \sa ceilf()
*/
SHZ_INLINE float shz_floorf(float x) SHZ_NOEXCEPT;

/*! Replacement for the <math.h> routine, ceilf().

    Returns the closest integral value to \p x, rounded up, as a float.

    \sa floorf()
*/
SHZ_INLINE float shz_ceilf(float x) SHZ_NOEXCEPT;

/*! Replacement for the <math.h> routine, roundf().

    Returns the value of \p x rounded to the nearest integer, as a float.
*/
SHZ_INLINE float shz_roundf(float x) SHZ_NOEXCEPT;

/*! Replacement for the <math.h> routine, truncf().

    Returns the value of \p with its fractional component discarded.
*/
SHZ_INLINE float shz_truncf(float x) SHZ_NOEXCEPT;

/*! Replacement for the <math.h> routine, remainderf().

    Returns the floating-point remainder of \p num divided by \p denom,
    rounded to the nearest integer (as a float).

    \sa shz_fmodf(), shz_remquof(), shz_truncf().
*/
SHZ_INLINE float shz_remainderf(float num, float denom) SHZ_NOEXCEPT;

/*! Replacement for the <math.h> routine, fmodf().

    Returns the floating-point remainder of \p num divided by \p denom,
    rounded towards zero.

    \warning
    This routine does not gracefully handle dividing by zero.

    \sa shz_remainderf()
*/
SHZ_INLINE float shz_fmodf(float num, float denom) SHZ_NOEXCEPT;

/*! Replacement for the <math.h> routine, remquof().

    Returns the floating-point remainder of \p num divided by \p denom,
    rounded to the nearest integer (as a float). \p quot is set to the
    quotient, as an `int`.

    \note
    Standard C only guarantees the sign and the low 3 bits of \p quot. Here
    the whole quotient is returned while its magnitude is below 2^24;
    beyond that it is approximate. Quotients outside the range of an `int`
    saturate on SH4 and are clamped to +/-2^30 on other back-ends.

    \warning
    This routine does not gracefully handle dividing by zero.

    \sa shz_fremquof(), shz_remainderf()
*/
SHZ_INLINE float shz_remquof(float num, float denom, int* quot) SHZ_NOEXCEPT;

/*! Variant of shz_remquof() which returns the quotient as a `float`.

    Returns the floating-point remainder of \p num divided by \p denom,
    rounded to the nearest integer (as a float). \p quot is set to the
    quotient, as an integral `float`, which is not clamped to the range
    of an `int`.

    \warning
    This routine does not gracefully handle dividing by zero.

    \sa shz_remquof(), shz_remainderf()
*/
SHZ_INLINE float shz_fremquof(float num, float denom, float* quot) SHZ_NOEXCEPT;

//! @}

/*! \name  Mapping
    \brief Routines for mapping a number to another range.
    @{
*/

//! Clamps a floating-point value by the given \p min and \p max values.
SHZ_INLINE float shz_clampf(float value, float min, float max) SHZ_NOEXCEPT;

//! Maps a value within the given range \p from to \p to, to be within the range of `0.0f` to `1.0f`. Returns `1.0f` when \p from == \p to.
SHZ_INLINE float shz_normalizef(float current, float from, float to) SHZ_NOEXCEPT;

//! Maps a value within the given range \p from to \p to, to be within the range of `0.0f` to `1.0f` more quickly, provided \p to - \p from is a positive difference.
SHZ_INLINE float shz_normalizef_fsrra(float current, float from, float to) SHZ_NOEXCEPT;

//! Maps a value within the given range \p inputStart to \p inputEnd, to be within the range of \p outputStart to \p outputEnd.
SHZ_INLINE float shz_remapf(float value, float inputStart, float inputEnd, float outputStart, float outputEnd) SHZ_NOEXCEPT;

//! Maps a value within the given range \p inputStart to \p inputEnd, to be within the range of \p outputStart to \p outputEnd more quickly, provided \p inputEnd - \p inputStart is a positive difference.
SHZ_INLINE float shz_remapf_fsrra(float value, float inputStart, float inputEnd, float outputStart, float outputEnd) SHZ_NOEXCEPT;

//! Wraps the given \p value back to be within the range of \p min to \p max.
SHZ_INLINE float shz_wrapf(float value, float min, float max) SHZ_NOEXCEPT;

//! Wraps the given \p value back to be within the range of \p min to \p max more quickly, provided \p max - \p min is a positive difference.
SHZ_INLINE float shz_wrapf_fsrra(float value, float min, float max) SHZ_NOEXCEPT;

//! Returns the fractional part of \p x, equivalent to GLSL `fract()`.
SHZ_INLINE float shz_fractf(float x) SHZ_NOEXCEPT;

/*! Returns -1.0f if \p x < 0, 0.0f if \p x == 0, or 1.0f if \p x > 0.

    Uses fast floating-point comparisons, so `-0.0f` returns `0.0f`. Use
    shz_signbitf() to test the sign bit itself.

    \sa shz_signbitf()
*/
SHZ_INLINE float shz_signf(float x) SHZ_NOEXCEPT;

//! Clamps \p x to the range [0.0f, 1.0f].
SHZ_INLINE float shz_saturatef(float x) SHZ_NOEXCEPT;

//! @}

/*! \name  Miscellaneous
 *  \brief Assorted routines implementing other fp operations.
 *  @{
 */

/*! Replacement for the <math.h> routine, fabsf().

    Returns the absolute value of \p x.
*/
SHZ_INLINE float shz_fabsf(float x) SHZ_NOEXCEPT;

/*! Replacement for the <math.h> routine, copysignf().

    Returns the value of \p x with the sign of \p y.

    \warning When `y == -0.0f`, a positive value is returned.
*/
SHZ_INLINE float shz_copysignf(float x, float y) SHZ_NOEXCEPT;

/*! Replacement for the <math.h> routine, fmaf().

    Returns \p a * \p b + \p c, performing an FP multiply + accumulate operation.
*/
SHZ_INLINE float shz_fmaf(float a, float b, float c) SHZ_NOEXCEPT;

/*! Returns \p value unchanged, hidden from the optimizer.

    Emits no instructions, but prevents the compiler from reassociating
    across \p value or substituting it with a known equivalent, which can
    be used to influence instruction scheduling.
*/
SHZ_INLINE float shz_opaquef(float value) SHZ_NOEXCEPT;

/*! Replacement for the <math.h> routine, fdimf(),

    Returns the positive difference between \p x and \p y or zero if
    y >= x.

    \warning
    Unlike fdimf(), this routine does not handle INF and NAN values.
*/
SHZ_INLINE float shz_fdimf(float x, float y) SHZ_NOEXCEPT;

/*! Replacement for the <math.h> routine, hypotf().

    Returns the hypoteneuse of the right triangle with the given legs.

    \warning
    Unlike hypotf(), this routine has no error or overflow handling.
*/
SHZ_INLINE float shz_hypotf(float x, float y) SHZ_NOEXCEPT;

/*! Replacement for the <math.h> routine, cbrtf().

    Returns the cubed root of \p x, using a fast approximation.
*/
SHZ_INLINE float shz_cbrtf(float x) SHZ_NOEXCEPT;

//! Returns a value that is linearly interpolated between \p a and \p b by the given ratio, \p t.
SHZ_INLINE float shz_lerpf(float a, float b, float t) SHZ_NOEXCEPT;

//! Returns a value that is barycentrically interpolated between \p a, \p b, and \p c using the given barycentric coordinates, \p u and \p v.
SHZ_INLINE float shz_barycentric_lerpf(float a, float b, float c, float u, float v) SHZ_NOEXCEPT;

//! Uses the quadratic formula with the given coefficients to solve for the two roots, returning `true` if any real roots exist, and `false` if the roots are only imaginary.
SHZ_INLINE bool shz_quadratic_roots(float a, float b, float c, float* root1, float* root2) SHZ_NOEXCEPT;

//! Returns a random floating-point number between `0.0f` and `1.0f`, using and updating the given seed.
SHZ_INLINE float shz_randf(int* seed) SHZ_NOEXCEPT;

//! Returns a random floating-point number between \p min and \p max, using and updating the given seed.
SHZ_INLINE float shz_randf_range(int* seed, float min, float max) SHZ_NOEXCEPT;

//! Returns `0.0f` if \p x < \p edge, otherwise `1.0f`.
SHZ_INLINE float shz_stepf(float x, float edge) SHZ_NOEXCEPT;

//! Returns 0.0f at/below edge0, 1.0f at/above edge1, smoothly varying in-between. edge0 must be less than edge1 or result is undefined.
SHZ_INLINE float shz_smoothstepf(float x, float edge0, float edge1) SHZ_NOEXCEPT;

//! Returns 0.0f at/below edge0, 1.0f at/above edge1, smoothly varying in-between. Accepts inverse edges.
SHZ_INLINE float shz_smoothstepf_safe(float x, float edge0, float edge1) SHZ_NOEXCEPT;

//! @}

/*! \name  FSRRA
 *  \brief Routines built around fast reciprocal square root instruction.
 *  @{
 */

//! Calculates 1.0f/sqrtf( \p x), using a fast approximation.
SHZ_INLINE float shz_inv_sqrtf_fsrra(float x) SHZ_NOEXCEPT;

//! Calculates 1.0f/sqrtf( \p x ), using a fast approximation, while safely protecting against division-by-zero.
SHZ_INLINE float shz_inv_sqrtf(float x) SHZ_NOEXCEPT;

//! Returns the fast approximate square root of the given value, \p x.
SHZ_INLINE float shz_sqrtf_fsrra(float x) SHZ_NOEXCEPT;

//! Returns the fast approximate square root of the given value, \p x, using FSRRA, safely returning `0.0f` if \p x == `0.0f`.
SHZ_INLINE float shz_sqrtf_fsrra_safe(float x) SHZ_NOEXCEPT;

//! Returns the fast approximate square root of the given value, \p x, safely returning `0.0f` is \p x == `0.0f`.
SHZ_INLINE float shz_sqrtf(float x) SHZ_NOEXCEPT;

/*! Approximate inverse of a signed number.

    This routine takes approximately the same number of cycles as `1.0f / x` on the SH4
    and is slightly less accurate; however, it can be paired with a full inversion to
    perform the two in parallel.

    \note The vector forms of this routine automatically handle optimal parallelization
          of this operation across multiple lanes.

    \warning No division-by-zero protection: \p x == `0.0f` returns infinity.

    \param  x   The signed number to reciprocate.
    \returns    The approximated value `1.0f / x`.

    \sa shz_invf_fsrra(), shz_vec2_inv(), shz_vec3_inv(), shz_vec4_inv()
*/
SHZ_INLINE float shz_invf(float x) SHZ_NOEXCEPT;

/*! Fast unsigned approximate inverse of a number.

    This routine returns a fast unsigned reciprocal, which is approximately equal
    to `1.0f / fabsf(x)`. It can also be paired with a real floating-point reciprocal
    in the same form with both computing in parallel.

    \note The vector forms of this routine automatically handle optimal parallelization
          of this operation across multiple lanes.

    \warning The result value is always positive, regardless of the sign of \p x.
    \warning No division-by-zero protection: \p x == `0.0f` returns infinity.

    \param  x   The unsigned number to reciprocate.
    \returns    The approximated value `1.0f / fabsf(x)`.

    \sa shz_invf(), shz_vec2_inv_fsrra(), shz_vec3_inv_fsrra(), shz_vec4_inv_fsrra()
*/
SHZ_INLINE float shz_invf_fsrra(float x) SHZ_NOEXCEPT;

/*! Approximate division by a signed denominator.

    With a positive \p denom, this routine takes approximately the same number of cycles
    as a full float division on the SH4; with a negative \p denom, the sign fix-up makes it
    slower, especially when uncached. It can be paired with a real division to perform two
    in parallel. Prefer shz_divf_fsrra() when \p denom is known to be positive, which is
    faster than a full float division.

    \note The vector forms of this routine automatically handle optimal parallelization
          of this operation across multiple lanes.

    \warning No division-by-zero protection: \p denom == `0.0f` returns infinity,
             or NaN when \p num is also `0.0f`.

    \param  num     Numerator to divide into.
    \param  denom   Signed denominoator to divide by.
    \returns        The approximated quotient `num / denom`.

    \sa shz_divf_fsrra(), shz_vec2_divf(), shz_vec3_divf(), shz_vec4_divf()
*/
SHZ_INLINE float shz_divf(float num, float denom) SHZ_NOEXCEPT;

/*! Fast approximate division by an unsigned denominator.

    This routine performs a fast division approximation that takes fewer clock cycles to
    perform than using a regular division operator on two floats.

    \note The vector forms of this routine automatically handle optimal parallelization
          of this operation across multiple lanes.

    \warning The denominator is treated as though it were an unsigned value.
    \warning No division-by-zero protection: \p denom == `0.0f` returns infinity,
             or NaN when \p num is also `0.0f`.

    \param  num     Numerator to divide into.
    \param  denom   Unsigned denominoator to divide by.

    \returns        The approximated quotient `num / fabsf(denom)`.

    \sa shz_divf(), shz_vec2_divf_fsrra(), shz_vec3_divf_fsrra(), shz_vec4_divf_fsrra()
*/
SHZ_INLINE float shz_divf_fsrra(float num, float denom) SHZ_NOEXCEPT;

//! @}

/*! \name  FIPR
 *  \brief Routines built around fast 4D dot product.
 *  \todo  Generalize these with a macro that lets you choose vector FP regs.
 *  @{
 */

//! Takes two sets of 3D vectors as 3 floats and calculates their dot product using an approximation.
SHZ_INLINE float shz_dot6f(float x1, float y1, float z1,
                           float x2, float y2, float z2) SHZ_NOEXCEPT;

//! Takes two sets of 4D vectors as 4 floats and calculates their dot product using an approximation.
SHZ_INLINE float shz_dot8f(float x1, float y1, float z1, float w1,
                           float x2, float y2, float z2, float w2) SHZ_NOEXCEPT;

/*! Takes two sets of 4D vectors as 4 floats and calculates their dot product with the FIPR instruction.

    Unlike shz_dot8f(), which is free to use either FIPR or regular FPU arithmetic, this routine
    is guaranteed to emit a FIPR instruction on SH4, even when its arguments are compile-time
    constants. Other back-ends compute the plain dot product.

    \note FIPR is an approximation, so the result can differ slightly from the exact dot product.

    \sa shz_dot8f()
*/
SHZ_INLINE float shz_fipr(float x1, float y1, float z1, float w1,
                          float x2, float y2, float z2, float w2) SHZ_NOEXCEPT;

//! Takes a 3D vector as 3 floats and calculates its squared magnitude using a fast approximation.
SHZ_INLINE float shz_mag_sqr3f(float x, float y, float z) SHZ_NOEXCEPT;

//! Takes a 4D vector as 4 floats and calculates its squared magnitude using a fast approximation.
SHZ_INLINE float shz_mag_sqr4f(float x, float y, float z, float w) SHZ_NOEXCEPT;

//! @}

/*! \name  Transcendental
    \brief Fast approximations for non-trig transcendental functions.
    @{
*/

/*! Fast approximation for raising 2 to a floating-point power.

    \note Measured maximum relative error: 1.4e-7 (about 2.3 ulp) over the full domain.
           Integral powers are exact.
    \note \p p is clamped to [-126.0f, 127.999f] before evaluation.

    \sa shz_expf(), shz_powf()
*/
SHZ_INLINE float shz_pow2f(float p) SHZ_NOEXCEPT;

/*! Fast approximation for C's powf().

    Computed as shz_pow2f(\p p * shz_log2f(\p x)), so the error of shz_log2f() is scaled
    by \p p and grows with |\p p|.

    \note Measured maximum relative error for \p x in [0.001f, 1000.0f]:

    | \|p\|  | Max relative error |
    |-------|--------------------|
    | 0.25  | 2.3e-7             |
    | 0.5   | 3.3e-7             |
    | 1     | 4.7e-7             |
    | 2     | 8.8e-7             |
    | 3     | 1.9e-6             |
    | 4     | 1.7e-6             |
    | 8     | 3.2e-6             |
    | 16    | 3.6e-6             |

    \note shz_powf(1.0f, \p p) is exactly `1.0f`, and integral powers of powers of two are exact.

    \warning \p x must be positive.

    \sa shz_powif(), shz_pow2f(), shz_log2f()
*/
SHZ_INLINE float shz_powf(float x, float p) SHZ_NOEXCEPT;

/*! Raises \p x to the integer power \p n, using exponentiation by squaring.

    Unlike shz_powf(), this is not an approximation: the result is computed by repeated
    multiplication, taking popcount(|n|) + floor(log2(|n|)) multiplies, plus a single
    division by \p x when \p n is negative.

    When \p n is a compile-time constant, this expands to GCC's optimal multiplication chain
    for that exponent instead.

    \note shz_powif(x, 0) returns 1.0f for every \p x, including 0.0f.
    \note Rounding may differ slightly from multiplying \p x by itself \p n times, or from powf().

    \sa shz_powf()
*/
SHZ_INLINE float shz_powif(float x, int n) SHZ_NOEXCEPT;

/*! Fast approximation of POSIX's pow10f().

    \note Measured maximum relative error: 2.0e-7 (about 3.4 ulp) over the full domain.
    \note \p x is clamped to [-37.92f, 38.53f] before evaluation.

    \sa shz_pow2f(), shz_expf()
*/
SHZ_INLINE float shz_pow10f(float x) SHZ_NOEXCEPT;

/*! Fast approximation for C's log2f().

    \note Measured maximum relative error: 2.3e-7 (about 3.3 ulp) over all positive normal floats.
           Exact powers of two return exact integers.

    \warning \p x must be positive.

    \sa shz_logf(), shz_log10f(), shz_powf()
*/
SHZ_INLINE float shz_log2f(float x) SHZ_NOEXCEPT;

/*! Fast approximation for C's logf().

    \note Measured maximum relative error: 2.7e-7 (about 3.5 ulp) over all positive normal floats.

    \warning \p x must be positive.

    \sa shz_log2f(), shz_log10f()
*/
SHZ_INLINE float shz_logf(float x) SHZ_NOEXCEPT;

/*! Fast approximation for C's log10f().

    \note Measured maximum relative error: 2.9e-7 (about 4.4 ulp) over all positive normal floats.

    \warning \p x must be positive.

    \sa shz_log2f(), shz_logf()
*/
SHZ_INLINE float shz_log10f(float x) SHZ_NOEXCEPT;

/*! Fast approximation for C's expf().

    \note Measured maximum relative error: 1.8e-7 (about 2.9 ulp) over the full domain.
    \note \p p is clamped to [-87.33f, 88.72f] before evaluation.

    \sa shz_pow2f(), shz_expm1f()
*/
SHZ_INLINE float shz_expf(float p) SHZ_NOEXCEPT;

//! Fast approximation for C's expm1f().
SHZ_INLINE float shz_expm1f(float x) SHZ_NOEXCEPT;

//! Fast approximation for C's log1pf().
SHZ_INLINE float shz_log1pf(float x) SHZ_NOEXCEPT;

//! Fast approximation for C's logbf().
SHZ_INLINE float shz_logbf(float x) SHZ_NOEXCEPT;

/*! Replacement for C's ldexpf(), taking a floating-point exponent.

    Multiplies \p x by exactly 2^\p exp, so the result is exact unless it overflows or
    underflows.

    \note \p exp is truncated toward zero, then clamped to [-126, 127].

    \sa shz_scalbnf(), shz_pow2f()
*/
SHZ_INLINE float shz_ldexpf(float x, float exp) SHZ_NOEXCEPT;

/*! Replacement for C's scalbnf(), taking a floating-point exponent.

    \note Identical to shz_ldexpf() when `FLT_RADIX` is 2.

    \sa shz_ldexpf()
*/
SHZ_INLINE float shz_scalbnf(float x, float exp) SHZ_NOEXCEPT;

/*! Fast approximation for C's erff().

    Uses Abramowitz and Stegun's formula 7.1.28, without evaluating an exponential.

    \note Measured maximum absolute error: 1.2e-6. Relative error is larger close to 0,
           where the result itself approaches 0.
*/
SHZ_INLINE float shz_erff(float x) SHZ_NOEXCEPT;

//! @}

#include "inline/shz_scalar.inl.h"

SHZ_DECLS_END

#endif
