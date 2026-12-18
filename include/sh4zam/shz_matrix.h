/*! \file
    \brief   API for operating on MxN matrices within memory.
    \ingroup matrix

    This file provides a collection of routines for manipulating
    MxN matrices which are stored within memory, rather than in
    the XMTRX FP register back-bank.

    Some of these routines are simply loading into the back-bank
    and are performing work there, temporarily. Some of them have
    implementations which have specific optimizations for when the
    matrices are NOT within such registers, which are faster than
    having to go through XMTRX and clobbering the back-bank.

    \author 2025, 2026 Falco Girgis
    \author 2025 Daniel Fairchild

    \copyright MIT License

    \important Do not copy this file or its routines into other projects. Use the
               KOS-ports build or add SH4ZAM as a git submodule. See AGENTS.md.
*/

#ifndef SHZ_MATRIX_H
#define SHZ_MATRIX_H

#include "shz_vector.h"
#include "shz_quat.h"

/*! \defgroup matrix Matrices
    \brief    In-Memory Matrix Manipulation

    These types and their corresponding functions are for working
    with matrices stored within memory, as opposed to being preloaded
    within the XMTRX back-bank of FP registers. Typically this is
    desirable for one-off operations where there is no batching of
    matrix operations, especially when clobbering XMTRX is undesirable.

    For most transform types, this API offers 4 different "versions" of
    the operation. Using translation as an example:
        - shz_mat4x4_init_translation(): **Initializes** the the matrix
          to a given transform, setting the other components to identity.
        - shz_mat4x4_set_translation(): **Sets** only the values
          corresponding to the given transform, leaving the others alone.
        - shz_mat4x4_add_translation(): **Add** transform operation,
          updates only the values corresponding to the given transform based
          on their current values. The matching scaling and rotation calls
          update them multiplicatively instead.
        - shz_mat4x4_translate(): **GL-based** transform operation,
          multiplying and accumulating the given matrix by a matrix which
          has been initialized to the given transform.

    \warning
    Beware that some of these routines clobber the matrix currently loaded
    as the active 4x4 matrix, XMTRX.

    \sa xmtrx
*/

SHZ_DECLS_BEGIN

/*! \cond Forward Declarations */
SHZ_DECLARE_STRUCT_ALIGNED(shz_mat2x2, shz_mat2x2_t, 8);
SHZ_DECLARE_STRUCT_ALIGNED(shz_mat4x4, shz_mat4x4_t, 8);
SHZ_DECLARE_STRUCT        (shz_mat3x3, shz_mat3x3_t);
SHZ_DECLARE_STRUCT        (shz_mat4x3, shz_mat4x3_t);
SHZ_DECLARE_STRUCT        (shz_mat3x4, shz_mat3x4_t);
/*! \endcond */

/*! Structure representing a 4x4 column-major matrix.

    \warning
    This structure MUST be aligned on 8-byte boundaries!
*/
typedef struct SHZ_ALIGNAS(8) shz_mat4x4 {
    union {                     //!< Inner convenience union.
        float      elem[16];        //!< Access the matrix as a 1D array of 16 single-precision floats.
        float      elem2D[4][4];    //!< Access the matrix as a 2D array of 4x4 single-precision floats.
        shz_vec4_t col[4];          //!< Access the matrix as an array of 4 1x4 column vectors.
        struct {                //!< Named column vectors.
            shz_vec4_t left;        //!< Access the first column of the matrix as a 1x4 vector.
            shz_vec4_t up;          //!< Access the second column of the matrix as a 1x4 vector.
            shz_vec4_t forward;     //!< Access the third column of the matrix as a 1x4 vector.
            shz_vec4_t pos;         //!< Access the last column of the matrix as a 1x4 vector.
        };
    };
} shz_mat4x4_t;

//! Alternate shz_mat4x4_t C typedef for those who hate POSIX style.
typedef shz_mat4x4_t shz_mat4x4;

/*! \name  Initialization
    \brief Routines for fully initializing a matrix.
   @{
*/

/*! Initializes the given matrix to the 4x4 identity matrix. */
SHZ_INLINE void shz_mat4x4_init_identity(shz_mat4x4_t* mat) SHZ_NOEXCEPT;

/*! Initializes the given matrix with all 0s for its element values. */
SHZ_INLINE void shz_mat4x4_init_zero(shz_mat4x4_t* mat) SHZ_NOEXCEPT;

/*! Initializes the given matrix with all 1s for its element values. */
SHZ_INLINE void shz_mat4x4_init_one(shz_mat4x4_t* mat) SHZ_NOEXCEPT;

/*! Initializes the given matrix with all elements assigned to the given value. */
SHZ_INLINE void shz_mat4x4_init_fill(shz_mat4x4_t* mat, float value) SHZ_NOEXCEPT;

/*! Initializes the given matrix to a 3D translation matrix with the given coordinates.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_init_translation(shz_mat4x4_t* mat, float x, float y, float z) SHZ_NOEXCEPT;

/*! Initializes the given matrix to a 3D scaling matrix with the given dimensions. */
SHZ_INLINE void shz_mat4x4_init_scale(shz_mat4x4_t* mat, float x, float y, float z) SHZ_NOEXCEPT;

/*! Initializes the given matrix to a 3D rotation matrix by \p xAngle radians over the X-axis.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_init_rotation_x(shz_mat4x4_t* mat, float xAngle) SHZ_NOEXCEPT;

/*! Initializes the given matrix to a 3D rotation matrix by \p yAngle radians over the Y-axis.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_init_rotation_y(shz_mat4x4_t* mat, float yAngle) SHZ_NOEXCEPT;

/*! Initializes the given matrix to a 3D rotation matrix by \p zAngle radians over the Z-axis.

    \warning This routine clobber XMTRX.
*/
SHZ_INLINE void shz_mat4x4_init_rotation_z(shz_mat4x4_t* mat, float zAngle) SHZ_NOEXCEPT;

/*! Initializes the given matrix to a 3D rotation matrix from the intrinsic rotation created by the given Tait-Bryan X-Y-Z angles.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_init_rotation_xyz(shz_mat4x4_t* mat, float xAngle, float yAngle, float zAngle) SHZ_NOEXCEPT;

/*! Initializes the given matrix to a 3D rotation matrix from the intrinsic rotation created by the given Tait-Bryan Z-Y-X angles.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_init_rotation_zyx(shz_mat4x4_t* mat, float zAngle, float yAngle, float xAngle) SHZ_NOEXCEPT;

/*! Initializes the given matrix to a 3D rotation matrix from the intrinsic rotation created by the given Tait-Bryan Z-X-Y angles.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_init_rotation_zxy(shz_mat4x4_t* mat, float zAngle, float xAngle, float yAngle) SHZ_NOEXCEPT;

/*! Initializes the given matrix to a 3D rotation matrix from the intrinsic rotation created by the given Tait-Bryan Y-X-Z angles.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_init_rotation_yxz(shz_mat4x4_t* mat, float yAngle, float xAngle, float zAngle) SHZ_NOEXCEPT;

/*! Initializes the given matrix to a 3D rotation matrix from the intrinsic rotation created by the given Tait-Bryan Y-Z-X angles.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_init_rotation_yzx(shz_mat4x4_t* mat, float yAngle, float zAngle, float xAngle) SHZ_NOEXCEPT;

/*! Equivalent to shz_mat4x4_init_rotation_x(), with a 16-bit binary angle (65536 per turn, the FSCA unit).

    \warning This routine clobbers XMTRX.

    \sa shz_mat4x4_init_rotation_x(), shz_xmtrx_init_rotation_x_u16()
*/
SHZ_INLINE void shz_mat4x4_init_rotation_x_u16(shz_mat4x4_t* mat, uint16_t xAngle) SHZ_NOEXCEPT;

/*! Equivalent to shz_mat4x4_init_rotation_y(), with a 16-bit binary angle.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_init_rotation_y_u16(shz_mat4x4_t* mat, uint16_t yAngle) SHZ_NOEXCEPT;

/*! Equivalent to shz_mat4x4_init_rotation_z(), with a 16-bit binary angle.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_init_rotation_z_u16(shz_mat4x4_t* mat, uint16_t zAngle) SHZ_NOEXCEPT;

/*! Initializes the given matrix to the rotation about the X axis that turns local +Z toward the unit direction (0, \p y, \p z).

    \warning (\p y, \p z) must be unit length.

    \param  mat     The matrix to initialize.
    \param  y       Y component of the unit direction.
    \param  z       Z component of the unit direction.

    \sa shz_xmtrx_init_rotation_x_yz(), shz_mat4x4_rotate_x_yz()
*/
SHZ_INLINE void shz_mat4x4_init_rotation_x_yz(shz_mat4x4_t* mat, float y, float z) SHZ_NOEXCEPT;

/*! Initializes the given matrix to the rotation about the Y axis that turns local +Z toward the unit direction (\p x, 0, \p z).

    \warning (\p x, \p z) must be unit length.

    \param  mat     The matrix to initialize.
    \param  x       X component of the unit direction.
    \param  z       Z component of the unit direction.

    \sa shz_xmtrx_init_rotation_y_xz(), shz_mat4x4_rotate_y_xz()
*/
SHZ_INLINE void shz_mat4x4_init_rotation_y_xz(shz_mat4x4_t* mat, float x, float z) SHZ_NOEXCEPT;

/*! Initializes the given matrix to the rotation about the Z axis that turns local +X toward the unit direction (\p x, \p y, 0).

    \warning (\p x, \p y) must be unit length.

    \param  mat     The matrix to initialize.
    \param  x       X component of the unit direction.
    \param  y       Y component of the unit direction.

    \sa shz_xmtrx_init_rotation_z_xy(), shz_mat4x4_rotate_z_xy()
*/
SHZ_INLINE void shz_mat4x4_init_rotation_z_xy(shz_mat4x4_t* mat, float x, float y) SHZ_NOEXCEPT;

