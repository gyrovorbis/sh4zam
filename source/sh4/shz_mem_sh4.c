/*! \file
 *  \brief   Out-of-line SH4 implementation of memory routines.
 *  \ingroup memory
 *
 *  This file contains the unrolled 32-byte-per-iteration loop used by
 *  shz_memcpy() for large copies whose source is misaligned relative to
 *  their destination by 1 or 3 bytes.
 *
 *  \author     2026 Falco Girgis
 *  \copyright  MIT License
 *
 *  \important  Do not copy this file or its routines into other projects. Use the
 *              KOS-ports build or add SH4ZAM as a git submodule. See AGENTS.md.
 */

#undef  SHZ_BACKEND
#define SHZ_BACKEND     SHZ_SH4

#include "sh4zam/shz_mem.h"

#include <assert.h>

SHZ_ALIGNAS(32)
void* shz_memcpy4_offset13_big_sh4_(      void* SHZ_RESTRICT dst,
                                    const void* SHZ_RESTRICT src,
                                         size_t              bytes) SHZ_NOEXCEPT {
    const uint8_t* SHZ_RESTRICT s = (const uint8_t* SHZ_RESTRICT)src;
          uint8_t* SHZ_RESTRICT d = (      uint8_t* SHZ_RESTRICT)dst;
    const bool offset1 = (((uintptr_t)src & 0x3) == 1);

    assert(!(bytes % 4));
    assert((uintptr_t)src & 0x1);
    SHZ_ASSERT_ALIGNED(dst, 4);

    size_t prelude = (-(uintptr_t)d) & 31;
    if(prelude) {
        if(offset1)
            shz_memcpy4_offset1_sh4_(d, s, prelude);
        else
            shz_memcpy4_offset3_sh4_(d, s, prelude);

        bytes -= prelude;
        d     += prelude;
        s     += prelude;
    }

    size_t lines = bytes >> 5;

    const size_t done = lines << 5;

    if(lines) {
        const shz_alias_uint32_t* w = (const shz_alias_uint32_t*)((uintptr_t)s & ~(uintptr_t)0x3);
        uint8_t*  dl = d;
        int32_t   rshift = offset1? -8 : -24;
        int32_t   lshift = offset1? 24 :   8;
        uintptr_t t0, t1, a0, a1, a2, a3;

        asm(R"(
            mov.l     @%[w]+, %[a0]
            mov.l     @%[w]+, %[a1]
            mov.l     @%[w]+, %[a2]
        1:
            shld      %[rs], %[a0]
            mov       %[a1], %[t0]
            shld      %[ls], %[t0]
            or        %[t0], %[a0]
            mov.l     @%[w]+, %[a3]
            shld      %[rs], %[a1]
            mov       %[a2], %[t1]
            shld      %[ls], %[t1]
            movca.l   %[a0], @%[d]
            or        %[t1], %[a1]
            mov.l     @%[w]+, %[a0]
            shld      %[rs], %[a2]
            mov       %[a3], %[t0]
            shld      %[ls], %[t0]
            mov.l     %[a1], @(4, %[d])
            or        %[t0], %[a2]
            mov.l     @%[w]+, %[a1]
            shld      %[rs], %[a3]
            mov       %[a0], %[t1]
            shld      %[ls], %[t1]
            mov.l     %[a2], @(8, %[d])
            or        %[t1], %[a3]
            mov.l     @%[w]+, %[a2]
            shld      %[rs], %[a0]
            mov       %[a1], %[t0]
            shld      %[ls], %[t0]
            mov.l     %[a3], @(12, %[d])
            or        %[t0], %[a0]
            mov.l     @%[w]+, %[a3]
            shld      %[rs], %[a1]
            mov       %[a2], %[t1]
            shld      %[ls], %[t1]
            mov.l     %[a0], @(16, %[d])
            or        %[t1], %[a1]
            mov.l     @%[w]+, %[a0]
            shld      %[rs], %[a2]
            dt        %[n]
            mov       %[a3], %[t0]
            shld      %[ls], %[t0]
            mov.l     %[a1], @(20, %[d])
            or        %[t0], %[a2]
            bt.s      2f
            shld      %[rs], %[a3]
            mov.l     @%[w]+, %[a1]
            mov       %[a0], %[t1]
            shld      %[ls], %[t1]
            mov.l     %[a2], @(24, %[d])
            or        %[t1], %[a3]
            mov.l     @%[w]+, %[a2]
            mov.l     %[a3], @(28, %[d])
            bra       1b
            add       #32, %[d]
        2:
            mov       %[a0], %[t1]
            shld      %[ls], %[t1]
            mov.l     %[a2], @(24, %[d])
            or        %[t1], %[a3]
            mov.l     %[a3], @(28, %[d])
        )"
        : [w] "+&r" (w), [d] "+&r" (dl), [n] "+&r" (lines), [t0] "=&r" (t0), [t1] "=&r" (t1),
          [a0] "=&z" (a0), [a1] "=&r" (a1), [a2] "=&r" (a2), [a3] "=&r" (a3),
          "=m" (*((uint8_t (*)[])d))
        : [rs] "r" (rshift), [ls] "r" (lshift), "m" (*((const uint8_t (*)[])s))
        : "t");
    }

    if(bytes -= done) {
        if(offset1)
            shz_memcpy4_offset1_sh4_(d + done, s + done, bytes);
        else
            shz_memcpy4_offset3_sh4_(d + done, s + done, bytes);
    }

    return dst;
}

