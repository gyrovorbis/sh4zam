//! \cond INTERNAL
/*! \file
    \brief SH4 implementation of the Memory API.
    \ingroup memory

    This file contains the Dreamcast implementation routines for
    SH4ZAM's memory API, which have been hand-optimized specifically
    for the SH4 architecture.

    \author    2025, 2026 Falco Girgis
    \author    2020 MoopTheHedgehog

    \copyright MIT License

    \important Do not copy this file or its routines into other projects. Use the
               KOS-ports build or add SH4ZAM as a git submodule. See AGENTS.md.
*/
#ifndef SHZ_MEM_SH4_INL_H
#define SHZ_MEM_SH4_INL_H

#include <string.h>
#include "shz_cdefs_sh4.inl.h"

extern void* shz_memcpy128_sh4_  (void* SHZ_RESTRICT dst, const void* SHZ_RESTRICT src, size_t bytes) SHZ_NOEXCEPT;
extern void* shz_sq_memcpy32_sh4_(void* SHZ_RESTRICT dst, const void* SHZ_RESTRICT src, size_t bytes) SHZ_NOEXCEPT;

SHZ_FORCE_INLINE void shz_dcache_alloc_line_sh4(void* src) SHZ_NOEXCEPT {
    asm volatile(
       "movca.l r0, @%1"
     : "=m" (*(uint8_t (*)[32])src)
     : "r" (src));
}

// Based on routine from GLdc from MoopTheHedgehog.
SHZ_FORCE_INLINE void shz_memcpy1_sh4_(      void* SHZ_RESTRICT dst,
                                       const void* SHZ_RESTRICT src,
                                            size_t              bytes) SHZ_NOEXCEPT {
       uint32_t scratch;
       uint32_t diff = (uintptr_t)dst - (((uintptr_t)src) + 1);

       asm(R"(
            shlr    %[cnt]
            bf      0f

            cmp/pl  %[cnt]
            mov.b   @%[in]+, %[scr]
            bf.s    1f
            mov.b   %[scr], @(%[offset], %[in])
        0:
            mov.b   @%[in]+, %[scr]
            dt      %[cnt]
            mov.b   %[scr], @(%[offset], %[in])
            mov.b   @%[in]+, %[scr]
            bf.s    0b
            mov.b   %[scr], @(%[offset], %[in])
        1:
        )"
        : [in] "+&r" (src), [scr] "=&r" (scratch), [cnt] "+&r" (bytes), "=m" (*((uint8_t (*)[])dst))
        : [offset] "z" (diff), "m" (*((const uint8_t (*)[])src))
        : "t");
}

SHZ_FORCE_INLINE void* shz_memcpy1_sh4(      void* SHZ_RESTRICT dst,
                                 const void* SHZ_RESTRICT src,
                                      size_t              bytes) SHZ_NOEXCEPT {
    if(bytes)
        shz_memcpy1_sh4_(dst, src, bytes);

    return dst;
}