/*! Initializes the given matrix to the rotation about the X axis that turns local +Z toward \p eye, as seen from \p pos.

    \note If \p eye lies on the X axis through \p pos, the facing direction is undefined and
          no rotation is applied, leaving local +Z unrotated.

    \param  mat     The matrix to initialize.
    \param  pos     Position of the billboarded object, used only to compute the direction to \p eye.
    \param  eye     Position to face, such as the camera eye, in the same space as \p pos.

    \sa shz_xmtrx_init_billboard_x(), shz_mat4x4_billboard_x()
*/
SHZ_INLINE void shz_mat4x4_init_billboard_x(shz_mat4x4_t* mat, shz_vec3_t pos, shz_vec3_t eye) SHZ_NOEXCEPT;

/*! Initializes the given matrix to the rotation about the Y axis that turns local +Z toward \p eye, as seen from \p pos.

    \note If \p eye lies on the Y axis through \p pos, the facing direction is undefined and
          no rotation is applied, leaving local +Z unrotated.

    \param  mat     The matrix to initialize.
    \param  pos     Position of the billboarded object, used only to compute the direction to \p eye.
    \param  eye     Position to face, such as the camera eye, in the same space as \p pos.

    \sa shz_xmtrx_init_billboard_y(), shz_mat4x4_billboard_y()
*/
SHZ_INLINE void shz_mat4x4_init_billboard_y(shz_mat4x4_t* mat, shz_vec3_t pos, shz_vec3_t eye) SHZ_NOEXCEPT;

/*! Initializes the given matrix to the rotation about the Z axis that turns local +X toward \p eye, as seen from \p pos.

    \note If \p eye lies on the Z axis through \p pos, the facing direction is undefined and
          no rotation is applied, leaving local +X unrotated.

    \param  mat     The matrix to initialize.
    \param  pos     Position of the billboarded object, used only to compute the direction to \p eye.
    \param  eye     Position to face, such as the camera eye, in the same space as \p pos.

    \sa shz_xmtrx_init_billboard_z(), shz_mat4x4_billboard_z()
*/
SHZ_INLINE void shz_mat4x4_init_billboard_z(shz_mat4x4_t* mat, shz_vec3_t pos, shz_vec3_t eye) SHZ_NOEXCEPT;

/*! Equivalent to shz_mat4x4_init_rotation_xyz(), with 16-bit binary angles.

    \warning This routine clobbers XMTRX.

    \sa shz_mat4x4_init_rotation_xyz(), shz_xmtrx_init_rotation_xyz_u16()
*/
SHZ_INLINE void shz_mat4x4_init_rotation_xyz_u16(shz_mat4x4_t* mat, uint16_t xAngle, uint16_t yAngle, uint16_t zAngle) SHZ_NOEXCEPT;

/*! Equivalent to shz_mat4x4_init_rotation_zyx(), with 16-bit binary angles.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_init_rotation_zyx_u16(shz_mat4x4_t* mat, uint16_t zAngle, uint16_t yAngle, uint16_t xAngle) SHZ_NOEXCEPT;

/*! Equivalent to shz_mat4x4_init_rotation_zxy(), with 16-bit binary angles.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_init_rotation_zxy_u16(shz_mat4x4_t* mat, uint16_t zAngle, uint16_t xAngle, uint16_t yAngle) SHZ_NOEXCEPT;

/*! Equivalent to shz_mat4x4_init_rotation_yxz(), with 16-bit binary angles.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_init_rotation_yxz_u16(shz_mat4x4_t* mat, uint16_t yAngle, uint16_t xAngle, uint16_t zAngle) SHZ_NOEXCEPT;

/*! Equivalent to shz_mat4x4_init_rotation_yzx(), with 16-bit binary angles.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_init_rotation_yzx_u16(shz_mat4x4_t* mat, uint16_t yAngle, uint16_t zAngle, uint16_t xAngle) SHZ_NOEXCEPT;

/*! Initializes the given 4x4 matrix to a 3D rotation matrix of \p angle radians about the vector with the given components.

    \note This routine works similarly to glRotatef() applied to an identitiy matrix. The given
          axis will automatically be normalized internally.

    \warning This routine clobbers XMTRX.

    \sa shz_mat4x4_init_rotation_dir()
*/
SHZ_INLINE void shz_mat4x4_init_rotation(shz_mat4x4_t* mat, float radians, float xAxis, float yAxis, float zAxis) SHZ_NOEXCEPT;

/*! Initializes the given 4x4 matrix to contain a 3D rotation matrix of \p angle radians about the given direction.

    This is a faster version of shz_mat4x4_init_rotation() or glRotatef() which requires being passed a unit vector
    for the rotation axis.

    \warning The vector components representing the axis of rotation must be prenormalized!

    \sa shz_mat4x4_init_rotation()
*/
SHZ_INLINE void shz_mat4x4_init_rotation_dir(shz_mat4x4_t* mat, float angle, float x, float y, float z) SHZ_NOEXCEPT;

/*! Initializes the given matrix to a 3D rotation matrix with its orientation given by a quaternion.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_init_rotation_quat(shz_mat4x4_t* m, shz_quat_t q) SHZ_NOEXCEPT;

/*! Initializes the given matrix to a diagonal matrix with the given 4 values. */
SHZ_INLINE void shz_mat4x4_init_diagonal(shz_mat4x4_t* mat, float x, float y, float z, float w) SHZ_NOEXCEPT;

/*! Initializes the given matrix to an upper triangular matrix whose nonzero entries have the given value.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_init_upper_triangular(shz_mat4x4_t* mat, float col1, shz_vec2_t col2, shz_vec3_t col3, shz_vec4_t col4) SHZ_NOEXCEPT;

/*! Initializes the given matrix to a lower triangular matrix whose nonzero entries have the given value.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_init_lower_triangular(shz_mat4x4_t* mat, shz_vec4_t col1, shz_vec3_t col2, shz_vec2_t col3, float col4) SHZ_NOEXCEPT;

/*! Initializes the given matrix to be the symmetric skew of the given 3D vector components.

    \note
    This can be useful for batching the cross-product operation against a constant vector.
    For one-offs, prefer shz_vec3_cross().

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_init_symmetric_skew(shz_mat4x4_t* mat, float x, float y, float z) SHZ_NOEXCEPT;

/*! Initializes the given matrix to be the result from taking the outer product of the two given 4D vectors.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_init_outer_product(shz_mat4x4_t* mat, shz_vec4_t v1, shz_vec4_t v2) SHZ_NOEXCEPT;

/*! Initializes the matrix to to a permutation matrix, which reorders the components of transformed vectors to be in WXYZ order.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_init_permutation_wxyz(shz_mat4x4_t* mat) SHZ_NOEXCEPT;

/*! Initializes the matrix to to a permutation matrix, which reorders the components of transformed vectors to be in YZWX order.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_init_permutation_yzwx(shz_mat4x4_t* mat) SHZ_NOEXCEPT;

/*! Initializes the given matrix to the viewport matrix with the given dimenions.

    \sa This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_init_screen(shz_mat4x4_t* mat, float width, float height) SHZ_NOEXCEPT;

/*! Initializes the given matrix to a "lookAt" view matrix.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_init_lookat(shz_mat4x4_t* mat, shz_vec3_t eye, shz_vec3_t center, shz_vec3_t up) SHZ_NOEXCEPT;

/*! Initializes the given matrix to an orthographic projection matrix.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_init_ortho(shz_mat4x4_t* mat, float left, float right, float bottom, float top, float znear, float zfar) SHZ_NOEXCEPT;

/*! Initializes the given matrix to a frustum projection matrix.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_init_frustum(shz_mat4x4_t* mat, float left, float right, float bottom, float top, float znear, float zfar) SHZ_NOEXCEPT;

/*! Initializes the given matrix to a perspective projection matrix.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_init_perspective(shz_mat4x4_t* mat, float fov, float aspect, float znear) SHZ_NOEXCEPT;

//! @}


/*! \name  Decomposition
    \brief Routines for decomposing a matrix into its constituent transforms.
    @{
*/

/*! Decomposes a 4x4 transform matrix into translation, rotation, and scale.

    \note    Any output pointer may be NULL to skip that component.
    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_decompose(const shz_mat4x4_t* mat,
                                           shz_vec3_t*   translation,
                                           shz_quat_t*   rotation,
                                           shz_vec3_t*   scale) SHZ_NOEXCEPT;

//! @}

/*! \name Getting
    \brief Routines for getting specific values within a matrix.
    @{
*/

//! Extracts the \p row index as a 4D row vector from the given matrix.
SHZ_INLINE shz_vec4_t shz_mat4x4_row(const shz_mat4x4_t* mat, size_t row) SHZ_NOEXCEPT;

//! Extracts the \p col index as a 4D column vector from the given matrix.
SHZ_INLINE shz_vec4_t shz_mat4x4_col(const shz_mat4x4_t* mat, size_t col) SHZ_NOEXCEPT;

//! Returns the translational components from the 4th column as a 3D vector.
SHZ_INLINE shz_vec3_t shz_mat4x4_get_translation(const shz_mat4x4_t* mat) SHZ_NOEXCEPT;

/*! Exracts the 3D scale factors from the given 4x4 matrix.

    \warning This routine assumes \p mat is a standard TRS-style transform matrix,
             without shearing or reflection.
*/
SHZ_INLINE shz_vec3_t shz_mat4x4_get_scale(const shz_mat4x4_t* mat) SHZ_NOEXCEPT;