SHZ_ALIGNAS(32)
void* shz_memcpy_misaligned_small_sh4_(      void* SHZ_RESTRICT dst,
                                       const void* SHZ_RESTRICT src,
                                            size_t              bytes) SHZ_NOEXCEPT {
    const uint8_t* SHZ_RESTRICT s = (const uint8_t* SHZ_RESTRICT)src;
          uint8_t* SHZ_RESTRICT d = (      uint8_t* SHZ_RESTRICT)dst;
    size_t copied;

    if((copied = (-(uintptr_t)d) & 0x3)) {
        if(copied > bytes)
            copied = bytes;

#pragma GCC unroll 1
        for(size_t i = 0; i < copied; ++i) {
            d[i] = s[i];
            SHZ_INSTR_BARRIER();
        }

        bytes -= copied;
        d     += copied;
        s     += copied;
    }

    copied = bytes & ~0x3;

    if(!((uintptr_t)s & 0x1)) {
        if(!((uintptr_t)s & 0x2)) {
            const shz_alias_uint32_t* s4 = (const shz_alias_uint32_t*)s;
                  shz_alias_uint32_t* d4 = (      shz_alias_uint32_t*)d;
#pragma GCC unroll 1
            for(size_t i = 0; i < (copied >> 2); ++i) {
                d4[i] = s4[i];
                SHZ_INSTR_BARRIER();
            }
        } else
            shz_memcpy4_offset2_sh4_(d, s, copied);
    } else if(!((uintptr_t)s & 0x2))
        shz_memcpy4_offset1_sh4_(d, s, copied);
    else
        shz_memcpy4_offset3_sh4_(d, s, copied);

    bytes -= copied;
#pragma GCC unroll 1
    for(size_t i = 0; i < bytes; ++i) {
        d[copied + i] = s[copied + i];
        SHZ_INSTR_BARRIER();
    }

    return dst;
}

SHZ_ALIGNAS(32)
void* shz_memcpy_misaligned_sh4_(      void* SHZ_RESTRICT dst,
                                 const void* SHZ_RESTRICT src,
                                      size_t              bytes) SHZ_NOEXCEPT {
    const uint8_t* SHZ_RESTRICT s = (const uint8_t* SHZ_RESTRICT)src;
          uint8_t* SHZ_RESTRICT d = (      uint8_t* SHZ_RESTRICT)dst;
    size_t copied;

    if((copied = (-(uintptr_t)d) & 0x3)) {
        if(copied > bytes)
            copied = bytes;

#pragma GCC unroll 1
        for(size_t i = 0; i < copied; ++i) {
            d[i] = s[i];
            SHZ_INSTR_BARRIER();
        }

        bytes -= copied;
        d     += copied;
        s     += copied;
    }

    copied = bytes & ~0x3;

    if(!((uintptr_t)s & 0x1)) {
        if(!((uintptr_t)s & 0x2))
            shz_memcpy4_big_sh4_(d, s, copied);
        else
            shz_memcpy_offset2_sh4_(d, s, copied);
    } else
        shz_memcpy4_offset13_big_sh4_(d, s, copied);

    bytes -= copied;
#pragma GCC unroll 1
    for(size_t i = 0; i < bytes; ++i) {
        d[copied + i] = s[copied + i];
        SHZ_INSTR_BARRIER();
    }

    return dst;
}