SHZ_INLINE void* shz_memcpy2_sh4(void*       SHZ_RESTRICT dst,
                                 const void* SHZ_RESTRICT src,
                                      size_t              bytes) SHZ_NOEXCEPT {
    const shz_alias_uint16_t* s = (const shz_alias_uint16_t*)src;
          shz_alias_uint16_t* d = (      shz_alias_uint16_t*)dst;

    assert(!(bytes % 2));
    SHZ_ASSERT_ALIGNED(dst, 2);
    SHZ_ASSERT_ALIGNED(src, 2);

    bytes >>= 1;

    size_t blocks = bytes >> 3; // Block size of 16 bytes

    if(blocks) {
        s += 8;

        do {
            const uint16_t r0 = *(--s);
            const uint16_t r1 = *(--s);
            const uint16_t r2 = *(--s);
            const uint16_t r3 = *(--s);
            const uint16_t r4 = *(--s);
            const uint16_t r5 = *(--s);
            const uint16_t r6 = *(--s);
            const uint16_t r7 = *(--s);
            s += 16;
            *d++ = r7;
            *d++ = r6;
            *d++ = r5;
            *d++ = r4;
            *d++ = r3;
            *d++ = r2;
            *d++ = r1;
            *d++ = r0;
        } while(SHZ_LIKELY(--blocks));
        s -= 8;
        bytes &= 0x7;
    }

    if(SHZ_LIKELY(bytes)) {
       uint32_t diff = (uintptr_t)d - (((uintptr_t)s) + 2);
       uintptr_t scratch;

        asm(R"(
            .align 2
            0:
                dt      %[cnt]
                mov.w   @%[in]+, %[scr]
                bf.s    0b
                mov.w   %[scr], @(%[offset], %[in])
        )"
        : [scr] "=&r" (scratch), [in] "+&r" (s),
          [cnt] "+&r" (bytes), "=m" (*((uint8_t (*)[])d))
        : [offset] "z" (diff), "m" (*((const uint8_t (*)[])s))
        : "t");
    }

    return dst;
}

SHZ_INLINE void* shz_memcpy4_sh4(void*       SHZ_RESTRICT dst,
                                 const void* SHZ_RESTRICT src,
                                 size_t                   bytes) SHZ_NOEXCEPT {
    const shz_alias_uint32_t* s = (const shz_alias_uint32_t*)src;
          shz_alias_uint32_t* d = (      shz_alias_uint32_t*)dst;

    assert(!(bytes % 4));
    SHZ_ASSERT_ALIGNED(dst, 4);
    SHZ_ASSERT_ALIGNED(src, 4);

    bytes >>= 2;

    size_t blocks = bytes >> 3;

   if(blocks) {
        s += 8;

        do {
            const uint32_t r0 = *(--s);
            const uint32_t r1 = *(--s);
            const uint32_t r2 = *(--s);
            const uint32_t r3 = *(--s);
            const uint32_t r4 = *(--s);
            const uint32_t r5 = *(--s);
            const uint32_t r6 = *(--s);
            const uint32_t r7 = *(--s);
            s += 16;
            *d++ = r7;
            *d++ = r6;
            *d++ = r5;
            *d++ = r4;
            *d++ = r3;
            *d++ = r2;
            *d++ = r1;
            *d++ = r0;
        } while(SHZ_LIKELY(--blocks));
        s -= 8;
        bytes &= 0x7;
    }

    if(SHZ_LIKELY(bytes)) {
       uint32_t diff = (uintptr_t)d - (((uintptr_t)s) + 4);
       uintptr_t scratch;

        asm(R"(
            .align 2
            0:
                dt      %[cnt]
                mov.l   @%[in]+, %[scr]
                bf.s    0b
                mov.l   %[scr], @(%[offset], %[in])
        )"
        : [scr] "=&r" (scratch), [in] "+&r" (s),
          [cnt] "+&r" (bytes), "=m" (*((uint8_t (*)[])d))
        : [offset] "z" (diff), "m" (*((const uint8_t (*)[])s))
        : "t");
    }

    return dst;
}

