//! \cond INTERNAL
/*! \file
    \brief Software implementation of Quaternion API
    \ingroup memory

    This file contains the generic implementation routines for
    the memory API, which are platform-independent, shared,
    and may be run anywhere. They're offered as part of the
    SW back-end.

    \author 2026 Falco Girgis

    \copyright MIT License

    \important Do not copy this file or its routines into other projects. Use the
               KOS-ports build or add SH4ZAM as a git submodule. See AGENTS.md.
*/

#ifndef SHZ_MEM_SW_INL_H
#define SHZ_MEM_SW_INL_H

#include <string.h>
#include <stdalign.h>

#ifdef SHZ_GNUC
#   define SHZ_PREFETCH_(ptr)  __builtin_prefetch(ptr)
#else
#   define SHZ_PREFETCH_(ptr)
#endif

#ifdef __cplusplus
#   define shz_memcpy_(dst, src, bytes)   (::memcpy)((dst), (src), (bytes))
#else
#   define shz_memcpy_(dst, src, bytes)   (memcpy)((dst), (src), (bytes))
#endif

SHZ_FORCE_INLINE void shz_dcache_alloc_line_sw(void* src) SHZ_NOEXCEPT { (void)src; }

SHZ_FORCE_INLINE void* shz_memcpy_sw(      void* SHZ_RESTRICT dst,
                                     const void* SHZ_RESTRICT src,
                                     size_t              bytes,
                                     size_t              dstalign,
                                     size_t              srcalign) SHZ_NOEXCEPT {
    (void)dstalign;
    (void)srcalign;

    return memcpy(dst, src, bytes);
}

SHZ_FORCE_INLINE void* shz_memmove_sw(void* dst, const void* src, size_t bytes) SHZ_NOEXCEPT {
    return memmove(dst, src, bytes);
}

SHZ_FORCE_INLINE void* shz_memcpy1_sw(      void* SHZ_RESTRICT dst,
                                      const void* SHZ_RESTRICT src,
                                           size_t              bytes) SHZ_NOEXCEPT {
    return memcpy(dst, src, bytes);
}

SHZ_FORCE_INLINE void* shz_memcpy2_sw(      void* SHZ_RESTRICT dst,
                                      const void* SHZ_RESTRICT src,
                                           size_t              bytes) SHZ_NOEXCEPT {
    return memcpy(dst, src, bytes);
}

SHZ_FORCE_INLINE void* shz_memcpy4_sw(      void* SHZ_RESTRICT dst,
                                      const void* SHZ_RESTRICT src,
                                           size_t              bytes) SHZ_NOEXCEPT {
    return memcpy(dst, src, bytes);
}

SHZ_FORCE_INLINE void* shz_memcpy8_sw(      void* SHZ_RESTRICT dst,
                                      const void* SHZ_RESTRICT src,
                                           size_t              bytes) SHZ_NOEXCEPT {
    return memcpy(dst, src, bytes);
}

SHZ_FORCE_INLINE void* shz_memcpy32_sw(      void* SHZ_RESTRICT dst,
                                       const void* SHZ_RESTRICT src,
                                       size_t              bytes) SHZ_NOEXCEPT {
    return memcpy(dst, src, bytes);
}

SHZ_FORCE_INLINE void* shz_sq_memcpy32_sw(      void* SHZ_RESTRICT dst,
                                          const void* SHZ_RESTRICT src,
                                          size_t              bytes) SHZ_NOEXCEPT {
          uint8_t* d = (      uint8_t*)dst;
    const uint8_t* s = (const uint8_t*)src;
          void*    r = NULL;

    for(size_t b = 0; b < bytes / 32; ++b) {
        r = memcpy(&d[b * 32], &s[b * 32], 32);

        SHZ_MEMORY_BARRIER_HARD();
        SHZ_PREFETCH(r);
        SHZ_MEMORY_BARRIER_HARD();
    }

    return dst;
}

