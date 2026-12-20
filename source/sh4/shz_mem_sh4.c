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

#undef  SHZ_MEMSET_SMALL
#define SHZ_MEMSET_SMALL 0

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

    if(((uintptr_t)d ^ (uintptr_t)s) & 0x1) {
        if((copied = (-(uintptr_t)s) & 0x3)) {
#pragma GCC unroll 1
            for(size_t i = 0; i < copied; ++i) {
                d[i] = s[i];
                SHZ_INSTR_BARRIER();
            }

            bytes -= copied;
            d     += copied;
            s     += copied;
        }

        uint8_t* b = d - 1;
        copied     = bytes >> 2;
        bytes     &= 0x3;

        assert(copied);

        asm(R"(
        1:
            mov.l   @%[s]+, r0
            dt      %[n]
            mov.b   r0, @(1, %[b])
            shlr8   r0
            mov.w   r0, @(2, %[b])
            shlr16  r0
            mov.b   r0, @(4, %[b])
            bf.s    1b
            add     #4, %[b]
        )"
        : [s] "+r" (s), [b] "+r" (b), [n] "+r" (copied),
          "=m" (*(uint8_t (*)[])d)
        : "m" (*(const uint8_t (*)[])s)
        : "r0", "t");

        d = b + 1;

#pragma GCC unroll 1
        for(size_t i = 0; i < bytes; ++i) {
            d[i] = s[i];
            SHZ_INSTR_BARRIER();
        }

        return dst;
    }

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

    if(!((uintptr_t)s & 0x2)) {
        shz_memcpy4_tail_sh4_(d, s, bytes);
        return dst;
    }

    copied = bytes & ~0x3;

    {
        const uint8_t* sp = s;
              uint8_t* dp = d;
        size_t   n = (copied >> 2) - 1;
        uint32_t p, w;

        assert(n);

        asm(R"(
            mov.w   @%[s]+, %[p]
            swap.w  %[p], %[p]
            shlr    %[n]
            bf      1f

            mov.l   @%[s]+, %[w]
            xtrct   %[w], %[p]
            mov.l   %[p], @%[d]
            add     #4, %[d]
            mov     %[w], %[p]
        1:
            mov.l   @%[s]+, %[w]
            dt      %[n]
            xtrct   %[w], %[p]
            mov.l   %[p], @%[d]
            mov.l   @%[s]+, %[p]
            xtrct   %[p], %[w]
            mov.l   %[w], @(4, %[d])
            bf.s    1b
            add     #8, %[d]

            mov.w   @%[s], %[w]
            xtrct   %[w], %[p]
            mov.l   %[p], @%[d]
        )"
        : [s] "+r" (sp), [d] "+r" (dp), [n] "+r" (n), [p] "=&r" (p), [w] "=&r" (w),
          "=m" (*(uint8_t (*)[])d)
        : "m" (*(const uint8_t (*)[])s)
        : "t");
    }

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