SHZ_INLINE void* shz_memcpy8_sh4(      void* SHZ_RESTRICT dst,
                                 const void* SHZ_RESTRICT src,
                                      size_t              bytes) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
          shz_alias_uint64_t* d = (      shz_alias_uint64_t*)dst;
    const shz_alias_uint64_t* s = (const shz_alias_uint64_t*)src;

    assert(!(bytes % 8));
    SHZ_ASSERT_ALIGNED(dst, 8);
    SHZ_ASSERT_ALIGNED(src, 8);

    bytes >>= 3;
    size_t blocks = bytes >> 3;

    if(blocks) {
        uintptr_t ahead;

        asm(R"(
            mov       %[s], %[p]
            fschg
            add       #32, %[p]
        1:
            pref      @%[p]
            fmov.d    @%[s]+, dr0
            pref      @%[d]
            fmov.d    @%[s]+, dr2
            fmov.d    @%[s]+, dr4
            fmov.d    @%[s]+, dr6
            add       #32, %[d]
            fmov.d    @%[s]+, dr8
            pref      @%[d]
            fmov.d    @%[s]+, dr10
            fmov.d    @%[s]+, dr12
            add       #32, %[d]
            fmov.d    @%[s]+, dr14
            fmov.d    dr14, @-%[d]
            fmov.d    dr12, @-%[d]
            fmov.d    dr10, @-%[d]
            fmov.d    dr8,  @-%[d]
            fmov.d    dr6,  @-%[d]
            fmov.d    dr4,  @-%[d]
            fmov.d    dr2,  @-%[d]
            dt        %[n]
            fmov.d    dr0,  @-%[d]
            add       #64, %[p]
            pref      @%[s]
            bf.s      1b
            add       #64, %[d]
            fschg
        )"
        : [s] "+r" (s), [d] "+r" (d), [n] "+r" (blocks), [p] "=&r" (ahead),
          "=m" (*((uint8_t (*)[])d))
        : "m" (*((const uint8_t (*)[])s))
        : "t", "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
               "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15");

        bytes &= 0x7;
    }

    if(SHZ_LIKELY(bytes)) {
       uint32_t diff = (uintptr_t)d - (((uintptr_t)s) + 8);

        asm(R"(
                fschg
            0:
                dt       %[cnt]
                fmov.d   @%[in]+, dr4
                bf.s     0b
                fmov.d   dr4, @(%[offset], %[in])
                fschg
        )"
        : [in] "+&r" (s), [cnt] "+&r" (bytes), "=m" (*((uint8_t (*)[])d))
        : [offset] "z" (diff), "m" (*((const uint8_t (*)[])s))
        : "t", "fr4", "fr5");
    }

    return dst;
}

SHZ_INLINE void* shz_memset8_sh4(void* dst, uint64_t value, size_t bytes) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    uintptr_t start  = (uintptr_t)dst;
    uintptr_t end    = start + bytes;
    uintptr_t lstart = (start + 31) & ~(uintptr_t)31;
    uintptr_t lend   = end & ~(uintptr_t)31;
    uint8_t*  p      = (uint8_t*)end;
    uint8_t*  q;

    assert(!(bytes % 8));
    SHZ_ASSERT_ALIGNED(dst, 8);

    if(lstart >= lend)
        lstart = lend = start;

    size_t tail  = (end - lend) >> 3;
    size_t lines = (lend - lstart) >> 5;
    size_t head  = (lstart - start) >> 3;

    asm(R"(
        lds       %[lo], fpul
        fschg
        fsts      fpul, fr4
        lds       %[hi], fpul
        tst       %[tail], %[tail]
        fsts      fpul, fr5
        bt        2f
    1:
        dt        %[tail]
        bf.s      1b
        fmov.d    dr4, @-%[p]
    2:
        tst       %[n], %[n]
        bt        4f
    3:
        mov       %[p], %[q]
        add       #-32, %[p]
        movca.l   r0, @%[p]
        mov.l     %[hi], @(4, %[p])
        dt        %[n]
        fmov.d    dr4, @-%[q]
        fmov.d    dr4, @-%[q]
        bf.s      3b
        fmov.d    dr4, @-%[q]
    4:
        tst       %[head], %[head]
        bt        6f
    5:
        dt        %[head]
        bf.s      5b
        fmov.d    dr4, @-%[p]
    6:
        fschg
    )"
    : [p] "+&r" (p), [q] "=&r" (q), [n] "+&r" (lines),
      [tail] "+&r" (tail), [head] "+&r" (head),
      "=m" (*((uint8_t (*)[])dst))
    : [lo] "z" ((uint32_t)value), [hi] "r" ((uint32_t)(value >> 32))
    : "t", "fpul", "fr4", "fr5");

    return dst;
}