/*! Extracts the angle-axis rotational component from the given 4x4 matrix.

    \param  mat         Source 4x4 matrix.
    \param  radians     Pointer for returning the angle in radians.
    \param  axis        Pointer for returning the 3D axis of rotation.
*/
SHZ_INLINE void shz_mat4x4_get_rotation(const shz_mat4x4_t* mat, float* radians, shz_vec3_t* axis) SHZ_NOEXCEPT;

/*! Extracts the rotational component of the given 4x4 matrix as a quaternion.

    \warning The upper 3x3 must be a pure rotation, without scaling, shearing, or reflection.

    \sa shz_xmtrx_get_rotation_quat(), shz_mat4x4_init_rotation_quat()
*/
SHZ_INLINE shz_quat_t shz_mat4x4_get_rotation_quat(const shz_mat4x4_t* mat) SHZ_NOEXCEPT;

/*! Extracts the Tait-Bryan X-Y-Z angles, in radians, from the rotation in the given 4x4 matrix.

    This is the inverse of shz_mat4x4_init_rotation_xyz(): each component of the returned vector holds the angle about that axis,
    so passing them back as `shz_mat4x4_init_rotation_xyz(mat, angles.x, angles.y, angles.z)` reproduces the rotation.

    The Y angle is returned within [-pi/2, pi/2], and the other two within [-pi, pi].
    At gimbal lock, where the Y angle is +/-pi/2, the Z angle is returned as 0
    and the full remaining rotation is assigned to the other axis.

    \warning The upper 3x3 must be a pure rotation, without scaling, shearing, or reflection.

    \sa shz_mat4x4_init_rotation_xyz(), shz_quat_to_angles_xyz(), shz_xmtrx_get_rotation_xyz()
*/
SHZ_INLINE shz_vec3_t shz_mat4x4_get_rotation_xyz(const shz_mat4x4_t* mat) SHZ_NOEXCEPT;

/*! Extracts the Tait-Bryan Z-Y-X angles, in radians, from the rotation in the given 4x4 matrix.

    This is the inverse of shz_mat4x4_init_rotation_zyx(): each component of the returned vector holds the angle about that axis,
    so passing them back as `shz_mat4x4_init_rotation_zyx(mat, angles.z, angles.y, angles.x)` reproduces the rotation.

    The Y angle is returned within [-pi/2, pi/2], and the other two within [-pi, pi].
    At gimbal lock, where the Y angle is +/-pi/2, the X angle is returned as 0
    and the full remaining rotation is assigned to the other axis.

    \warning The upper 3x3 must be a pure rotation, without scaling, shearing, or reflection.

    \sa shz_mat4x4_init_rotation_zyx(), shz_quat_to_angles_zyx(), shz_xmtrx_get_rotation_zyx()
*/
SHZ_INLINE shz_vec3_t shz_mat4x4_get_rotation_zyx(const shz_mat4x4_t* mat) SHZ_NOEXCEPT;

/*! Extracts the Tait-Bryan Z-X-Y angles, in radians, from the rotation in the given 4x4 matrix.

    This is the inverse of shz_mat4x4_init_rotation_zxy(): each component of the returned vector holds the angle about that axis,
    so passing them back as `shz_mat4x4_init_rotation_zxy(mat, angles.z, angles.x, angles.y)` reproduces the rotation.

    The X angle is returned within [-pi/2, pi/2], and the other two within [-pi, pi].
    At gimbal lock, where the X angle is +/-pi/2, the Y angle is returned as 0
    and the full remaining rotation is assigned to the other axis.

    \warning The upper 3x3 must be a pure rotation, without scaling, shearing, or reflection.

    \sa shz_mat4x4_init_rotation_zxy(), shz_quat_to_angles_zxy(), shz_xmtrx_get_rotation_zxy()
*/
SHZ_INLINE shz_vec3_t shz_mat4x4_get_rotation_zxy(const shz_mat4x4_t* mat) SHZ_NOEXCEPT;

/*! Extracts the Tait-Bryan Y-X-Z angles, in radians, from the rotation in the given 4x4 matrix.

    This is the inverse of shz_mat4x4_init_rotation_yxz(): each component of the returned vector holds the angle about that axis,
    so passing them back as `shz_mat4x4_init_rotation_yxz(mat, angles.y, angles.x, angles.z)` reproduces the rotation.

    The X angle is returned within [-pi/2, pi/2], and the other two within [-pi, pi].
    At gimbal lock, where the X angle is +/-pi/2, the Z angle is returned as 0
    and the full remaining rotation is assigned to the other axis.

    \warning The upper 3x3 must be a pure rotation, without scaling, shearing, or reflection.

    \sa shz_mat4x4_init_rotation_yxz(), shz_quat_to_angles_yxz(), shz_xmtrx_get_rotation_yxz()
*/
SHZ_INLINE shz_vec3_t shz_mat4x4_get_rotation_yxz(const shz_mat4x4_t* mat) SHZ_NOEXCEPT;

/*! Extracts the Tait-Bryan Y-Z-X angles, in radians, from the rotation in the given 4x4 matrix.

    This is the inverse of shz_mat4x4_init_rotation_yzx(): each component of the returned vector holds the angle about that axis,
    so passing them back as `shz_mat4x4_init_rotation_yzx(mat, angles.y, angles.z, angles.x)` reproduces the rotation.

    The Z angle is returned within [-pi/2, pi/2], and the other two within [-pi, pi].
    At gimbal lock, where the Z angle is +/-pi/2, the X angle is returned as 0
    and the full remaining rotation is assigned to the other axis.

    \warning The upper 3x3 must be a pure rotation, without scaling, shearing, or reflection.

    \sa shz_mat4x4_init_rotation_yzx(), shz_quat_to_angles_yzx(), shz_xmtrx_get_rotation_yzx()
*/
SHZ_INLINE shz_vec3_t shz_mat4x4_get_rotation_yzx(const shz_mat4x4_t* mat) SHZ_NOEXCEPT;

//! Returns the determinant of the given 4x4 matrix.
SHZ_INLINE float shz_mat4x4_determinant(const shz_mat4x4_t* mat) SHZ_NOEXCEPT;

//! Returns the trace of the given 4x4 matrix.
SHZ_INLINE float shz_mat4x4_trace(const shz_mat4x4_t* mat) SHZ_NOEXCEPT;

//! Extracts the top-left 3x3 of the given 4D matrix.
SHZ_INLINE void shz_mat4x4_3x3(const shz_mat4x4_t* mat4, shz_mat3x3_t* mat3) SHZ_NOEXCEPT;

/*! Extracts the top-left 3x3 of the given 4x4 matrix and computes its adjugate.

    \sa shz_mat3x3_adjugate(), shz_mat4x4_inverse_3x3()
*/
SHZ_INLINE void shz_mat4x4_adjugate_3x3(const shz_mat4x4_t* mat4, shz_mat3x3_t* adjmat3) SHZ_NOEXCEPT;

//! Extracts and inverts the top-level 3x3 (which may be scaled) of the given 4x4 matrix.
SHZ_INLINE void shz_mat4x4_inverse_3x3(const shz_mat4x4_t* mat4, shz_mat3x3_t* invmat3) SHZ_NOEXCEPT;

//! Returns the determinant of the given 4x4 matrix's internal top-level 3x3 matrix.
SHZ_INLINE float shz_mat4x4_determinant_3x3(const shz_mat4x4_t* mat) SHZ_NOEXCEPT;

//! @}

/*! \name Setting
    \brief Routines for setting specific values within a matrix
    @{
*/

//! Sets the values of \p mat at the given \p row to those of the 4D vector, \p vec.
SHZ_INLINE void shz_mat4x4_set_row(shz_mat4x4_t* mat, size_t row, shz_vec4_t vec) SHZ_NOEXCEPT;

//! Sets the values of \p mat at the given \p col to those of the 4D vector, \p vec.
SHZ_INLINE void shz_mat4x4_set_col(shz_mat4x4_t* mat, size_t col, shz_vec4_t vec) SHZ_NOEXCEPT;

//! Swaps the 4D row vectors located at \p row1 and \p row2 within \p mat.
SHZ_INLINE void shz_mat4x4_swap_rows(shz_mat4x4_t* mat, size_t row1, size_t row2) SHZ_NOEXCEPT;

//! Swaps the 4D column vectors located at \p col1 and \p col2 within \p mat.
SHZ_INLINE void shz_mat4x4_swap_cols(shz_mat4x4_t* mat, size_t col1, size_t col2) SHZ_NOEXCEPT;

//! Assigns only the 3D translation-related elements of the given matrix to the given values.
SHZ_INLINE void shz_mat4x4_set_translation(shz_mat4x4_t* mat, float x, float y, float z) SHZ_NOEXCEPT;

//! Assigns only the 3D scale-related elements of the given matrix to the given values.
SHZ_INLINE void shz_mat4x4_set_scale(shz_mat4x4_t* mat, float x, float y, float z) SHZ_NOEXCEPT;

//! Sets just the rotational component of the matrix to the orientation given by a quaternion, keeping the other elements in-tact.
SHZ_INLINE void shz_mat4x4_set_rotation_quat(shz_mat4x4_t* m, shz_quat_t q) SHZ_NOEXCEPT;

//! Assigns only the 4 elements along the diagonal of the given matrix to the given values.
SHZ_INLINE void shz_mat4x4_set_diagonal(shz_mat4x4_t* mat, float x, float y, float z, float w) SHZ_NOEXCEPT;

//! @}

/*! \name  Applying
    \brief Routines for multiplying and accumulating onto the given matrix.
    @{
*/

