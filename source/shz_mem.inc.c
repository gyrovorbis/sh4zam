/*! \file
 *  \brief   Back-end-agnostic out-of-line memory routines.
 *  \ingroup memory
 *
 *  This file contains the actual function symbols behind the shz_memcpy(),
 *  shz_memmove(), and shz_memset() macros. It is never compiled directly:
 *  the source file of the back-end being built defines SHZ_BACKEND and
 *  SHZ_IMPL_ATTRS, then includes it. The symbols are not suffixed, so only
 *  one back-end may provide them per build.
 *
 *  \author     2026 Falco Girgis
 *  \copyright  MIT License
 *
 *  \important  Do not copy this file or its routines into other projects. Use the
 *              KOS-ports build or add SH4ZAM as a git submodule. See AGENTS.md.
 */

#include "sh4zam/shz_mem.h"

SHZ_IMPL_ATTRS
void* (shz_memcpy)(      void* SHZ_RESTRICT dst,
                   const void* SHZ_RESTRICT src,
                        size_t              bytes) SHZ_NOEXCEPT {
    return shz_memcpy(dst, src, bytes);
}

SHZ_IMPL_ATTRS
void* (shz_memmove)(void* dst, const void* src, size_t bytes) SHZ_NOEXCEPT {
    return shz_memmove(dst, src, bytes);
}

SHZ_IMPL_ATTRS
void* (shz_memset)(void* dst, int value, size_t bytes) SHZ_NOEXCEPT {
    return shz_memset(dst, value, bytes);
}