SHZ_COLD
SHZ_FORCE_INLINE void* shz_memcpy32_sh4(      void* SHZ_RESTRICT dst,
                                        const void* SHZ_RESTRICT src,
                                        size_t                   bytes) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
          shz_alias_uint64_t* d = (      shz_alias_uint64_t*)dst;
    const shz_alias_uint64_t* s = (const shz_alias_uint64_t*)src;

    SHZ_PREFETCH(s);

    assert(!(bytes % 32));
    SHZ_ASSERT_ALIGNED(dst, 32);
    SHZ_ASSERT_ALIGNED(src, 8);

    size_t cnt = (bytes >> 5);
    size_t rem = (cnt & 0x3);

    if(SHZ_LIKELY(rem)) {
        const shz_alias_uint64_t* p = s;

        asm(R"(
            fschg
            add       #32, %[p]
        1:
            fmov.d    @%[s]+, dr4
            dt        %[n]
            pref      @%[p]
            add       #32, %[p]
            fmov.d    @%[s]+, dr6
            fmov.d    @%[s]+, dr8
            fmov.d    @%[s]+, dr10
            movca.l   r0, @%[d]
            add       #32, %[d]
            fmov.d    dr10, @-%[d]
            fmov.d    dr8,  @-%[d]
            fmov.d    dr6,  @-%[d]
            fmov.d    dr4,  @-%[d]
            bf.s      1b
            add       #32, %[d]
            fschg
        )"
        : [s] "+r" (s), [d] "+r" (d), [p] "+r" (p), [n] "+r" (rem),
          "=m" (*((uint8_t (*)[])d))
        : "m" (*((const uint8_t (*)[])s))
        : "t", "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "fr10", "fr11");
    }

    if((cnt >>= 2))
        shz_memcpy128_sh4_(d, s, (cnt << 7));

    return dst;
}

SHZ_FORCE_INLINE void* shz_sq_memcpy32_sh4(      void* SHZ_RESTRICT dst,
                                           const void* SHZ_RESTRICT src,
                                           size_t                   bytes) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_SZ_(0);
    assert(!(bytes & 31));
    SHZ_ASSERT_ALIGNED(dst, 4);
    SHZ_ASSERT_ALIGNED(src, 8);

    return shz_sq_memcpy32_sh4_(dst, src, bytes);
}

SHZ_FORCE_INLINE void* shz_sq_memcpy32_xmtrx_sh4(      void* SHZ_RESTRICT dst,
                                                 const void* SHZ_RESTRICT src,
                                                 size_t                   bytes) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    void* ret = dst;

    assert(!(bytes % 32));
    SHZ_ASSERT_ALIGNED(dst, 8);
    SHZ_ASSERT_ALIGNED(src, 8);

    bytes >>= 5;

    if(bytes) {
        uintptr_t pref;

        asm volatile(R"(
            pref    @%[src]
            add     #-32, %[dst]
            mov     %[src], %[pref]
            fschg
            add     #32, %[pref]
        1:
            fmov.d  @%[src]+, xd0
            add     #64, %[dst]
            fmov.d  @%[src]+, xd2
            dt      %[blks]          ! while(n--)
            fmov.d  @%[src]+, xd4
            fmov.d  @%[src]+, xd6
            pref    @%[pref]
            add     #32, %[pref]
            fmov.d  xd6, @-%[dst]
            fmov.d  xd4, @-%[dst]
            fmov.d  xd2, @-%[dst]
            fmov.d  xd0, @-%[dst]
            bf.s    1b
            pref    @%[dst]          ! Fire off store queue
            fschg
        )"
        : [dst] "+r" (dst), [src] "+&r" (src), [blks] "+r" (bytes),
          "=m" (*(uint8_t (*)[])dst), [pref] "=r" (pref)
        : "m" (*(const uint8_t (*)[])src)
        : "t");
    }

    return ret;
}

