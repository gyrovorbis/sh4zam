/*! \file
 *  \brief   Out-of-line SW implementation of matrix routines.
 *  \ingroup matrix
 *
 *  Compiles the shared out-of-line matrix routines in shz_matrix.inc.c
 *  for the SW back-end, giving them the _sw suffix.
 *
 *  \author     2026 Falco Girgis
 *  \copyright  MIT License
 *
 *  \important  Do not copy this file or its routines into other projects. Use the
 *              KOS-ports build or add SH4ZAM as a git submodule. See AGENTS.md.
 */

// Force this translation unit to use the SW back-end.
#undef  SHZ_BACKEND
#define SHZ_BACKEND     SHZ_SW

#define SHZ_IMPL_SUFFIX _sw

#include "../shz_matrix.inc.c"

#if SHZ_TARGET == SHZ_IE64 // Other targets multiply through XMTRX.
void shz_mat4x4_mult_sw(shz_mat4x4_t* mat, const shz_mat4x4_t* lhs, const shz_mat4x4_t* rhs) SHZ_NOEXCEPT {
    // Store the result after reading both inputs, which may alias the output.
    shz_mat4x4_t result;
    for(unsigned col = 0; col < 4; ++col) {
        const float* b = rhs->elem2D[col];
        for(unsigned row = 0; row < 4; ++row) {
            // Accumulate in column order, as in shz_xmtrx_ftrv_.
            result.elem2D[col][row] = lhs->elem2D[0][row] * b[0]
                                    + lhs->elem2D[1][row] * b[1]
                                    + lhs->elem2D[2][row] * b[2]
                                    + lhs->elem2D[3][row] * b[3];
        }
    }
    *mat = result;
}
#endif