/*! Multiplies and accumulates the \p src 4x4 matrix onto the \p dst 4x4 matrix.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_apply(shz_mat4x4_t* dst, const shz_mat4x4_t* src) SHZ_NOEXCEPT;

/*! Multiplies and accumulates the unaligned \p src 4x4 matrix onto the \p dst 4x4 matrix.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_apply_unaligned(shz_mat4x4_t* dst, const float src[16]) SHZ_NOEXCEPT;

/*! Multiplies and accumulates the transposed \p src 4x4 matrix onto the \p dst 4x4 matrix.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_apply_transpose(shz_mat4x4_t* dst, const shz_mat4x4_t* src) SHZ_NOEXCEPT;

/*! Multiplies and accumulates the transposed unaligned \p src 4x4 matrix onto the \p dst 4x4 matrix.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_apply_transpose_unaligned(shz_mat4x4_t* dst, const float src[16]) SHZ_NOEXCEPT;

/*! Adds the given 3D vector components to the translational values of the given matrix.

    \note This routine does not use XMTRX.
*/
SHZ_INLINE void shz_mat4x4_add_translation(shz_mat4x4_t* mat, float x, float y, float z) SHZ_NOEXCEPT;

//! Multiplies and accumulates the scale-related elements of the given matrix by the given 3D components.
SHZ_INLINE void shz_mat4x4_scale_3x3(shz_mat4x4_t* mat, float x, float y, float z) SHZ_NOEXCEPT;

/*! Multiplies and accumulates the given matrix with a rotation matrix whose orientation is given by a quaternion.

    \note This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_rotate_quat(shz_mat4x4_t* m, shz_quat_t q) SHZ_NOEXCEPT;

/*! Applies the 3D "lookAt" matrix constructed with the given vector components onto the given matrix.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_lookat(shz_mat4x4_t* m, shz_vec3_t pos, shz_vec3_t target, shz_vec3_t up) SHZ_NOEXCEPT;

/*! Multiplies and accumulates the ortho matrix constructed from the given values onto the given matrix.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_ortho(shz_mat4x4_t* m, float left, float right, float bottom, float top, float znear, float zfar) SHZ_NOEXCEPT;

/*! Multiplies and accumulates the frustum matrix constructed from the given values onto the given matrix.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_frustum(shz_mat4x4_t* m, float left, float right, float bottom, float top, float znear, float zfar) SHZ_NOEXCEPT;

/*! Multiplies and accumulates the perspective matrix constructed from the given values onto the given matrix.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_perspective(shz_mat4x4_t* m, float fov, float aspect, float znear) SHZ_NOEXCEPT;

/*! Multiplies and accumulates the viewport matrix created with the given components ont othe given matrix.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_screen(shz_mat4x4_t* m, float width, float height) SHZ_NOEXCEPT;

/*! Multiplies and accumulates the given matrix with a symmetric skew matrix formed from the given 3D vector components.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_skew_symmetric(shz_mat4x4_t* mat, float x, float y, float z) SHZ_NOEXCEPT;

/*! Multiplies and accumulates a permutation matrix, which reorders the components of transformed vectors to be in WXYZ order.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_permute_wxyz(shz_mat4x4_t* mat) SHZ_NOEXCEPT;

/*! Multiplies and accumulates a permutation matrix, which reorders the components of transformed vectors to be in YZWX order.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_permute_yzwx(shz_mat4x4_t* mat) SHZ_NOEXCEPT;

/*! Multiplies and accumulates a permutation matrix, which reorders the components of transformed vectors to be in WZYX order.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_permute_wzyx(shz_mat4x4_t* mat) SHZ_NOEXCEPT;

/*! Multiplies and accumulates the given matrix onto itself.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_apply_self(shz_mat4x4_t* mat) SHZ_NOEXCEPT;

//! @}

/*! \name  GL Transformations
    \brief OpenGL-style 4x4 matrix transforms.
    @{
*/

/*! Multiplies and accumulates \p mat by a 3D translation matrix with the given components.

    \note glTranslatef() equivalent.
*/
SHZ_INLINE void shz_mat4x4_translate(shz_mat4x4_t* mat, float x, float y, float z) SHZ_NOEXCEPT;

/*! Multiplies and accumulates \p mat by a 3D scaling matrix with the given components.

    \note glScalef() equivalent.
*/
SHZ_INLINE void shz_mat4x4_scale(shz_mat4x4_t* mat, float x, float y, float z) SHZ_NOEXCEPT;

/*! Multiplies and accumulates \p mat by a 3D rotation matrix about the X axis.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_rotate_x(shz_mat4x4_t* mat, float radians) SHZ_NOEXCEPT;

/*! Multiplies and accumulates \p mat by a 3D rotation matrix about the Y axis.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_rotate_y(shz_mat4x4_t* mat, float radians) SHZ_NOEXCEPT;

/*! Multiplies and accumulates \p mat by a 3D rotation matrix about the Z axis.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_rotate_z(shz_mat4x4_t* mat, float radians) SHZ_NOEXCEPT;

/*! Multiplies and accumulates \p mat by 3D rotation matrices about the X then Y then Z axes.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_rotate_xyz(shz_mat4x4_t* mat, float xRadians, float yRadians, float zRadians) SHZ_NOEXCEPT;

/*! Multiplies and accumulates \p mat by 3D rotation matrices about the Z then Y then X axes.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_rotate_zyx(shz_mat4x4_t* mat, float zRadians, float yRadians, float xRadians) SHZ_NOEXCEPT;

/*! Multiplies and accumulates \p mat by 3D rotation matrices about the Z then X then Y axes.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_rotate_zxy(shz_mat4x4_t* mat, float zRadians, float xRadians, float yRadians) SHZ_NOEXCEPT;

/*! Multiplies and accumulates \p mat by 3D rotation matrices about the Y then X then Z axes.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_rotate_yxz(shz_mat4x4_t* mat, float yRadians, float xRadians, float zRadians) SHZ_NOEXCEPT;

/*! Multiplies and accumulates \p mat by 3D rotation matrices about the Y then Z then X axes.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_rotate_yzx(shz_mat4x4_t* mat, float yRadians, float zRadians, float xRadians) SHZ_NOEXCEPT;

/*! Equivalent to shz_mat4x4_rotate_x(), with a 16-bit binary angle (65536 per turn, the FSCA unit).

    \warning This routine clobbers XMTRX.

    \sa shz_mat4x4_rotate_x(), shz_xmtrx_rotate_x_u16()
*/
SHZ_INLINE void shz_mat4x4_rotate_x_u16(shz_mat4x4_t* mat, uint16_t radians16) SHZ_NOEXCEPT;

/*! Equivalent to shz_mat4x4_rotate_y(), with a 16-bit binary angle.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_rotate_y_u16(shz_mat4x4_t* mat, uint16_t radians16) SHZ_NOEXCEPT;

/*! Equivalent to shz_mat4x4_rotate_z(), with a 16-bit binary angle.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_rotate_z_u16(shz_mat4x4_t* mat, uint16_t radians16) SHZ_NOEXCEPT;

/*! Multiplies and accumulates \p mat by the rotation about the X axis that turns local +Z toward the unit direction (0, \p y, \p z).

    \warning (\p y, \p z) must be unit length.
    \warning This routine clobbers XMTRX.

    \param  mat     The matrix to accumulate into.
    \param  y       Y component of the unit direction.
    \param  z       Z component of the unit direction.

    \sa shz_xmtrx_rotate_x_yz(), shz_mat4x4_init_rotation_x_yz()
*/
SHZ_INLINE void shz_mat4x4_rotate_x_yz(shz_mat4x4_t* mat, float y, float z) SHZ_NOEXCEPT;

/*! Multiplies and accumulates \p mat by the rotation about the Y axis that turns local +Z toward the unit direction (\p x, 0, \p z).

    \warning (\p x, \p z) must be unit length.
    \warning This routine clobbers XMTRX.

    \param  mat     The matrix to accumulate into.
    \param  x       X component of the unit direction.
    \param  z       Z component of the unit direction.

    \sa shz_xmtrx_rotate_y_xz(), shz_mat4x4_init_rotation_y_xz()
*/
SHZ_INLINE void shz_mat4x4_rotate_y_xz(shz_mat4x4_t* mat, float x, float z) SHZ_NOEXCEPT;

/*! Multiplies and accumulates \p mat by the rotation about the Z axis that turns local +X toward the unit direction (\p x, \p y, 0).

    \warning (\p x, \p y) must be unit length.
    \warning This routine clobbers XMTRX.

    \param  mat     The matrix to accumulate into.
    \param  x       X component of the unit direction.
    \param  y       Y component of the unit direction.

    \sa shz_xmtrx_rotate_z_xy(), shz_mat4x4_init_rotation_z_xy()
*/
SHZ_INLINE void shz_mat4x4_rotate_z_xy(shz_mat4x4_t* mat, float x, float y) SHZ_NOEXCEPT;

/*! Multiplies and accumulates \p mat by the rotation about the X axis that turns local +Z toward \p eye, as seen from \p pos.

    \note If \p eye lies on the X axis through \p pos, the facing direction is undefined and
          no rotation is applied.
    \warning This routine clobbers XMTRX.

    \param  mat     The matrix to accumulate into.
    \param  pos     Position of the billboarded object, used only to compute the direction to \p eye.
    \param  eye     Position to face, such as the camera eye, in the same space as \p pos.

    \sa shz_xmtrx_billboard_x(), shz_mat4x4_init_billboard_x()
*/
SHZ_INLINE void shz_mat4x4_billboard_x(shz_mat4x4_t* mat, shz_vec3_t pos, shz_vec3_t eye) SHZ_NOEXCEPT;