SHZ_FORCE_INLINE void* shz_memcpy64_sh4(      void* SHZ_RESTRICT dst,
                                        const void* SHZ_RESTRICT src,
                                             size_t              bytes) SHZ_NOEXCEPT {

    assert(!(bytes & 63));
    SHZ_ASSERT_ALIGNED(dst, 32);
    SHZ_ASSERT_ALIGNED(src, 8);

    return shz_memcpy32_sh4(dst, src, bytes);
}

SHZ_FORCE_INLINE void* shz_memcpy128_sh4(      void* SHZ_RESTRICT dst,
                                         const void* SHZ_RESTRICT src,
                                             size_t               bytes) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_SZ_(0);
    assert(!(bytes % 128));
    SHZ_ASSERT_ALIGNED(dst, 32);
    SHZ_ASSERT_ALIGNED(src, 8);

    return shz_memcpy128_sh4_(dst, src, bytes);
}

SHZ_FORCE_INLINE void* shz_memcpy_sh4(      void* SHZ_RESTRICT dst,
                                      const void* SHZ_RESTRICT src,
                                          size_t               bytes) SHZ_NOEXCEPT {
    const uint8_t *s = (const uint8_t *)src;
          uint8_t *d = (      uint8_t *)dst;
    size_t copied;

    if(bytes < 32) {
        (memcpy)(d, s, bytes);
    } else {
        SHZ_PREFETCH(src);

        uintptr_t src_unalign = ((uintptr_t)s & 0x3);
        if(src_unalign) {
            (memcpy)(d, s, bytes);
            return dst;
        }

        uintptr_t prelude = ((uintptr_t)d & 31);
        if(prelude) {
            copied = 32 - prelude;
            shz_memcpy1_sh4_(d, s, copied);
            bytes -= copied;
            d     += copied;
            s     += copied;
        }

        copied = 0;
        if(SHZ_IS_ALIGNED(s, 8)) {
            if(SHZ_LIKELY(bytes >= 32)) {
                copied = bytes & ~31;
                shz_memcpy32_sh4(d, s, copied);
            } else if(bytes >= 8) {
                copied = bytes & ~7;
                shz_memcpy8_sh4(d, s, copied);
            }
        } else if(bytes >= 4 && SHZ_IS_ALIGNED(s, 4)) {
            copied = bytes & ~3;
            shz_memcpy4_sh4(d, s, copied);
        } else if(bytes >= 2 && SHZ_IS_ALIGNED(s, 2)) {
            copied = bytes & ~1;
            shz_memcpy2_sh4(d, s, copied);
        } else {
            (memcpy)(d, s, bytes);
            return dst;
        }

        bytes -= copied;
        if(bytes) {
            s += copied;
            SHZ_PREFETCH(s);
            d += copied;
            shz_memcpy1_sh4_(d, s, bytes);
        }
    }

    return dst;
}

SHZ_FORCE_INLINE void* shz_memmove_sh4(void* dst, const void* src, size_t bytes) SHZ_NOEXCEPT {
    if((uintptr_t)dst + bytes <= (uintptr_t)src || (uintptr_t)src + bytes <= (uintptr_t)dst)
        return shz_memcpy(dst, src, bytes);
    else
        return memmove(dst, src, bytes);
}

SHZ_INLINE void shz_memcpy2_8_sh4(      void* SHZ_RESTRICT dst,
                                  const void* SHZ_RESTRICT src) SHZ_NOEXCEPT {
    SHZ_ASSERT_ALIGNED(dst, 2);
    SHZ_ASSERT_ALIGNED(src, 2);

    asm(R"(
        mov.w   @%[s]+, r0
        mov.w   @%[s]+, r1
        mov.w   @%[s]+, r2
        mov.w   @%[s]+, r3
        mov.w   @%[s]+, r4
        mov.w   @%[s]+, r5
        mov.w   @%[s]+, r6
        mov.w   @%[s]+, r7
        add     #16, %[d]
        mov.w   r7, @-%[d]
        mov.w   r6, @-%[d]
        mov.w   r5, @-%[d]
        mov.w   r4, @-%[d]
        mov.w   r3, @-%[d]
        mov.w   r2, @-%[d]
        mov.w   r1, @-%[d]
        mov.w   r0, @-%[d]
    )"
    : [s] "+&r" (src), "=m" (*(uint8_t (*)[16])dst)
    : [d] "u" (dst), "m" (*(const uint8_t (*)[16])src)
    : "r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7");
}