SHZ_FORCE_INLINE void* shz_sq_memcpy32_xmtrx_sw(      void* SHZ_RESTRICT dst,
                                                const void* SHZ_RESTRICT src,
                                                size_t                   bytes) SHZ_NOEXCEPT {
          uint8_t* d = (      uint8_t*)dst;
    const uint8_t* s = (const uint8_t*)src;
          void*    r = NULL;

    for(size_t b = 0; b < bytes / 32; ++b) {
        r = memcpy(&d[b * 32], &s[b * 32], 32);

        SHZ_MEMORY_BARRIER_HARD();
        SHZ_PREFETCH(r);
        SHZ_MEMORY_BARRIER_HARD();
    }

    return dst;
}

SHZ_FORCE_INLINE void* shz_memcpy64_sw(      void* SHZ_RESTRICT dst,
                                       const void* SHZ_RESTRICT src,
                                       size_t              bytes) SHZ_NOEXCEPT {
    return memcpy(dst, src, bytes);
}

SHZ_FORCE_INLINE void* shz_memcpy128_sw(      void* SHZ_RESTRICT dst,
                                        const void* SHZ_RESTRICT src,
                                         size_t              bytes) SHZ_NOEXCEPT {
    return memcpy(dst, src, bytes);
}

SHZ_FORCE_INLINE void shz_memcpy2_8_sw(      void* SHZ_RESTRICT dst,
                                       const void* SHZ_RESTRICT src) SHZ_NOEXCEPT {
    memcpy(dst, src, sizeof(uint16_t) * 8);
}


SHZ_FORCE_INLINE void shz_memcpy2_16_sw(      void* SHZ_RESTRICT dst,
                                        const void* SHZ_RESTRICT src) SHZ_NOEXCEPT {
    memcpy(dst, src, sizeof(uint16_t) * 16);
}

SHZ_FORCE_INLINE void* shz_memset8_sw(void* dst, uint64_t value, size_t bytes) SHZ_NOEXCEPT {
    shz_alias_uint64_t* d = (shz_alias_uint64_t*)dst;

    for(unsigned i = 0; i < bytes >> 3; ++i)
        d[i] = value;

    return dst;
}

SHZ_FORCE_INLINE void shz_memset2_16_sw(void* dst, uint16_t value) SHZ_NOEXCEPT {
    shz_alias_int16_t* d = (shz_alias_int16_t*)dst;

    for(unsigned i = 0; i < 16; ++i)
        d[i] = value;
}

SHZ_FORCE_INLINE void shz_memcpy4_16_sw(      void* SHZ_RESTRICT dst,
                                        const void* SHZ_RESTRICT src) SHZ_NOEXCEPT {
    memcpy(dst, src, sizeof(uint32_t) * 16);
}

SHZ_FORCE_INLINE void shz_memcpy32_1_sw(      void* SHZ_RESTRICT dst,
                                        const void* SHZ_RESTRICT src) SHZ_NOEXCEPT {
    memcpy(dst, src, 32);
}

SHZ_FORCE_INLINE void shz_memswap32_1_sw(void* SHZ_RESTRICT p1,
                                         void* SHZ_RESTRICT p2) SHZ_NOEXCEPT {
    alignas(32) uint8_t buffer[32];

    memcpy(buffer, p1, 32);
    memcpy(p1, p2, 32);
    memcpy(p2, buffer, 32);
}

SHZ_FORCE_INLINE void shz_memswap32_1_xmtrx_sw(void* SHZ_RESTRICT p1,
                                               void* SHZ_RESTRICT p2) SHZ_NOEXCEPT {
    alignas(32) uint8_t buffer[32];

    memcpy(buffer, p1, 32);
    memcpy(p1, p2, 32);
    memcpy(p2, buffer, 32);
}

SHZ_FORCE_INLINE void* shz_sq_memcpy32_1_sw(      void* SHZ_RESTRICT dst,
                                            const void* SHZ_RESTRICT src) SHZ_NOEXCEPT {
    void* ret = memcpy(dst, src, 32);

    SHZ_MEMORY_BARRIER_HARD();
    SHZ_PREFETCH(ret);
    SHZ_MEMORY_BARRIER_HARD();

    return ret;
}


SHZ_FORCE_INLINE void* shz_sq_memcpy32_1_xmtrx_sw(      void* SHZ_RESTRICT dst,
                                                  const void* SHZ_RESTRICT src) SHZ_NOEXCEPT {
    return memcpy(dst, src, 32);
}
//! \endcond
#endif