/*! Multiplies and accumulates \p mat by the rotation about the Y axis that turns local +Z toward \p eye, as seen from \p pos.

    \note If \p eye lies on the Y axis through \p pos, the facing direction is undefined and
          no rotation is applied.
    \warning This routine clobbers XMTRX.

    \param  mat     The matrix to accumulate into.
    \param  pos     Position of the billboarded object, used only to compute the direction to \p eye.
    \param  eye     Position to face, such as the camera eye, in the same space as \p pos.

    \sa shz_xmtrx_billboard_y(), shz_mat4x4_init_billboard_y()
*/
SHZ_INLINE void shz_mat4x4_billboard_y(shz_mat4x4_t* mat, shz_vec3_t pos, shz_vec3_t eye) SHZ_NOEXCEPT;

/*! Multiplies and accumulates \p mat by the rotation about the Z axis that turns local +X toward \p eye, as seen from \p pos.

    \note If \p eye lies on the Z axis through \p pos, the facing direction is undefined and
          no rotation is applied.
    \warning This routine clobbers XMTRX.

    \param  mat     The matrix to accumulate into.
    \param  pos     Position of the billboarded object, used only to compute the direction to \p eye.
    \param  eye     Position to face, such as the camera eye, in the same space as \p pos.

    \sa shz_xmtrx_billboard_z(), shz_mat4x4_init_billboard_z()
*/
SHZ_INLINE void shz_mat4x4_billboard_z(shz_mat4x4_t* mat, shz_vec3_t pos, shz_vec3_t eye) SHZ_NOEXCEPT;

/*! Equivalent to shz_mat4x4_rotate_xyz(), with 16-bit binary angles.

    \warning This routine clobbers XMTRX.

    \sa shz_mat4x4_rotate_xyz(), shz_xmtrx_rotate_xyz_u16()
*/
SHZ_INLINE void shz_mat4x4_rotate_xyz_u16(shz_mat4x4_t* mat, uint16_t xAngle, uint16_t yAngle, uint16_t zAngle) SHZ_NOEXCEPT;

/*! Equivalent to shz_mat4x4_rotate_zyx(), with 16-bit binary angles.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_rotate_zyx_u16(shz_mat4x4_t* mat, uint16_t zAngle, uint16_t yAngle, uint16_t xAngle) SHZ_NOEXCEPT;

/*! Equivalent to shz_mat4x4_rotate_zxy(), with 16-bit binary angles.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_rotate_zxy_u16(shz_mat4x4_t* mat, uint16_t zAngle, uint16_t xAngle, uint16_t yAngle) SHZ_NOEXCEPT;

/*! Equivalent to shz_mat4x4_rotate_yxz(), with 16-bit binary angles.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_rotate_yxz_u16(shz_mat4x4_t* mat, uint16_t yAngle, uint16_t xAngle, uint16_t zAngle) SHZ_NOEXCEPT;

/*! Equivalent to shz_mat4x4_rotate_yzx(), with 16-bit binary angles.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_rotate_yzx_u16(shz_mat4x4_t* mat, uint16_t yAngle, uint16_t zAngle, uint16_t xAngle) SHZ_NOEXCEPT;

/*! Multiplies \p mat by a 3D rotation matrix about an arbitrary axis.

    Constructs a 4x4 rotation matrix of \p radians about the axis with the given
    components, RIGHT multiplying it into \p mat. This rotates within the local
    frame of \p mat, about its own origin, leaving its translation column unmodified.

    The axis does not need to be normalized.

    \note
    This is the equivalent of glRotatef().

    \warning This routine clobbers XMTRX.

    \param mat         The matrix to rotate in-place.
    \param radians     Angle of rotation, in radians.
    \param xAxis       X component of the axis of rotation.
    \param yAxis       Y component of the axis of rotation.
    \param zAxis       Z component of the axis of rotation.

    \sa shz_xmtrx_rotate(), shz_mat4x4_rotate_dir()
*/
SHZ_INLINE void shz_mat4x4_rotate(shz_mat4x4_t* mat, float radians, float xAxis, float yAxis, float zAxis) SHZ_NOEXCEPT;

/*! Multiplies \p mat by a 3D rotation matrix about a prenormalized axis.

    This is a faster version of shz_mat4x4_rotate() which skips normalizing the
    axis of rotation. Constructs a 4x4 rotation matrix of \p radians about the
    given axis, RIGHT multiplying it into \p mat, leaving its translation column
    unmodified.

    \warning The vector components representing the axis of rotation must be prenormalized!
    \warning This routine clobbers XMTRX.

    \param mat         The matrix to rotate in-place.
    \param radians     Angle of rotation, in radians.
    \param x           X component of the unit axis of rotation.
    \param y           Y component of the unit axis of rotation.
    \param z           Z component of the unit axis of rotation.

    \sa shz_mat4x4_rotate(), shz_mat4x4_init_rotation_dir(), shz_xmtrx_rotate_dir()
*/
SHZ_INLINE void shz_mat4x4_rotate_dir(shz_mat4x4_t* mat, float radians, float x, float y, float z) SHZ_NOEXCEPT;

/*! Equivalent to shz_mat4x4_rotate(), with a 16-bit binary angle (65536 per turn, the FSCA unit).

    For games whose orientations are stored as 16-bit angles. Signed 16-bit angles can be passed
    as they are. The angle goes to FSCA as given, where shz_mat4x4_rotate() scales radians back
    to this unit and truncates with FTRC, which can land one unit short. The axis does not need
    to be normalized.

    \warning This routine clobbers XMTRX.

    \param mat         The matrix to rotate in-place.
    \param radians16   Angle of rotation, as a 16-bit binary angle.
    \param xAxis       X component of the axis of rotation.
    \param yAxis       Y component of the axis of rotation.
    \param zAxis       Z component of the axis of rotation.

    \sa shz_mat4x4_rotate(), shz_mat4x4_rotate_dir_u16(), shz_xmtrx_rotate_u16()
*/
SHZ_INLINE void shz_mat4x4_rotate_u16(shz_mat4x4_t* mat, uint16_t radians16, float xAxis, float yAxis, float zAxis) SHZ_NOEXCEPT;

/*! Equivalent to shz_mat4x4_rotate_dir(), with a 16-bit binary angle.

    \warning The vector components representing the axis of rotation must be prenormalized!
    \warning This routine clobbers XMTRX.

    \param mat         The matrix to rotate in-place.
    \param radians16   Angle of rotation, as a 16-bit binary angle.
    \param x           X component of the unit axis of rotation.
    \param y           Y component of the unit axis of rotation.
    \param z           Z component of the unit axis of rotation.

    \sa shz_mat4x4_rotate_dir(), shz_mat4x4_rotate_u16(), shz_xmtrx_rotate_dir_u16()
*/
SHZ_INLINE void shz_mat4x4_rotate_dir_u16(shz_mat4x4_t* mat, uint16_t radians16, float x, float y, float z) SHZ_NOEXCEPT;

//!@}

/*! \name  Reverse GL Transformations
    \brief Pre-multiplication variants of OpenGL-style 4x4 matrix transforms.
    @{
*/

/*! Pre-multiplies and accumulates the given matrix onto the 3D translation matrix with the given components.

    \warning This routin clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_translate_reverse(shz_mat4x4_t* mat, float x, float y, float z) SHZ_NOEXCEPT;

/*! Pre-multiplies and accumulates the given matrix onto the 3D scaling matrix with the given components.

    \warning This routine clobbers XMTRX
*/
SHZ_INLINE void shz_mat4x4_scale_reverse(shz_mat4x4_t* mat, float x, float y, float z) SHZ_NOEXCEPT;

//! @}

/*! \name  Transforming
    \brief Routines for transforming vectors and points by a matrix.
    @{
*/

/*! Multiplies \p lhs by \p rhs, storing the result in \p mat and preserving XMTRX.

    \sa shz_xmtrx_load_apply_store_4x4()
*/
SHZ_INLINE void shz_mat4x4_mult(shz_mat4x4_t* mat, const shz_mat4x4_t* lhs, const shz_mat4x4_t* rhs) SHZ_NOEXCEPT;

/*! Multiplies two 4x4 matrices together, with the right handed matrix being unaligned, storing the result into a third.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_mult_unaligned(shz_mat4x4_t* mat, const shz_mat4x4_t* lhs, const float rhs[16]) SHZ_NOEXCEPT;

/*! Multiplies the regular matrix, \p lhs, by the transpose of the matrix, \p rhs, storing the result into \p mat.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_mult_transpose(shz_mat4x4_t* mat, const shz_mat4x4_t* lhs, const shz_mat4x4_t* rhs) SHZ_NOEXCEPT;

/*! Multiplies the regular matrix, \p lhs, by the transpose of the unaligned matrix, \p rhs, storing the result into \p mat.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_mult_transpose_unaligned(shz_mat4x4_t* mat, const shz_mat4x4_t* lhs, const float rhs[16]) SHZ_NOEXCEPT;

/*! Transforms a 2D vector by a 4x4 matrix.

    This is a routine specializing in one-off transforms of a **single**
    2D vector by a **single** 4x4 matrix. It should be faster than going
    through XMTRX.

    \note
    For batch transforming multiple 2D vectors against the same 4x4 matrix,
    preload the matrix into XMTRX, then use shz_xmtrx_transform_vec2().

    \sa shz_mat4x4_transform_vec2(), shz_xmtrx_transform_vec3()
*/
SHZ_INLINE shz_vec2_t shz_mat4x4_transform_vec2(const shz_mat4x4_t* m, shz_vec2_t v) SHZ_NOEXCEPT;