SHZ_INLINE void shz_memcpy2_16_sh4(      void* SHZ_RESTRICT dst,
                                   const void* SHZ_RESTRICT src) SHZ_NOEXCEPT {
    SHZ_ASSERT_ALIGNED(dst, 2);
    SHZ_ASSERT_ALIGNED(src, 2);

    asm(R"(
        mov.w   @%[s]+, r0
        mov.w   @%[s]+, r1
        mov.w   @%[s]+, r2
        mov.w   @%[s]+, r3
        mov.w   @%[s]+, r4
        mov.w   @%[s]+, r5
        mov.w   @%[s]+, r6
        mov.w   @%[s]+, r7
        add     #16, %[d]
        mov.w   r7, @-%[d]
        mov.w   r6, @-%[d]
        mov.w   r5, @-%[d]
        mov.w   r4, @-%[d]
        mov.w   r3, @-%[d]
        mov.w   r2, @-%[d]
        mov.w   r1, @-%[d]
        mov.w   r0, @-%[d]
        mov.w   @%[s]+, r0
        mov.w   @%[s]+, r1
        mov.w   @%[s]+, r2
        mov.w   @%[s]+, r3
        mov.w   @%[s]+, r4
        mov.w   @%[s]+, r5
        mov.w   @%[s]+, r6
        mov.w   @%[s]+, r7
        add     #32, %[d]
        mov.w   r7, @-%[d]
        mov.w   r6, @-%[d]
        mov.w   r5, @-%[d]
        mov.w   r4, @-%[d]
        mov.w   r3, @-%[d]
        mov.w   r2, @-%[d]
        mov.w   r1, @-%[d]
        mov.w   r0, @-%[d]
    )"
    : [d] "+r" (dst), [s] "+r" (src), "=m" (*(uint8_t (*)[32])dst)
    : "m" (*(uint8_t (*)[32])src)
    : "r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7");
}

SHZ_INLINE void shz_memset2_16_sh4(void* dst, uint16_t value) SHZ_NOEXCEPT {
    SHZ_ASSERT_ALIGNED(dst, 2);

    asm(R"(
        add     #32, %1
        mov.w   %2, @-%1
        mov.w   %2, @-%1
        mov.w   %2, @-%1
        mov.w   %2, @-%1
        mov.w   %2, @-%1
        mov.w   %2, @-%1
        mov.w   %2, @-%1
        mov.w   %2, @-%1
        mov.w   %2, @-%1
        mov.w   %2, @-%1
        mov.w   %2, @-%1
        mov.w   %2, @-%1
        mov.w   %2, @-%1
        mov.w   %2, @-%1
        mov.w   %2, @-%1
        mov.w   %2, @-%1
    )"
    : "=m" (*(uint8_t (*)[32])dst)
    : "u" (dst), "r" (value));
}