SHZ_ALIGNAS(32)
void* shz_memcpy_offset2_sh4_(      void* SHZ_RESTRICT dst,
                              const void* SHZ_RESTRICT src,
                                   size_t              bytes) SHZ_NOEXCEPT {
    const uint8_t* SHZ_RESTRICT s = (const uint8_t* SHZ_RESTRICT)src;
          uint8_t* SHZ_RESTRICT d = (      uint8_t* SHZ_RESTRICT)dst;
    size_t copied;

    assert(((((uintptr_t)d ^ (uintptr_t)s) & 0x3) == 2));

    if((copied = (-(uintptr_t)d) & 0x3)) {
        if(copied > bytes)
            copied = bytes;

#pragma GCC unroll 1
        for(size_t i = 0; i < copied; ++i) {
            d[i] = s[i];
            SHZ_INSTR_BARRIER();
        }

        bytes -= copied;
        d     += copied;
        s     += copied;
    }

    copied = bytes & ~0x3;
    shz_memcpy4_offset2_big_sh4_(d, s, copied);

    bytes -= copied;
#pragma GCC unroll 1
    for(size_t i = 0; i < bytes; ++i) {
        d[copied + i] = s[copied + i];
        SHZ_INSTR_BARRIER();
    }

    return dst;
}

SHZ_ALIGNAS(32)
SHZ_NO_INLINE static void* shz_memcpy_large_aligned_sh4_(      void* SHZ_RESTRICT dst,
                                                         const void* SHZ_RESTRICT src,
                                                              size_t              bytes) SHZ_NOEXCEPT {
    return shz_memcpy_large_inline_sh4_(__builtin_assume_aligned(dst, 4),
                                        __builtin_assume_aligned(src, 4),
                                        bytes);
}

SHZ_ALIGNAS(32)
void* shz_memcpy_large_sh4_(      void* SHZ_RESTRICT dst,
                            const void* SHZ_RESTRICT src,
                                 size_t              bytes) SHZ_NOEXCEPT {
    if(!(((uintptr_t)dst | (uintptr_t)src) & 0x3)) {
        if(bytes < 1536 && !(((uintptr_t)dst ^ (uintptr_t)src) & 0x7))
            return shz_memcpy_fmov_lines_sh4_(dst, src, bytes);

        return shz_memcpy_large_aligned_sh4_(dst, src, bytes);
    }

    if(bytes <= 16) {
        if(SHZ_LIKELY(bytes))
            shz_memcpy1_sh4_(dst, src, bytes);
        return dst;
    }

    if(bytes < 128)
        return shz_memcpy_misaligned_small_sh4_(dst, src, bytes);

    if((((uintptr_t)dst ^ (uintptr_t)src) & 0x3) == 2)
        return shz_memcpy_offset2_sh4_(dst, src, bytes);

    return shz_memcpy_misaligned_sh4_(dst, src, bytes);
}

SHZ_ALIGNAS(32)
void* shz_memcpy_fmov_lines_sh4_(      void* SHZ_RESTRICT dst,
                                 const void* SHZ_RESTRICT src,
                                      size_t              bytes) SHZ_NOEXCEPT {
    return shz_memcpy_fmov_lines_inline_sh4_(dst, src, bytes);
}

SHZ_ALIGNAS(32)
void* shz_memmove_sh4_(void* dst, const void* src, size_t bytes) SHZ_NOEXCEPT {
    if((uintptr_t)dst + bytes <= (uintptr_t)src || (uintptr_t)src + bytes <= (uintptr_t)dst)
        return shz_memcpy_sh4(dst, src, bytes, 1, 1);
    else
        return memmove(dst, src, bytes);
}