/*! Transforms a 3D vector by a 4x4 matrix.

    This is a routine specializing in one-off transforms of a **single**
    3D vector (such as a normal, without a W component) by a **single**
    4x4 matrix. It should be faster than going through XMTRX.

    \note
    For batch transforming multiple 3D vectors against the same 4x4 matrix,
    preload the matrix into XMTRX, then use shz_xmtrx_transform_vec3().

    \sa shz_mat4x4_transform_vec4(), shz_xmtrx_transform_vec3()
*/
SHZ_INLINE shz_vec3_t shz_mat4x4_transform_vec3(const shz_mat4x4_t* m, shz_vec3_t v) SHZ_NOEXCEPT;

/*! Transforms a 4D vector by a 4x4 matrix.

    This is a routine specializing in one-off transforms of a *single*
    4D vector by a *single* 4x4 matrix. It should be faster than going
    through XMTRX.

    \note
    For batch transforming multiple 4D vectors against the same 4x4 matrix,
    preload the matrix into XMTRX, then use shz_xmtrx_transform_vec4().

    \sa shz_mat4x4_transform_vec3(), shz_xmtrx_transform_vec4()
*/
SHZ_INLINE shz_vec4_t shz_mat4x4_transform_vec4(const shz_mat4x4_t* mat, shz_vec4_t in) SHZ_NOEXCEPT;

/*! Transforms a 2D vector the the transpose of a 4x4 matrix.

    This is a routine specializing in one-off transforms of a **single**
    2D vector by the transpose of a **single** 4x4 matrix. It should be
    faster than going through XMTRX.

    \note
    For batch transforming multiple 2D vectors against the transpose of
    the same 4x4 matrix, preload the matrix into XMTRX, take its transpose
    with shz_xmtrx_transpose(), then use shz_xmtrx_transform_vec2().

    \sa shz_xmtrx_transpose(), shz_xmtrx_transform_vec2().
*/
SHZ_INLINE shz_vec2_t shz_mat4x4_transform_vec2_transpose(const shz_mat4x4_t* m, shz_vec2_t v) SHZ_NOEXCEPT;

/*! Transforms a 3D vector the the transpose of a 4x4 matrix.

    This is a routine specializing in one-off transforms of a **single**
    3D vector by the transpose of a **single** 4x4 matrix. It should be
    faster than going through XMTRX.

    \note
    For batch transforming multiple 3D vectors against the transpose of
    the same 4x4 matrix, preload the matrix into XMTRX, take its transpose
    with shz_xmtrx_transpose(), then use shz_xmtrx_transform_vec3().

    \sa shz_xmtrx_transpose(), shz_xmtrx_transform_vec3().
*/
SHZ_INLINE shz_vec3_t shz_mat4x4_transform_vec3_transpose(const shz_mat4x4_t* m, shz_vec3_t v) SHZ_NOEXCEPT;

/*! Transforms a 4D vector the the transpose of a 4x4 matrix.

    This is a routine specializing in one-off transforms of a **single**
    4D vector by the transpose of a **single** 4x4 matrix. It should be
    faster than going through XMTRX.

    \note
    For batch transforming multiple 4D vectors against the transpose of
    the same 4x4 matrix, preload the matrix into XMTRX, take its transpose
    with shz_xmtrx_transpose(), then use shz_xmtrx_transform_vec4().

    \sa shz_xmtrx_transpose(), shz_xmtrx_transform_vec4().
*/
SHZ_INLINE shz_vec4_t shz_mat4x4_transform_vec4_transpose(const shz_mat4x4_t* m, shz_vec4_t v) SHZ_NOEXCEPT;

/*! Transforms a 2D point by a 4x4 matrix.

    This is a routine specializing in one-off transforms of a *single*
    2D point by a *single* 4x4 matrix. It should be faster than going
    through XMTRX.

    \note
    For batch transforming multiple 2D points against the same 4x4 matrix,
    preload the matrix into XMTRX, then use shz_xmtrx_transform_point2().

    \sa shz_xmtrx_transform_point2()
*/
SHZ_INLINE shz_vec2_t shz_mat4x4_transform_point2(const shz_mat4x4_t* mat, shz_vec2_t pt) SHZ_NOEXCEPT;

/*! Transforms a 3D point by a 4x4 matrix.

    This is a routine specializing in one-off transforms of a *single*
    3D point by a *single* 4x4 matrix. It should be faster than going
    through XMTRX.

    \note
    For batch transforming multiple 3D points against the same 4x4 matrix,
    preload the matrix into XMTRX, then use shz_xmtrx_transform_point3().

    \sa shz_xmtrx_transform_point3()
*/
SHZ_INLINE shz_vec3_t shz_mat4x4_transform_point3(const shz_mat4x4_t* mat, shz_vec3_t pt) SHZ_NOEXCEPT;

/*! Transforms a 2D point by the transpose of a 4x4 matrix.

    This is a routine specializing in one-off transforms of a *single*
    2D point by the transpose of a a *single* 4x4 matrix. It should be
    faster than going through XMTRX.

    \note
    For batch transforming multiple 2D points against the same 4x4 matrix,
    preload the matrix into XMTRX, use shz_xmtrx_transpose(), then use
    shz_xmtrx_transform_point2().

    \sa shz_xmtrx_transpose(), shz_xmtrx_transform_point2()
*/
SHZ_INLINE shz_vec2_t shz_mat4x4_transform_point2_transpose(const shz_mat4x4_t* mat, shz_vec2_t pt) SHZ_NOEXCEPT;

/*! Transforms a 3D point by the transpose of a 4x4 matrix.

    This is a routine specializing in one-off transforms of a *single*
    3D point by the transpose of a a *single* 4x4 matrix. It should be
    faster than going through XMTRX.

    \note
    For batch transforming multiple 3D points against the same 4x4 matrix,
    preload the matrix into XMTRX, use shz_xmtrx_transpose(), then use
    shz_xmtrx_transform_point2().

    \sa shz_xmtrx_transpose(), shz_xmtrx_transform_point3()
*/
SHZ_INLINE shz_vec3_t shz_mat4x4_transform_point3_transpose(const shz_mat4x4_t* mat, shz_vec3_t pt) SHZ_NOEXCEPT;

//! @}

/*! \name  Miscellaneous
    \brief Other matrix-related operations and routines
    @{
*/

/*! Stores the transpose of \p mat within \p out.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_transpose(const shz_mat4x4_t* mat, shz_mat4x4_t* out) SHZ_NOEXCEPT;

/*! Computes the inverse of a 4x4 matrix.

    \note
    In-place inversion (mtrx == out) is not supported.

    \warning This routine clobbers XMTRX.

    \param mtrx     Pointer to the 4x4 matrix to invert.
    \param out      Pointer to the resulting inverted matrix.
*/
SHZ_INLINE void shz_mat4x4_inverse(const shz_mat4x4_t* SHZ_RESTRICT mtrx, shz_mat4x4_t* SHZ_RESTRICT out) SHZ_NOEXCEPT;

/*! Computes the inverse of a 4x4 matrix in block-triangular form.

    This is a special-case faster optimization for 4x4 matrices which take the form:

        A = [ M   b ]
            [ 0   w ]

    Where A is 4x4, M is 3x3, b is 3x1, and the bottom row is (0, 0, 0, w) with
    w != 0. For this block-triangular form, det(A) = det(M) * w. Then

        inv(A) = [ inv(M)        -inv(M) * b / w ]
                 [   0                 1/w       ]
    \note
    A regular 3D transform matrix is already in this form.

    \note
    shz_mat4x4_inverse() will dynamically check whether to use this optimization.

    \sa shz_mat4x4_inverse_rigid()
*/
SHZ_INLINE void shz_mat4x4_inverse_block_triangular(const shz_mat4x4_t* mtx, shz_mat4x4_t* out) SHZ_NOEXCEPT;

/*! Computes the inverse of a rigid 4x4 transform matrix.

    \p mtx must be a rigid affine transform [R t; 0 1], where R is orthonormal. The result,
    [transpose(R), -transpose(R) * t; 0 1], is computed by transposing R rather than by a general
    inversion, making this far cheaper than shz_mat4x4_inverse().

    \warning Scale, shear, and projective matrices are not inverted correctly. Use
    shz_mat4x4_inverse() for those.

    \warning This routine clobbers XMTRX.

    \note shz_mat4x4_inverse() does not dynamically check whether to use this optimization.

    \sa shz_xmtrx_invert_rigid(), shz_mat4x4_inverse_block_triangular()
*/
SHZ_INLINE void shz_mat4x4_inverse_rigid(const shz_mat4x4_t* mtx, shz_mat4x4_t* out) SHZ_NOEXCEPT;

//! Returns true if the two matrices are equal, based on either absolute or relative tolerance.
SHZ_INLINE bool shz_mat4x4_equal(const shz_mat4x4_t* SHZ_RESTRICT mat1, const shz_mat4x4_t* mat2) SHZ_NOEXCEPT;

//! Returns true if the given matrix is in block-triangular form: having a bottom row in the form of `<0.0f, 0.0f, 0.0f, w>`.
SHZ_INLINE bool shz_mat4x4_is_block_triangular(const shz_mat4x4_t* mat) SHZ_NOEXCEPT;

//! Copies the given \p src 4x4 matrix into the given \p dst 4x4 matrix.
SHZ_INLINE void shz_mat4x4_copy(shz_mat4x4_t* dst, const shz_mat4x4_t* src) SHZ_NOEXCEPT;