SHZ_INLINE void shz_memcpy4_16_sh4(      void* SHZ_RESTRICT dst,
                                   const void* SHZ_RESTRICT src) SHZ_NOEXCEPT {
    SHZ_ASSERT_ALIGNED(src, 4);
    SHZ_ASSERT_ALIGNED(dst, 4);

    asm(R"(
        mov.l   @%[s]+, r0
        mov.l   @%[s]+, r1
        mov.l   @%[s]+, r2
        mov.l   @%[s]+, r3
        mov.l   r0, @%[d]
        mov.l   r1, @( 4, %[d])
        mov.l   r2, @( 8, %[d])
        mov.l   r3, @(12, %[d])
        mov.l   @%[s]+, r0
        mov.l   @%[s]+, r1
        mov.l   @%[s]+, r2
        mov.l   @%[s]+, r3
        mov.l   r0, @(16, %[d])
        mov.l   r1, @(20, %[d])
        mov.l   r2, @(24, %[d])
        mov.l   r3, @(28, %[d])
        mov.l   @%[s]+, r0
        mov.l   @%[s]+, r1
        mov.l   @%[s]+, r2
        mov.l   @%[s]+, r3
        mov.l   r0, @(32, %[d])
        mov.l   r1, @(36, %[d])
        mov.l   r2, @(40, %[d])
        mov.l   r3, @(44, %[d])
        mov.l   @%[s]+, r0
        mov.l   @%[s]+, r1
        mov.l   @%[s]+, r2
        mov.l   @%[s]+, r3
        mov.l   r0, @(48, %[d])
        mov.l   r1, @(52, %[d])
        mov.l   r2, @(56, %[d])
        mov.l   r3, @(60, %[d])
        add     #-64, %[s]
    )"
    : "=m" (*(uint8_t (*)[64])dst)
    : [s] "u" (src), [d] "r" (dst), "m" (*(const uint8_t (*)[64])src)
    : "r0", "r1", "r2", "r3");
}

SHZ_INLINE void shz_memcpy32_1_sh4(      void* SHZ_RESTRICT dst,
                                   const void* SHZ_RESTRICT src) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
          shz_alias_uint64_t* d = (      shz_alias_uint64_t*)dst;
    const shz_alias_uint64_t* s = (const shz_alias_uint64_t*)src;

    SHZ_ASSERT_ALIGNED(dst, 32);
    SHZ_ASSERT_ALIGNED(src, 8);

    SHZ_PREFETCH(s);

    asm(R"(
        fschg
        fmov.d    @%[s]+, dr4
        fmov.d    @%[s]+, dr6
        fmov.d    @%[s]+, dr8
        fmov.d    @%[s]+, dr10
        movca.l   r0, @%[d]
        add       #32, %[d]
        fmov.d    dr10, @-%[d]
        fmov.d    dr8,  @-%[d]
        fmov.d    dr6,  @-%[d]
        fmov.d    dr4,  @-%[d]
        fschg
    )"
    : [s] "+r" (s), [d] "+r" (d),
      "=m" (*(uint8_t (*)[32])dst)
    : "m" (*(const uint8_t (*)[32])src)
    : "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "fr10", "fr11");
}

SHZ_INLINE void shz_memswap32_1_sh4(void* SHZ_RESTRICT p1,
                                    void* SHZ_RESTRICT p2) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    shz_alias_uint32_t (*a)[8] = (shz_alias_uint32_t (*)[8])p1;
    shz_alias_uint32_t (*b)[8] = (shz_alias_uint32_t (*)[8])p2;

    SHZ_ASSERT_ALIGNED(p1, 8);
    SHZ_ASSERT_ALIGNED(p2, 8);

    SHZ_PREFETCH(b);

    asm(R"(
        fschg
        fmov.d  @%[a]+, dr0
        fmov.d  @%[a]+, dr2
        fmov.d  @%[a]+, dr4
        fmov.d  @%[a]+, dr6

        fmov.d  @%[b]+, dr8
        fmov.d  @%[b]+, dr10
        fmov.d  @%[b]+, dr12
        fmov.d  @%[b]+, dr14

        fmov.d  dr14, @-%[a]
        fmov.d  dr12, @-%[a]
        fmov.d  dr10, @-%[a]
        fmov.d  dr8,  @-%[a]

        fmov.d  dr6, @-%[b]
        fmov.d  dr4, @-%[b]
        fmov.d  dr2, @-%[b]
        fmov.d  dr0, @-%[b]
        fschg
    )"
    : "+m" (*(uint8_t (*)[32])a), "+m" (*(uint8_t (*)[32])b)
    : [a] "r" (a), [b] "r" (b)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15");
}

