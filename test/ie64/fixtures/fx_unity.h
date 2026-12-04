#ifndef SHZ_FX_UNITY_H
#define SHZ_FX_UNITY_H

/* Host builds have no archive, so each fixture compiles in the library
   sources it needs. */
#if defined(SHZ_FX_HOST)
#   if defined(FX_UNITY_MATRIX)
#       include "../../../source/sw/shz_matrix_sw.c"
#       include "../../../source/sw/shz_xmtrx_sw.c"
#   endif
#   if defined(FX_UNITY_FFT)
#       include "../../../source/sw/shz_complex_sw.c"
#   endif
#   if defined(FX_UNITY_VERSION)
#       include "../../../source/shz_version.c"
#   endif
#endif

#endif