/*! Copies the given unaligned \p src 4x4 matrix into the given \p dst 4x4 matrix.

    \warning This routine clobbers XMTRX.
*/
SHZ_INLINE void shz_mat4x4_copy_unaligned(shz_mat4x4_t* dst, const float src[16]) SHZ_NOEXCEPT;

//! Swaps the contents of the two given matrices, \p matA and \p matB.
SHZ_INLINE void shz_mat4x4_swap(shz_mat4x4_t* matA, shz_mat4x4_t* matB) SHZ_NOEXCEPT;

/*! Adds and accumulates a scaled 4x4 matrix into the given matrix.

    Each component of \p joint_matrix will be multiplied by \p weight, with the result
    being added to the existing value of that component in \p dst.

    This is useful for accumulating weighted joint matrices onto an initially
    zeroed-out matrix.

    \warning This routine clobbers XMTRX.

    \sa shz_mat4x4_init_zero()
*/
SHZ_INLINE void shz_mat4x4_blend(shz_mat4x4_t* dst, const shz_mat4x4_t* matrix, float weights) SHZ_NOEXCEPT;

//! @}

//! \cond UNDOCUMENTED
/*! Structure representing a 2x2 column-major matrix.

    \warning
    This structure MUST be aligned on 8-byte boundaries!
*/
typedef struct SHZ_ALIGNAS(8) shz_mat2x2 {
    union {
        float       elem[4];
        float       elem2D[2][2];
        shz_vec2_t  col[2];
    };
} shz_mat2x2_t;

//! Structure representing a 3x3 column-major matrix.
typedef struct shz_mat3x3 {
    union {
        float      elem[9];
        float      elem2D[3][3];
        shz_vec3_t col[3];
        struct {
            shz_vec3_t left;
            shz_vec3_t up;
            shz_vec3_t forward;
        };
    };
} shz_mat3x3_t;

//! Structure representing a 3x4 column-major matrix.
typedef struct shz_mat3x4 {
    union {
        float      elem[12];
        float      elem2D[4][3];
        shz_vec3_t col[4];
        struct {
            shz_vec3_t left;
            shz_vec3_t up;
            shz_vec3_t forward;
            shz_vec3_t pos;
        };
    };
} shz_mat3x4_t;

//! Structure representing a 4x3 column-major matrix.
typedef struct shz_mat4x3 {
    union {
        float      elem[12];
        float      elem2D[3][4];
        shz_vec4_t col[3];
        struct {
            shz_vec4_t left;
            shz_vec4_t up;
            shz_vec4_t forward;
        };
    };
} shz_mat4x3_t;

/*! Stores the transpose of 3x3 matrix \p mat within \p out.

    \warning This routine clobbers XMTRX.

    \param  mat     Pointer to the 3x3 matrix to transpose.
    \param  out     Pointer to the resulting transposed matrix.
 */
SHZ_INLINE void shz_mat3x3_transpose(const shz_mat3x3_t* mat, shz_mat3x3_t* out) SHZ_NOEXCEPT;

/*! Computes the adjugate of a 3x3 matrix.

    The adjugate is the inverse scaled by the determinant: adj(M) = det(M) * M^-1. It is defined
    for every matrix, including singular ones, and saves cycles over shz_mat3x3_inverse() by not
    computing or dividing by the determinant.

    \note The transpose of the adjugate shares the direction of the inverse-transpose normal
    matrix, so it can be used to transform normals that are renormalized afterwards, even under
    non-uniform scale. A negative determinant flips them.

    \warning This routine clobbers XMTRX.

    \param  mat     Pointer to the 3x3 matrix whose adjugate is computed.
    \param  out     Pointer to the resulting adjugate matrix.

    \sa shz_mat3x3_inverse()
 */
SHZ_INLINE void shz_mat3x3_adjugate(const shz_mat3x3_t* mat, shz_mat3x3_t* out) SHZ_NOEXCEPT;

/*! Computes the inverse of a 3x3 matrix.

    \note Only valid for non-singular matrices.

    \warning This routine clobbers XMTRX.

    \param  mat     Pointer to the 3x3 matrix to invert.
    \param  out     Pointer to the resulting inverted matrix.
 */
SHZ_INLINE void shz_mat3x3_inverse(const shz_mat3x3_t* mat, shz_mat3x3_t* out) SHZ_NOEXCEPT;

//! Uniformly scales each element within a 3x3 matrix by the given value.
SHZ_INLINE void shz_mat3x3_scale(shz_mat3x3_t* dst, const shz_mat3x3_t* src, float value) SHZ_NOEXCEPT;

//! Transforms an input vector by a 3x3 matrix, returning the resulting vector.
SHZ_INLINE shz_vec3_t shz_mat3x3_transform_vec3(const shz_mat3x3_t* m, shz_vec3_t v) SHZ_NOEXCEPT;

//! Transforms an input vector by the transpose of a 3x3 matrix, returning the resulting vector.
SHZ_INLINE shz_vec3_t shz_mat3x3_transform_vec3_transpose(const shz_mat3x3_t* m, shz_vec3_t v) SHZ_NOEXCEPT;

//! \endcond

/*! \name  Deprecated
    \brief Deprecated routines, kept only for backwards compatibility.
    @{
*/

/*! Safely initializes the given matrix to the 4x4 identity matrix.

    \deprecated
    shz_mat4x4_init_identity() is already safe now by default. This routine
    simply calls directly into it and should not be used.

    \sa shz_mat4x4_init_identity()
*/
SHZ_DEPRECATED("Operation is always safe now. Use default version.")
SHZ_INLINE void shz_mat4x4_init_identity_safe(shz_mat4x4_t* mat) SHZ_NOEXCEPT;

/*! Extracts the top-left 3x3 of the given 4x4 matrix and computes its adjugate.

    \deprecated
    Misnamed. This routine computes the adjugate, not an inverse, and simply calls directly into
    shz_mat4x4_adjugate_3x3().

    \sa shz_mat4x4_adjugate_3x3()
*/
SHZ_DEPRECATED("Misnamed. Use shz_mat4x4_adjugate_3x3().")
SHZ_INLINE void shz_mat4x4_3x3_inverse_unscaled(const shz_mat4x4_t* mat4, shz_mat3x3_t* invmat3) SHZ_NOEXCEPT;

/*! Deprecated way to add the given 3D vector components to the translational values of the given matrix.

    \deprecated
    This routine has been renamed to shz_mat4x4_add_translation(), which it now forwards to.

    \sa shz_mat4x4_add_translation()
*/
SHZ_DEPRECATED("Renamed to shz_mat4x4_add_translation().")
SHZ_INLINE void shz_mat4x4_apply_translation(shz_mat4x4_t* mat, float x, float y, float z) SHZ_NOEXCEPT;

/*! Deprecated way to multiply and accumulate the scale-related elements of the given matrix by the given 3D components.

    \deprecated
    This routine has been renamed to shz_mat4x4_scale_3x3(), which it now forwards to.

    \sa shz_mat4x4_scale_3x3()
*/
SHZ_DEPRECATED("Renamed to shz_mat4x4_scale_3x3().")
SHZ_INLINE void shz_mat4x4_apply_scale(shz_mat4x4_t* mat, float x, float y, float z) SHZ_NOEXCEPT;

/*! Deprecated way to multiply and accumulate the scale-related elements of the given matrix by the given 3D components.

    \deprecated
    This routine has been renamed to shz_mat4x4_scale_3x3(), which it now forwards to.

    \sa shz_mat4x4_scale_3x3()
*/
SHZ_DEPRECATED("Renamed to shz_mat4x4_scale_3x3().")
SHZ_INLINE void shz_mat4x4_3x3_scale(shz_mat4x4_t* mat, float x, float y, float z) SHZ_NOEXCEPT;

/*! Deprecated way to extract the top-left 3x3 of the given 4x4 matrix and compute its adjugate.

    \deprecated
    This routine has been renamed to shz_mat4x4_adjugate_3x3(), which it now forwards to.

    \sa shz_mat4x4_adjugate_3x3()
*/
SHZ_DEPRECATED("Renamed to shz_mat4x4_adjugate_3x3().")
SHZ_INLINE void shz_mat4x4_3x3_adjugate(const shz_mat4x4_t* mat4, shz_mat3x3_t* adjmat3) SHZ_NOEXCEPT;

/*! Deprecated way to extract and invert the top-level 3x3 (which may be scaled) of the given 4x4 matrix.

    \deprecated
    This routine has been renamed to shz_mat4x4_inverse_3x3(), which it now forwards to.

    \sa shz_mat4x4_inverse_3x3()
*/
SHZ_DEPRECATED("Renamed to shz_mat4x4_inverse_3x3().")
SHZ_INLINE void shz_mat4x4_3x3_inverse(const shz_mat4x4_t* mat4, shz_mat3x3_t* invmat3) SHZ_NOEXCEPT;

/*! Deprecated way to return the determinant of the given 4x4 matrix's internal top-level 3x3 matrix.

    \deprecated
    This routine has been renamed to shz_mat4x4_determinant_3x3(), which it now forwards to.

    \sa shz_mat4x4_determinant_3x3()
*/
SHZ_DEPRECATED("Renamed to shz_mat4x4_determinant_3x3().")
SHZ_INLINE float shz_mat4x4_3x3_determinant(const shz_mat4x4_t* mat) SHZ_NOEXCEPT;

/*! Deprecated way to multiply \p mat by a rotation about the X axis.

    \deprecated
    This routine has been renamed to shz_mat4x4_rotate_x(), which it now forwards to.

    \sa shz_mat4x4_rotate_x()
*/
SHZ_DEPRECATED("Renamed to shz_mat4x4_rotate_x().")
SHZ_INLINE void shz_mat4x4_apply_rotation_x(shz_mat4x4_t* mat, float xAngle) SHZ_NOEXCEPT;