SHZ_INLINE void shz_memswap32_1_xmtrx_sh4(void* SHZ_RESTRICT p1,
                                          void* SHZ_RESTRICT p2) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    shz_alias_uint32_t (*a)[8] = (shz_alias_uint32_t (*)[8])p1;
    shz_alias_uint32_t (*b)[8] = (shz_alias_uint32_t (*)[8])p2;

    SHZ_ASSERT_ALIGNED(p1, 8);
    SHZ_ASSERT_ALIGNED(p2, 8);

    SHZ_PREFETCH(b);

    asm volatile(R"(
        fschg
        fmov.d  @%[a]+, xd0
        fmov.d  @%[a]+, xd2
        fmov.d  @%[a]+, xd4
        fmov.d  @%[a]+, xd6

        fmov.d  @%[b]+, xd8
        fmov.d  @%[b]+, xd10
        fmov.d  @%[b]+, xd12
        fmov.d  @%[b]+, xd14

        fmov.d  xd14, @-%[a]
        fmov.d  xd12, @-%[a]
        fmov.d  xd10, @-%[a]
        fmov.d  xd8,  @-%[a]

        fmov.d  xd6, @-%[b]
        fmov.d  xd4, @-%[b]
        fmov.d  xd2, @-%[b]
        fmov.d  xd0, @-%[b]
        fschg
    )"
    : "+m" (*(uint8_t (*)[32])a), "+m" (*(uint8_t (*)[32])b)
    : [a] "r" (a), [b] "r" (b));
}

SHZ_INLINE void* shz_sq_memcpy32_1_sh4(      void* SHZ_RESTRICT dst,
                                       const void* SHZ_RESTRICT src) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    const shz_alias_uint32_t* s = (const shz_alias_uint32_t*)src;
          shz_alias_uint32_t* d = (      shz_alias_uint32_t*)dst;

    SHZ_ASSERT_ALIGNED(s, 8);
    SHZ_ASSERT_ALIGNED(d, 8);

    asm volatile(R"(
        fschg
        fmov.d @%[src]+, dr0
        fmov.d @%[src]+, dr2
        fmov.d @%[src]+, dr4
        fmov.d @%[src]+, dr6
        add    #32, %[dst]
        fmov.d dr6, @-%[dst]
        fmov.d dr4, @-%[dst]
        fmov.d dr2, @-%[dst]
        fmov.d dr0, @-%[dst]
        pref   @%[dst]          ! Fire off store queue
        fschg
    )"
    : [src] "+r" (s), [dst] "+r" (d),
      "=m" (*(uint8_t (*)[32])d)
    : "m" (*(const uint8_t (*)[32])s)
    : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7");

    return dst;
}

SHZ_INLINE void* shz_sq_memcpy32_1_xmtrx_sh4(      void* SHZ_RESTRICT dst,
                                             const void* SHZ_RESTRICT src) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);
    const shz_alias_uint32_t* s = (const shz_alias_uint32_t*)src;
          shz_alias_uint32_t* d = (      shz_alias_uint32_t*)dst;

    SHZ_ASSERT_ALIGNED(s, 8);
    SHZ_ASSERT_ALIGNED(d, 8);

    asm volatile(R"(
        fschg
        fmov.d @%[src]+, xd0
        fmov.d @%[src]+, xd2
        fmov.d @%[src]+, xd4
        fmov.d @%[src]+, xd6
        add    #32, %[dst]
        fmov.d xd6, @-%[dst]
        fmov.d xd4, @-%[dst]
        fmov.d xd2, @-%[dst]
        fmov.d xd0, @-%[dst]
        pref   @%[dst]          ! Fire off store queue
        fschg
    )"
    : [src] "+r" (s), [dst] "+r" (d),
      "=m" (*(uint8_t (*)[32])d)
    : "m" (*(const uint8_t (*)[32])s));

    return dst;
}

#endif