SHZ_NO_INLINE void* shz_memcpy4_offset2_big_sh4_(      void* SHZ_RESTRICT dst,
                                                 const void* SHZ_RESTRICT src,
                                                      size_t              bytes) SHZ_NOEXCEPT {
    const uint8_t* SHZ_RESTRICT s = (const uint8_t* SHZ_RESTRICT)src;
          uint8_t* SHZ_RESTRICT d = (      uint8_t* SHZ_RESTRICT)dst;

    assert(!(bytes % 4));
    assert(((uintptr_t)src & 0x3) == 2);
    SHZ_ASSERT_ALIGNED(dst, 4);

    size_t prelude = (-(uintptr_t)d) & 31;
    if(prelude) {
        shz_memcpy4_offset2_sh4_(d, s, prelude);
        bytes -= prelude;
        d     += prelude;
        s     += prelude;
    }

    size_t lines = bytes >> 5;
    if(lines) {
        const shz_alias_uint32_t* w = (const shz_alias_uint32_t*)(s - 2);
        uint8_t*  dl = d;
        uintptr_t ahead, a0, a1, a2, a3, a4, a5, a6, a7, a8;

        asm(R"(
            mov.l     @%[w]+, %[a0]
            mov       %[w], %[p]
            add       #64, %[p]
        1:
            pref      @%[p]
            mov.l     @%[w]+, %[a1]
            mov.l     @%[w]+, %[a2]
            xtrct     %[a1], %[a0]
            mov.l     @%[w]+, %[a3]
            xtrct     %[a2], %[a1]
            mov.l     @%[w]+, %[a4]
            xtrct     %[a3], %[a2]
            mov.l     @%[w]+, %[a5]
            xtrct     %[a4], %[a3]
            mov.l     @%[w]+, %[a6]
            xtrct     %[a5], %[a4]
            mov.l     @%[w]+, %[a7]
            xtrct     %[a6], %[a5]
            mov.l     @%[w]+, %[a8]
            xtrct     %[a7], %[a6]
            movca.l   %[a0], @%[d]
            xtrct     %[a8], %[a7]
            mov.l     %[a1], @(4, %[d])
            mov       %[a8], %[a0]
            mov.l     %[a2], @(8, %[d])
            add       #32, %[p]
            mov.l     %[a3], @(12, %[d])
            dt        %[n]
            mov.l     %[a4], @(16, %[d])
            mov.l     %[a5], @(20, %[d])
            mov.l     %[a6], @(24, %[d])
            mov.l     %[a7], @(28, %[d])
            bf.s      1b
            add       #32, %[d]
        )"
        : [w] "+&r" (w), [d] "+&r" (dl), [n] "+&r" (lines), [p] "=&r" (ahead),
          [a0] "=&z" (a0), [a1] "=&r" (a1), [a2] "=&r" (a2), [a3] "=&r" (a3), [a4] "=&r" (a4),
          [a5] "=&r" (a5), [a6] "=&r" (a6), [a7] "=&r" (a7), [a8] "=&r" (a8),
          "=m" (*((uint8_t (*)[])d))
        : "m" (*((const uint8_t (*)[])s))
        : "t");
    }

    if(bytes & 31)
        shz_memcpy4_offset2_sh4_(d + (bytes & ~31), s + (bytes & ~31), bytes & 31);

    return dst;
}

SHZ_ALIGNAS(32)
SHZ_NO_INLINE void* shz_memcpy_offset2_sh4_(      void* SHZ_RESTRICT dst,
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

    return shz_memcpy_misaligned_dispatch_sh4_(dst, src, bytes);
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

SHZ_ALIGNAS(32)
void* shz_memset_large_sh4_(void* dst, int value, size_t bytes) SHZ_NOEXCEPT {
    uint8_t* d = (uint8_t*)dst;
    uint32_t v = (uint8_t)value;

    assert(bytes >= 96);

    v |= v << 8;
    v |= v << 16;

    if(SHZ_UNLIKELY((uintptr_t)d & 0x7)) {
        if((uintptr_t)d & 0x1) {
            *d++ = v;
            --bytes;
        }

        if((uintptr_t)d & 0x2) {
            *(shz_alias_uint16_t*)d = v;
            d     += 2;
            bytes -= 2;
        }

        if((uintptr_t)d & 0x4) {
            *(shz_alias_uint32_t*)d = v;
            d     += 4;
            bytes -= 4;
        }
    }

    size_t   blocks = bytes & ~0x7;
    uint32_t v4[2]  = { v, v };
    uint64_t v8;

    __builtin_memcpy(&v8, v4, sizeof(v8));

    if(blocks < 32)
        __builtin_unreachable();

    shz_memset8_sh4(d, v8, blocks);

    if(bytes & 0x7) {
        d += blocks;

        if(bytes & 0x4) {
            *(shz_alias_uint32_t*)d = v;
            d += 4;
        }

        if(bytes & 0x2) {
            *(shz_alias_uint16_t*)d = v;
            d += 2;
        }

        if(bytes & 0x1)
            *d = v;
    }

    return dst;
}

SHZ_ALIGNAS(32)
void* shz_memset_runtime_sh4_(void* dst, int value, size_t bytes) SHZ_NOEXCEPT {
    return shz_memset(dst, value, bytes);
}