/*! Deprecated way to multiply \p mat by a rotation about the Y axis.

    \deprecated
    This routine has been renamed to shz_mat4x4_rotate_y(), which it now forwards to.

    \sa shz_mat4x4_rotate_y()
*/
SHZ_DEPRECATED("Renamed to shz_mat4x4_rotate_y().")
SHZ_INLINE void shz_mat4x4_apply_rotation_y(shz_mat4x4_t* mat, float yAngle) SHZ_NOEXCEPT;

/*! Deprecated way to multiply \p mat by a rotation about the Z axis.

    \deprecated
    This routine has been renamed to shz_mat4x4_rotate_z(), which it now forwards to.

    \sa shz_mat4x4_rotate_z()
*/
SHZ_DEPRECATED("Renamed to shz_mat4x4_rotate_z().")
SHZ_INLINE void shz_mat4x4_apply_rotation_z(shz_mat4x4_t* mat, float zAngle) SHZ_NOEXCEPT;

/*! Deprecated way to multiply \p mat by X-Y-Z rotation matrices.

    \deprecated
    This routine has been renamed to shz_mat4x4_rotate_xyz(), which it now forwards to.

    \sa shz_mat4x4_rotate_xyz()
*/
SHZ_DEPRECATED("Renamed to shz_mat4x4_rotate_xyz().")
SHZ_INLINE void shz_mat4x4_apply_rotation_xyz(shz_mat4x4_t* mat, float xAngle, float yAngle, float zAngle) SHZ_NOEXCEPT;

/*! Deprecated way to multiply \p mat by Z-Y-X rotation matrices.

    \deprecated
    This routine has been renamed to shz_mat4x4_rotate_zyx(), which it now forwards to.

    \sa shz_mat4x4_rotate_zyx()
*/
SHZ_DEPRECATED("Renamed to shz_mat4x4_rotate_zyx().")
SHZ_INLINE void shz_mat4x4_apply_rotation_zyx(shz_mat4x4_t* mat, float zAngle, float yAngle, float xAngle) SHZ_NOEXCEPT;

/*! Deprecated way to multiply \p mat by Z-X-Y rotation matrices.

    \deprecated
    This routine has been renamed to shz_mat4x4_rotate_zxy(), which it now forwards to.

    \sa shz_mat4x4_rotate_zxy()
*/
SHZ_DEPRECATED("Renamed to shz_mat4x4_rotate_zxy().")
SHZ_INLINE void shz_mat4x4_apply_rotation_zxy(shz_mat4x4_t* mat, float zAngle, float xAngle, float yAngle) SHZ_NOEXCEPT;

/*! Deprecated way to multiply \p mat by Y-X-Z rotation matrices.

    \deprecated
    This routine has been renamed to shz_mat4x4_rotate_yxz(), which it now forwards to.

    \sa shz_mat4x4_rotate_yxz()
*/
SHZ_DEPRECATED("Renamed to shz_mat4x4_rotate_yxz().")
SHZ_INLINE void shz_mat4x4_apply_rotation_yxz(shz_mat4x4_t* mat, float yAngle, float xAngle, float zAngle) SHZ_NOEXCEPT;

/*! Deprecated way to multiply \p mat by a rotation about an arbitrary axis.

    \deprecated
    This routine has been renamed to shz_mat4x4_rotate(), which it now forwards to.

    \sa shz_mat4x4_rotate()
*/
SHZ_DEPRECATED("Renamed to shz_mat4x4_rotate().")
SHZ_INLINE void shz_mat4x4_apply_rotation(shz_mat4x4_t* mat, float angle, float xAxis, float yAxis, float zAxis) SHZ_NOEXCEPT;

/*! Deprecated name for shz_mat4x4_rotate_quat().

    \deprecated
    This routine has been renamed to shz_mat4x4_rotate_quat(), which it now forwards to.

    \sa shz_mat4x4_rotate_quat()
*/
SHZ_DEPRECATED("Renamed to shz_mat4x4_rotate_quat().")
SHZ_INLINE void shz_mat4x4_apply_rotation_quat(shz_mat4x4_t* m, shz_quat_t q) SHZ_NOEXCEPT;

/*! Deprecated name for shz_mat4x4_lookat().

    \deprecated
    This routine has been renamed to shz_mat4x4_lookat(), which it now forwards to.

    \sa shz_mat4x4_lookat()
*/
SHZ_DEPRECATED("Renamed to shz_mat4x4_lookat().")
SHZ_INLINE void shz_mat4x4_apply_lookat(shz_mat4x4_t* m, shz_vec3_t pos, shz_vec3_t target, shz_vec3_t up) SHZ_NOEXCEPT;

/*! Deprecated name for shz_mat4x4_ortho().

    \deprecated
    This routine has been renamed to shz_mat4x4_ortho(), which it now forwards to.

    \sa shz_mat4x4_ortho()
*/
SHZ_DEPRECATED("Renamed to shz_mat4x4_ortho().")
SHZ_INLINE void shz_mat4x4_apply_ortho(shz_mat4x4_t* m, float left, float right, float bottom, float top, float znear, float zfar) SHZ_NOEXCEPT;

/*! Deprecated name for shz_mat4x4_frustum().

    \deprecated
    This routine has been renamed to shz_mat4x4_frustum(), which it now forwards to.

    \sa shz_mat4x4_frustum()
*/
SHZ_DEPRECATED("Renamed to shz_mat4x4_frustum().")
SHZ_INLINE void shz_mat4x4_apply_frustum(shz_mat4x4_t* m, float left, float right, float bottom, float top, float znear, float zfar) SHZ_NOEXCEPT;

/*! Deprecated name for shz_mat4x4_perspective().

    \deprecated
    This routine has been renamed to shz_mat4x4_perspective(), which it now forwards to.

    \sa shz_mat4x4_perspective()
*/
SHZ_DEPRECATED("Renamed to shz_mat4x4_perspective().")
SHZ_INLINE void shz_mat4x4_apply_perspective(shz_mat4x4_t* m, float fov, float aspect, float znear) SHZ_NOEXCEPT;

/*! Deprecated name for shz_mat4x4_screen().

    \deprecated
    This routine has been renamed to shz_mat4x4_screen(), which it now forwards to.

    \sa shz_mat4x4_screen()
*/
SHZ_DEPRECATED("Renamed to shz_mat4x4_screen().")
SHZ_INLINE void shz_mat4x4_apply_screen(shz_mat4x4_t* m, float width, float height) SHZ_NOEXCEPT;

/*! Deprecated name for shz_mat4x4_skew_symmetric().

    \deprecated
    This routine has been renamed to shz_mat4x4_skew_symmetric(), which it now forwards to.

    \sa shz_mat4x4_skew_symmetric()
*/
SHZ_DEPRECATED("Renamed to shz_mat4x4_skew_symmetric().")
SHZ_INLINE void shz_mat4x4_apply_symmetric_skew(shz_mat4x4_t* mat, float x, float y, float z) SHZ_NOEXCEPT;

/*! Deprecated name for shz_mat4x4_permute_wxyz().

    \deprecated
    This routine has been renamed to shz_mat4x4_permute_wxyz(), which it now forwards to.

    \sa shz_mat4x4_permute_wxyz()
*/
SHZ_DEPRECATED("Renamed to shz_mat4x4_permute_wxyz().")
SHZ_INLINE void shz_mat4x4_apply_permutation_wxyz(shz_mat4x4_t* mat) SHZ_NOEXCEPT;

/*! Deprecated name for shz_mat4x4_permute_yzwx().

    \deprecated
    This routine has been renamed to shz_mat4x4_permute_yzwx(), which it now forwards to.

    \sa shz_mat4x4_permute_yzwx()
*/
SHZ_DEPRECATED("Renamed to shz_mat4x4_permute_yzwx().")
SHZ_INLINE void shz_mat4x4_apply_permutation_yzwx(shz_mat4x4_t* mat) SHZ_NOEXCEPT;

/*! Computes the adjugate of a 3x3 matrix.

    \deprecated
    Misnamed. This routine computes the adjugate, not an inverse, and simply calls directly into
    shz_mat3x3_adjugate().

    \sa shz_mat3x3_adjugate()
 */
SHZ_DEPRECATED("Misnamed. Use shz_mat3x3_adjugate().")
SHZ_INLINE void shz_mat3x3_inverse_unscaled(const shz_mat3x3_t* mat, shz_mat3x3_t* out) SHZ_NOEXCEPT;

/*! Deprecated way to extract the rotation of the given 4x4 matrix as a quaternion.

    \deprecated
    This routine has been renamed to shz_mat4x4_get_rotation_quat(), which it now forwards to.

    \sa shz_mat4x4_get_rotation_quat()
*/
SHZ_DEPRECATED("Renamed to shz_mat4x4_get_rotation_quat().")
SHZ_INLINE shz_quat_t shz_mat4x4_to_quat(const shz_mat4x4_t* mat) SHZ_NOEXCEPT;

//! @}

#define SHZ_MATRIX_DECLARED_

#include "shz_quat.h"
#include "shz_xmtrx.h"

#if defined(SHZ_QUAT_DECLARED_) && defined(SHZ_XMTRX_DECLARED_) && \
    defined(SHZ_MATRIX_DECLARED_) && !defined(SHZ_LINALG_INL_)
#   define SHZ_LINALG_INL_
#   include "inline/shz_quat.inl.h"
#   include "inline/shz_xmtrx.inl.h"
#   include "inline/shz_matrix.inl.h"
#endif

SHZ_DECLS_END

#endif // SHZ_MATRIX_H
