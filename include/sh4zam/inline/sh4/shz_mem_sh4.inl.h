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

#define shz_memcpy_(dst, src, bytes) \
    (shz_memcpy_sh4)((dst), (src), (bytes), SHZ_ALIGNOF_DEREF(dst), SHZ_ALIGNOF_DEREF(src))

#define shz_memmove_(dst, src, bytes) \
    (shz_memmove_sh4)((dst), (src), (bytes), SHZ_ALIGNOF_DEREF(dst), SHZ_ALIGNOF_DEREF(src))

#define shz_memset_(dst, value, bytes) \
    (shz_memset_sh4)((dst), (value), (bytes), SHZ_ALIGNOF_DEREF(dst))

extern void* shz_memcpy128_sh4_              (void* SHZ_RESTRICT dst, const void* SHZ_RESTRICT src, size_t bytes) SHZ_NOEXCEPT;
extern void* shz_sq_memcpy32_sh4_            (void* SHZ_RESTRICT dst, const void* SHZ_RESTRICT src, size_t bytes) SHZ_NOEXCEPT;
extern void* shz_memcpy4_offset13_big_sh4_   (void* SHZ_RESTRICT dst, const void* SHZ_RESTRICT src, size_t bytes) SHZ_NOEXCEPT;
extern void* shz_memcpy4_offset2_big_sh4_    (void* SHZ_RESTRICT dst, const void* SHZ_RESTRICT src, size_t bytes) SHZ_NOEXCEPT;
extern void* shz_memcpy_misaligned_sh4_      (void* SHZ_RESTRICT dst, const void* SHZ_RESTRICT src, size_t bytes) SHZ_NOEXCEPT;
extern void* shz_memcpy_offset2_sh4_         (void* SHZ_RESTRICT dst, const void* SHZ_RESTRICT src, size_t bytes) SHZ_NOEXCEPT;
extern void* shz_memcpy_misaligned_small_sh4_(void* SHZ_RESTRICT dst, const void* SHZ_RESTRICT src, size_t bytes) SHZ_NOEXCEPT;
extern void* shz_memcpy_large_sh4_           (void* SHZ_RESTRICT dst, const void* SHZ_RESTRICT src, size_t bytes) SHZ_NOEXCEPT;
extern void* shz_memcpy_fmov_lines_sh4_      (void* SHZ_RESTRICT dst, const void* SHZ_RESTRICT src, size_t bytes) SHZ_NOEXCEPT;
extern void* shz_memmove_sh4_                (void* dst, const void* src, size_t bytes) SHZ_NOEXCEPT;
extern void* shz_memmove_small_fwd_sh4_      (void* dst, const void* src, size_t bytes) SHZ_NOEXCEPT;
extern void* shz_memmove_small_bwd_sh4_      (void* dst, const void* src, size_t bytes) SHZ_NOEXCEPT;
extern void* shz_memmove_large_fwd_sh4_      (void* dst, const void* src, size_t bytes) SHZ_NOEXCEPT;
extern void* shz_memmove_large_bwd_sh4_      (void* dst, const void* src, size_t bytes) SHZ_NOEXCEPT;
extern void* shz_memset_large_sh4_           (void* dst, int value, size_t bytes) SHZ_NOEXCEPT;

SHZ_FORCE_INLINE void shz_dcache_alloc_line_sh4(void* src) SHZ_NOEXCEPT {
    asm volatile(
       "movca.l r0, @%1"
     : "=m" (*(uint8_t (*)[32])src)
     : "r" (src));
}

SHZ_FORCE_INLINE void shz_memcpy1_sh4_(      void* SHZ_RESTRICT dst,
                                       const void* SHZ_RESTRICT src,
                                            size_t              bytes) SHZ_NOEXCEPT {
       uint32_t  a, b;
       uintptr_t o2;
       uintptr_t end = (uintptr_t)dst + bytes;
       uintptr_t o1  = (uintptr_t)src - (uintptr_t)dst - 1;

       asm(R"(
            shlr    %[cnt]
            bf.s    0f
            mov     %[o1], %[o2]
            mov.b   @(r0, %[o1]), %[a]
            mov.b   %[a], @-r0
        0:
            tst     %[cnt], %[cnt]
            bt.s    2f
            add     #-1, %[o2]
        1:
            mov.b   @(r0, %[o1]), %[a]
            mov.b   @(r0, %[o2]), %[b]
            dt      %[cnt]
            mov.b   %[a], @-r0
            bf.s    1b
            mov.b   %[b], @-r0
        2:
        )"
        : "+z" (end), [cnt] "+&r" (bytes), [a] "=&r" (a), [b] "=&r" (b), [o2] "=&r" (o2),
          "=m" (*((uint8_t (*)[])dst))
        : [o1] "r" (o1), "m" (*((const uint8_t (*)[])src))
        : "t");
}

SHZ_FORCE_INLINE void* shz_memcpy1_sh4(      void* SHZ_RESTRICT dst,
                                       const void* SHZ_RESTRICT src,
                                            size_t              bytes) SHZ_NOEXCEPT {
    if(__builtin_constant_p(bytes) && bytes <= 16) {
              uint8_t* SHZ_RESTRICT d = (      uint8_t* SHZ_RESTRICT)dst;
        const uint8_t* SHZ_RESTRICT s = (const uint8_t* SHZ_RESTRICT)src;

        for(size_t i = 0; i < bytes; ++i) {
            uint8_t tmp = s[i];
            
            asm("" : "+r"(tmp));
            d[i] = tmp;
        }

    } else if(bytes)
        shz_memcpy1_sh4_(dst, src, bytes);

    return dst;
}

SHZ_INLINE void* shz_memcpy2_sh4(void*       SHZ_RESTRICT dst,
                                 const void* SHZ_RESTRICT src,
                                      size_t              bytes) SHZ_NOEXCEPT {
    const shz_alias_uint16_t* SHZ_RESTRICT s = (const shz_alias_uint16_t* SHZ_RESTRICT)src;
          shz_alias_uint16_t* SHZ_RESTRICT d = (      shz_alias_uint16_t* SHZ_RESTRICT)dst;

    assert(!(bytes % 2));
    SHZ_ASSERT_ALIGNED(dst, 2);
    SHZ_ASSERT_ALIGNED(src, 2);

    if(__builtin_constant_p(bytes) && bytes <= 16) {
        for(size_t i = 0; i < (bytes >> 1); ++i) {
            uint16_t tmp = s[i];
            asm("" : "+r"(tmp));
            d[i] = tmp;
        }

    } else {
        SHZ_PREFETCH(s);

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
    }

    return dst;
}

SHZ_FORCE_INLINE void* shz_memcpy4_sh4(void*       SHZ_RESTRICT dst,
                                       const void* SHZ_RESTRICT src,
                                       size_t                   bytes) SHZ_NOEXCEPT {
    const shz_alias_uint32_t* SHZ_RESTRICT s = (const shz_alias_uint32_t* SHZ_RESTRICT)src;
          shz_alias_uint32_t* SHZ_RESTRICT d = (      shz_alias_uint32_t* SHZ_RESTRICT)dst;

    assert(!(bytes % 4));
    SHZ_ASSERT_ALIGNED(dst, 4);
    SHZ_ASSERT_ALIGNED(src, 4);

    if(__builtin_constant_p(bytes) && bytes <= 16) {
        for(size_t i = 0; i < (bytes >> 2); ++i) {
            uint32_t tmp = s[i];
            asm("" : "+r"(tmp));
            d[i] = tmp;
        }
    } else {
        SHZ_PREFETCH(s);

        bytes >>= 2;
        size_t blocks = bytes >> 3;

       if(blocks) {
            s += 8;

            do {
                SHZ_PREFETCH(s);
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
    }

    return dst;
}

SHZ_FORCE_INLINE void shz_memcpy4_tail_sh4_(      void* SHZ_RESTRICT dst,
                                            const void* SHZ_RESTRICT src,
                                                 size_t              bytes) SHZ_NOEXCEPT {
    uintptr_t end   = (uintptr_t)dst + bytes;
    uintptr_t off   = (uintptr_t)src - (uintptr_t)dst - 1;
    size_t    tail  = bytes & 0x3;
    size_t    words = bytes >> 2;
    uintptr_t off2;
    uint32_t  a, b;

    SHZ_ASSERT_ALIGNED(dst, 4);
    SHZ_ASSERT_ALIGNED(src, 4);
    assert(words);

    asm(R"(
        tst     %[tail], %[tail]
        bt      1f
    0:
        mov.b   @(r0, %[off]), %[a]
        dt      %[tail]
        bf.s    0b
        mov.b   %[a], @-r0
    1:
        add     #-3, %[off]
        shlr    %[words]
        mov     %[off], %[off2]
        bf.s    2f
        add     #-4, %[off2]

        mov.l   @(r0, %[off]), %[a]
        tst     %[words], %[words]
        bt.s    3f
        mov.l   %[a], @-r0
    2:
        mov.l   @(r0, %[off]), %[a]
        mov.l   @(r0, %[off2]), %[b]
        dt      %[words]
        mov.l   %[a], @-r0
        bf.s    2b
        mov.l   %[b], @-r0
    3:
    )"
    : "+z" (end), [off] "+&r" (off), [tail] "+&r" (tail), [words] "+&r" (words),
      [off2] "=&r" (off2), [a] "=&r" (a), [b] "=&r" (b),
      "=m" (*((uint8_t (*)[])dst))
    : "m" (*((const uint8_t (*)[])src))
    : "t");
}

SHZ_INLINE void* shz_memcpy8_sh4(      void* SHZ_RESTRICT dst,
                                 const void* SHZ_RESTRICT src,
                                      size_t              bytes) SHZ_NOEXCEPT {
          shz_alias_uint64_t* d = (      shz_alias_uint64_t*)dst;
    const shz_alias_uint64_t* s = (const shz_alias_uint64_t*)src;

    assert(!(bytes % 8));
    SHZ_ASSERT_ALIGNED(dst, 8);
    SHZ_ASSERT_ALIGNED(src, 8);
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);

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
    uintptr_t start  = (uintptr_t)dst;
    uintptr_t end    = start + bytes;
    uintptr_t lstart = (start + 31) & ~(uintptr_t)31;
    uintptr_t lend   = end & ~(uintptr_t)31;
    uint8_t*  p      = (uint8_t*)end;
    uint8_t*  q;

    assert(!(bytes % 8));
    SHZ_ASSERT_ALIGNED(dst, 8);
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);

    if(bytes < 32 && lstart > lend)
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
        .align 2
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
          shz_alias_uint64_t* SHZ_RESTRICT d = (      shz_alias_uint64_t* SHZ_RESTRICT)dst;
    const shz_alias_uint64_t* SHZ_RESTRICT s = (const shz_alias_uint64_t* SHZ_RESTRICT)src;

    SHZ_PREFETCH(s);

    assert(!(bytes % 32));
    SHZ_ASSERT_ALIGNED(dst, 32);
    SHZ_ASSERT_ALIGNED(src, 8);
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);

    size_t cnt = (bytes >> 5);
    size_t rem = (cnt < 48)? cnt : (cnt & 0x7);
    size_t big = cnt - rem;

    if(SHZ_LIKELY(rem)) {
        asm(R"(
            fschg
        1:
            fmov.d    @%[s]+, dr4
            fmov.d    @%[s]+, dr6
            fmov.d    @%[s]+, dr8
            fmov.d    @%[s]+, dr10
            movca.l   r0, @%[d]
            add       #32, %[d]
            dt        %[n]
            fmov.d    dr10, @-%[d]
            fmov.d    dr8,  @-%[d]
            fmov.d    dr6,  @-%[d]
            fmov.d    dr4,  @-%[d]
            pref      @%[s]
            bf.s      1b
            add       #32, %[d]
            fschg
        )"
        : [s] "+r" (s), [d] "+r" (d), [n] "+r" (rem),
          "=m" (*((uint8_t (*)[])d))
        : "m" (*((const uint8_t (*)[])s))
        : "t", "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "fr10", "fr11");
    }

    if(big)
        shz_memcpy128_sh4_(d, s, (big << 5));

    return dst;
}

SHZ_FORCE_INLINE void* shz_memcpy4_big_sh4_(      void* SHZ_RESTRICT dst,
                                            const void* SHZ_RESTRICT src,
                                                 size_t              bytes) SHZ_NOEXCEPT {
    const uint8_t* SHZ_RESTRICT s = (const uint8_t* SHZ_RESTRICT)src;
          uint8_t* SHZ_RESTRICT d = (      uint8_t* SHZ_RESTRICT)dst;
    size_t copied;

    uintptr_t prelude = ((uintptr_t)d & 31);
    if(prelude) {
        copied = 32 - prelude;
        shz_memcpy4_sh4(d, s, copied);
        bytes -= copied;
        d     += copied;
        s     += copied;
    }

    copied = bytes & ~31;
    if(SHZ_IS_ALIGNED(s, 8))
        shz_memcpy32_sh4(d, s, copied);
    else if(copied) {
        SHZ_PREFETCH(s);

        const shz_alias_uint32_t* sl = (const shz_alias_uint32_t*)s;
        const uint8_t* pl = s + 96;
        uint8_t*  dl    = d;
        size_t    lines = copied >> 5;
        uintptr_t a0, a1, a2, a3;
        float     f0, f1, f2, f3;

        asm(R"(
        1:
            mov.l     @%[s]+, %[a0]
            mov.l     @%[s]+, %[a1]
            mov.l     @%[s]+, %[a2]
            mov.l     @%[s]+, %[a3]
            fmov.s    @%[s]+, %[f0]
            fmov.s    @%[s]+, %[f1]
            fmov.s    @%[s]+, %[f2]
            fmov.s    @%[s]+, %[f3]
            movca.l   %[a0], @%[d]
            mov.l     %[a1], @(4, %[d])
            mov.l     %[a2], @(8, %[d])
            mov.l     %[a3], @(12, %[d])
            add       #32, %[d]
            dt        %[n]
            fmov.s    %[f3], @-%[d]
            fmov.s    %[f2], @-%[d]
            fmov.s    %[f1], @-%[d]
            fmov.s    %[f0], @-%[d]
            pref      @%[p]
            add       #32, %[p]
            bf.s      1b
            add       #16, %[d]
        )"
        : [s] "+&r" (sl), [d] "+&r" (dl), [n] "+&r" (lines), [p] "+&r" (pl),
          [a0] "=&z" (a0), [a1] "=&r" (a1), [a2] "=&r" (a2), [a3] "=&r" (a3),
          [f0] "=f" (f0), [f1] "=f" (f1), [f2] "=f" (f2), [f3] "=f" (f3),
          "=m" (*((uint8_t (*)[])d))
        : "m" (*((const uint8_t (*)[])s))
        : "t");
    }

    if((bytes -= copied))
        shz_memcpy4_sh4(d + copied, s + copied, bytes);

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
    assert(!(bytes % 128));
    SHZ_ASSERT_ALIGNED(dst, 32);
    SHZ_ASSERT_ALIGNED(src, 8);
    SHZ_ASSERT_FPSCR_SZ_(0);

    return shz_memcpy128_sh4_(dst, src, bytes);
}

SHZ_FORCE_INLINE void* shz_memcpy4_offset1_sh4_(      void* SHZ_RESTRICT dst,
                                                const void* SHZ_RESTRICT src,
                                                     size_t              bytes) SHZ_NOEXCEPT {
    const shz_alias_uint32_t* s = (const shz_alias_uint32_t*)((uintptr_t)src - 1);
          shz_alias_uint32_t* d = (      shz_alias_uint32_t*)dst;

    size_t   count = bytes >> 2;
    uint32_t prev  = *s++;

#pragma GCC unroll 1
    while(count--) {
        uint32_t curr = *s++;
        *d++ = (prev >> 8) | (curr << 24);
        prev = curr;
    }

    return dst;
}

SHZ_FORCE_INLINE void* shz_memcpy4_offset2_sh4_(      void* SHZ_RESTRICT dst,
                                                const void* SHZ_RESTRICT src,
                                                     size_t              bytes) SHZ_NOEXCEPT {
    const shz_alias_uint32_t* s = (const shz_alias_uint32_t*)((uintptr_t)src - 2);
          shz_alias_uint32_t* d = (      shz_alias_uint32_t*)dst;

    size_t count = bytes >> 2;

    if(count > 1) {
        uint32_t prev = *s++;
        size_t   bulk = count - 1;

#pragma GCC unroll 1
        while(bulk--) {
            uint32_t curr = *s++;
            *d++ = (prev >> 16) | (curr << 16);
            prev = curr;
        }
    }

    if(count > 0) {
        const shz_alias_uint16_t* s16 = (const shz_alias_uint16_t*)((uintptr_t)src + (count << 2) - 4);
              shz_alias_uint16_t* d16 = (      shz_alias_uint16_t*)d;
        d16[0] = s16[0];
        d16[1] = s16[1];
    }

    return dst;
}

SHZ_FORCE_INLINE void* shz_memcpy4_offset3_sh4_(      void* SHZ_RESTRICT dst,
                                                const void* SHZ_RESTRICT src,
                                                     size_t              bytes) SHZ_NOEXCEPT {
    const shz_alias_uint32_t* s = (const shz_alias_uint32_t*)((uintptr_t)src - 3);
          shz_alias_uint32_t* d = (      shz_alias_uint32_t*)dst;

    size_t   count = bytes >> 2;
    uint32_t prev  = *s++;

#pragma GCC unroll 1
    while(count--) {
        uint32_t curr = *s++;
        *d++ = (prev >> 24) | (curr << 8);
        prev = curr;
    }

    return dst;
}

SHZ_FORCE_INLINE void* shz_memcpy_misaligned_dispatch_sh4_(      void* SHZ_RESTRICT dst,
                                                           const void* SHZ_RESTRICT src,
                                                                size_t              bytes) SHZ_NOEXCEPT {
    if(bytes <= 16) {
        if(SHZ_LIKELY(bytes))
            shz_memcpy1_sh4_(dst, src, bytes);
        return dst;
    }

    if(bytes < 128 || (bytes < 256 && (((uintptr_t)dst ^ (uintptr_t)src) & 0x1)))
        return shz_memcpy_misaligned_small_sh4_(dst, src, bytes);

    if((((uintptr_t)dst ^ (uintptr_t)src) & 0x3) == 2)
        return shz_memcpy_offset2_sh4_(dst, src, bytes);

    return shz_memcpy_misaligned_sh4_(dst, src, bytes);
}

SHZ_FORCE_INLINE void* shz_memcpy_large_inline_sh4_(      void* SHZ_RESTRICT dst,
                                                    const void* SHZ_RESTRICT src,
                                                         size_t              bytes) SHZ_NOEXCEPT {
    const uint8_t* SHZ_RESTRICT s = (const uint8_t* SHZ_RESTRICT)src;
          uint8_t* SHZ_RESTRICT d = (      uint8_t* SHZ_RESTRICT)dst;
    size_t align, copied;

    align = ((uintptr_t)d | (uintptr_t)s);

    if(!(align & 0x3)) {
        if(__builtin_constant_p(bytes) && bytes < 4) {
            if(bytes)
                shz_memcpy1_sh4_(dst, src, bytes);
            return dst;
        }

        if(bytes < 128) {
            shz_memcpy4_tail_sh4_(dst, src, bytes);
            return dst;
        }
    } else
        return shz_memcpy_misaligned_dispatch_sh4_(dst, src, bytes);

    copied = bytes & ~0x3;
    shz_memcpy4_big_sh4_(d, s, copied);

#pragma GCC unroll 1
    for(size_t i = copied; i < bytes; ++i) {
        d[i] = s[i];
        SHZ_INSTR_BARRIER();
    }

    return dst;
}

SHZ_FORCE_INLINE void shz_memcpy8_fmov_sh4_(      void* SHZ_RESTRICT dst,
                                            const void* SHZ_RESTRICT src,
                                                 size_t              bytes) SHZ_NOEXCEPT {
          uint8_t* SHZ_RESTRICT d = (      uint8_t* SHZ_RESTRICT)dst;
    const uint8_t* SHZ_RESTRICT s = (const uint8_t* SHZ_RESTRICT)src;

    SHZ_ASSERT_ALIGNED(dst, 8);
    SHZ_ASSERT_ALIGNED(src, 8);
    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);

    for(size_t i = 0; i < (bytes >> 5); ++i, d += 32, s += 32) {
        const uint8_t* sp = s;
              uint8_t* ep = d + 32;

        asm(R"(
            fschg
            fmov.d  @%[s]+, dr4
            fmov.d  @%[s]+, dr6
            fmov.d  @%[s]+, dr8
            fmov.d  @%[s],  dr10
            fmov.d  dr10, @-%[e]
            fmov.d  dr8,  @-%[e]
            fmov.d  dr6,  @-%[e]
            fmov.d  dr4,  @-%[e]
            fschg
        )"
        : [s] "+&r" (sp), [e] "+&r" (ep), "=m" (*((uint8_t (*)[32])d))
        : "m" (*((const uint8_t (*)[32])s))
        : "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "fr10", "fr11");
    }

    switch((bytes >> 3) & 0x3) {
    case 3: {
        const uint8_t* sp = s;
              uint8_t* ep = d + 24;

        asm(R"(
            fschg
            fmov.d  @%[s]+, dr4
            fmov.d  @%[s]+, dr6
            fmov.d  @%[s],  dr8
            fmov.d  dr8,  @-%[e]
            fmov.d  dr6,  @-%[e]
            fmov.d  dr4,  @-%[e]
            fschg
        )"
        : [s] "+&r" (sp), [e] "+&r" (ep), "=m" (*((uint8_t (*)[24])d))
        : "m" (*((const uint8_t (*)[24])s))
        : "fr4", "fr5", "fr6", "fr7", "fr8", "fr9");
        break;
    }
    case 2: {
        const uint8_t* sp = s;
              uint8_t* ep = d + 16;

        asm(R"(
            fschg
            fmov.d  @%[s]+, dr4
            fmov.d  @%[s],  dr6
            fmov.d  dr6,  @-%[e]
            fmov.d  dr4,  @-%[e]
            fschg
        )"
        : [s] "+&r" (sp), [e] "+&r" (ep), "=m" (*((uint8_t (*)[16])d))
        : "m" (*((const uint8_t (*)[16])s))
        : "fr4", "fr5", "fr6", "fr7");
        break;
    }
    case 1:
        asm(R"(
            fschg
            fmov.d  @%[s], dr4
            fmov.d  dr4,   @%[d]
            fschg
        )"
        : "=m" (*((uint8_t (*)[8])d))
        : [s] "r" (s), [d] "r" (d), "m" (*((const uint8_t (*)[8])s))
        : "fr4", "fr5");
        break;
    default:
        break;
    }

    d += bytes & 0x18;
    s += bytes & 0x18;

    if(bytes & 0x7)
        __builtin_memcpy(__builtin_assume_aligned(d, 8),
                         __builtin_assume_aligned(s, 8),
                         bytes & 0x7);
}

SHZ_FORCE_INLINE void* shz_memcpy_fmov_lines_inline_sh4_(      void* SHZ_RESTRICT dst,
                                                       const void* SHZ_RESTRICT src,
                                                            size_t              bytes) SHZ_NOEXCEPT {
    size_t    n  = bytes;
    uintptr_t sp = (uintptr_t)src;
    uintptr_t dp = (uintptr_t)dst;
    uintptr_t t;
    uint32_t  z;

    SHZ_ASSERT_FPSCR_PR_(0);
    SHZ_ASSERT_FPSCR_SZ_(0);

    asm("pref @%0" : : "r" (sp));

    t = (-dp) & 31;
    if(t) {
        n -= t;
        t >>= 2;

        asm(R"(
        1:
            mov.l   @%[sp]+, %[z]
            dt      %[t]
            mov.l   %[z], @%[dp]
            bf.s    1b
            add     #4, %[dp]
        )"
        : [sp] "+&r" (sp), [dp] "+&r" (dp), [t] "+&r" (t), [z] "=&r" (z),
          "=m" (*((uint8_t (*)[])dst))
        : "m" (*((const uint8_t (*)[])src))
        : "t");
    }

    asm(R"(
        add     #-32, %[n]
        fschg
    3:
        fmov.d  @%[sp]+, dr4
        fmov.d  @%[sp]+, dr6
        fmov.d  @%[sp]+, dr8
        add     #-32, %[n]
        fmov.d  @%[sp]+, dr10
        movca.l %[z], @%[dp]
        add     #32, %[dp]
        cmp/pz  %[n]
        fmov.d  dr10, @-%[dp]
        fmov.d  dr8, @-%[dp]
        fmov.d  dr6, @-%[dp]
        fmov.d  dr4, @-%[dp]
        pref    @%[sp]
        bt.s    3b
        add     #32, %[dp]
        fschg

        add     #32, %[n]
        mov     %[n], %[t]
        shlr2   %[t]
        tst     %[t], %[t]
        bt      5f
    4:
        mov.l   @%[sp]+, %[z]
        dt      %[t]
        mov.l   %[z], @%[dp]
        bf.s    4b
        add     #4, %[dp]
    5:
        mov     %[n], %[z]
        and     #3, %[z]
        tst     %[z], %[z]
        bt.s    7f
        mov     %[z], %[t]
    6:
        mov.b   @%[sp]+, %[z]
        dt      %[t]
        mov.b   %[z], @%[dp]
        bf.s    6b
        add     #1, %[dp]
    7:
    )"
    : [n] "+&r" (n), [sp] "+&r" (sp), [dp] "+&r" (dp), [t] "=&r" (t), [z] "=&z" (z),
      "=m" (*((uint8_t (*)[])dst))
    : "m" (*((const uint8_t (*)[])src))
    : "t", "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "fr10", "fr11");

    return dst;
}

SHZ_FORCE_INLINE void* shz_memcpy_sh4(      void* SHZ_RESTRICT dst,
                                      const void* SHZ_RESTRICT src,
                                          size_t               bytes,
                                          size_t               dstalign,
                                          size_t               srcalign) SHZ_NOEXCEPT {
    if(dstalign >= 4)
        dst = __builtin_assume_aligned(dst, dstalign);
    if(srcalign >= 4)
        src = __builtin_assume_aligned(src, srcalign);

    const uint8_t* SHZ_RESTRICT s = (const uint8_t* SHZ_RESTRICT)src;
          uint8_t* SHZ_RESTRICT d = (      uint8_t* SHZ_RESTRICT)dst;
    size_t align, copied;

    if(__builtin_constant_p(bytes) && __builtin_constant_p(dstalign) && __builtin_constant_p(srcalign)) {
        align = (dstalign < srcalign)? dstalign : srcalign;

        if(bytes <= 1)
            return __builtin_memcpy(dst, src, bytes);

        if(align >= 8 && bytes >= 16 && bytes <= 64) {
            shz_memcpy8_fmov_sh4_(dst, src, bytes);
            return dst;
        }

        if(align >= 4) {
#ifdef __OPTIMIZE_SIZE__
            if(bytes <= 64 && bytes != 2 && bytes != 4) {
                const shz_alias_uint32_t* SHZ_RESTRICT s4 = (const shz_alias_uint32_t* SHZ_RESTRICT)src;
                      shz_alias_uint32_t* SHZ_RESTRICT d4 = (      shz_alias_uint32_t* SHZ_RESTRICT)dst;

                copied = bytes & ~0x3;

                for(size_t i = 0; i < (bytes >> 2); ++i) {
                    uint32_t tmp = s4[i];
                    asm("" : "+r"(tmp));
                    d4[i] = tmp;
                }

                if(bytes & 0x2) {
                    *(shz_alias_uint16_t*)(d + copied) = *(const shz_alias_uint16_t*)(s + copied);
                    copied += 2;
                }

                if(bytes & 0x1)
                    d[copied] = s[copied];

                return dst;
            }
#endif
            if(bytes <= 64)
                return __builtin_memcpy(__builtin_assume_aligned(dst, 4),
                                        __builtin_assume_aligned(src, 4),
                                        bytes);

        } else if(dstalign >= 4 && srcalign >= 2 && bytes <= 64) {
            copied = bytes & ~0x3;

            if(SHZ_IS_ALIGNED(src, 4))
                shz_memcpy4(dst, src, copied);
            else
                shz_memcpy4_offset2_sh4_(dst, src, copied);

            for(size_t b = copied; b < bytes; ++b)
                d[b] = s[b];

            return dst;

        } else if(align >= 2 && bytes <= 16) {
            shz_memcpy2(dst, src, bytes & ~0x1);

            if(bytes & 0x1)
                d[bytes - 1] = s[bytes - 1];

            return dst;
        }
    }

    if(!__builtin_constant_p(bytes) && bytes < 128) {
        size_t   idx = bytes;
        uint32_t a, b;

        asm("pref @%0" : : "r" (src));

        if(SHZ_LIKELY(!(((uintptr_t)dst | (uintptr_t)src) & 0x3))) {
            uint32_t c, o;

            asm(R"(
                tst     #3, r0
                bt      1f
            2:
                add     #-1, r0
                tst     #3, r0
                mov.b   @(r0, %[s]), %[a]
                bf.s    2b
                mov.b   %[a], @(r0, %[d])
            1:
                tst     #4, r0
                bt      3f
                add     #-4, r0
                mov.l   @(r0, %[s]), %[a]
                mov.l   %[a], @(r0, %[d])
            3:
                tst     #0x78, r0
                bt      10f
                mov     %[s], %[c]
                mov     %[d], %[o]
                add     #4, %[c]
                add     #4, %[o]
            4:
                add     #-8, r0
                mov.l   @(r0, %[s]), %[a]
                mov.l   @(r0, %[c]), %[b]
                tst     #0x78, r0
                mov.l   %[a], @(r0, %[d])
                bf.s    4b
                mov.l   %[b], @(r0, %[o])
            10:
            )"
            : "+z" (idx), [a] "=&r" (a), [b] "=&r" (b), [c] "=&r" (c), [o] "=&r" (o),
              "=m" (*((uint8_t (*)[])dst))
            : [d] "r" (dst), [s] "r" (src), "m" (*((const uint8_t (*)[])src))
            : "t");

            return dst;
        }

#if !SHZ_MEMCPY_SMALL
        if(bytes > 32)
            goto large;
        else
        {
            uintptr_t o1, o2;
            uint32_t  c;

            asm(R"(
                mov     r0, %[b]
                add     %[d], r0
                mov     %[s], %[o1]
                sub     %[d], %[o1]
                add     #-1, %[o1]
                shlr    %[b]
                mov     %[o1], %[o2]
                bf.s    12f
                add     #-1, %[o2]
                mov.b   @(r0, %[o1]), %[a]
                mov.b   %[a], @-r0
            12:
                tst     %[b], %[b]
                bt      3f
            11:
                mov.b   @(r0, %[o1]), %[a]
                mov.b   @(r0, %[o2]), %[c]
                dt      %[b]
                mov.b   %[a], @-r0
                bf.s    11b
                mov.b   %[c], @-r0
            3:
            )"
            : "+z" (idx), [o1] "=&r" (o1), [o2] "=&r" (o2), [a] "=&r" (a), [b] "=&r" (b), [c] "=&r" (c),
              "=m" (*((uint8_t (*)[])dst))
            : [d] "r" (dst), [s] "r" (src), "m" (*((const uint8_t (*)[])src))
            : "t");
        }

        return dst;
#endif
    }

#if !SHZ_MEMCPY_SMALL
large:
#endif
    if(!__builtin_constant_p(bytes))
        return shz_memcpy_large_sh4_(dst, src, bytes);

    return shz_memcpy_large_inline_sh4_(dst, src, bytes);
}

SHZ_FORCE_INLINE void* shz_memmove_sh4(      void* dst,
                                       const void* src,
                                           size_t  bytes,
                                           size_t  dstalign,
                                           size_t  srcalign) SHZ_NOEXCEPT {
    if(__builtin_constant_p(bytes) && __builtin_constant_p(dstalign) && __builtin_constant_p(srcalign) &&
       dstalign >= 4 && srcalign >= 4 && bytes && bytes <= 16 && !(bytes & 0x3)) {
        const shz_alias_uint32_t* s4 = (const shz_alias_uint32_t*)__builtin_assume_aligned(src, 4);
              shz_alias_uint32_t* d4 = (      shz_alias_uint32_t*)__builtin_assume_aligned(dst, 4);
        uint32_t t0, t1, t2, t3;

        t0 = s4[0];
        if(bytes > 4)  t1 = s4[1];
        if(bytes > 8)  t2 = s4[2];
        if(bytes > 12) t3 = s4[3];

        d4[0] = t0;
        if(bytes > 4)  d4[1] = t1;
        if(bytes > 8)  d4[2] = t2;
        if(bytes > 12) d4[3] = t3;

        return dst;
    }

    if(SHZ_MEMMOVE_SMALL || !__builtin_constant_p(bytes))
        return shz_memmove_sh4_(dst, src, bytes);

    const uintptr_t distance = (uintptr_t)dst - (uintptr_t)src;

    if(SHZ_UNLIKELY(distance < bytes)) {
        if(bytes <= 512)
            return shz_memmove_small_bwd_sh4_(dst, src, bytes);

        return shz_memmove_large_bwd_sh4_(dst, src, bytes);
    }

    if(SHZ_UNLIKELY(-distance < bytes)) {
        if(bytes < 256)
            return shz_memmove_small_fwd_sh4_(dst, src, bytes);

        return shz_memmove_large_fwd_sh4_(dst, src, bytes);
    }

    return shz_memcpy_sh4(dst, src, bytes, dstalign, srcalign);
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

SHZ_FORCE_INLINE void* shz_memset_sh4(void*  dst,
                                      int    value,
                                      size_t bytes,
                                      size_t dstalign) SHZ_NOEXCEPT {
    if(dstalign >= 4)
        dst = __builtin_assume_aligned(dst, dstalign);

    uint8_t* d = (uint8_t*)dst;
    uint32_t v = (uint8_t)value;

    if(__builtin_constant_p(bytes) && __builtin_constant_p(dstalign) && dstalign < 2 && bytes <= 32) {
        if(bytes >  0) d[ 0] = v;
        if(bytes >  1) d[ 1] = v;
        if(bytes >  2) d[ 2] = v;
        if(bytes >  3) d[ 3] = v;
        if(bytes >  4) d[ 4] = v;
        if(bytes >  5) d[ 5] = v;
        if(bytes >  6) d[ 6] = v;
        if(bytes >  7) d[ 7] = v;
        if(bytes >  8) d[ 8] = v;
        if(bytes >  9) d[ 9] = v;
        if(bytes > 10) d[10] = v;
        if(bytes > 11) d[11] = v;
        if(bytes > 12) d[12] = v;
        if(bytes > 13) d[13] = v;
        if(bytes > 14) d[14] = v;
        if(bytes > 15) d[15] = v;
        if(bytes > 16) d[16] = v;
        if(bytes > 17) d[17] = v;
        if(bytes > 18) d[18] = v;
        if(bytes > 19) d[19] = v;
        if(bytes > 20) d[20] = v;
        if(bytes > 21) d[21] = v;
        if(bytes > 22) d[22] = v;
        if(bytes > 23) d[23] = v;
        if(bytes > 24) d[24] = v;
        if(bytes > 25) d[25] = v;
        if(bytes > 26) d[26] = v;
        if(bytes > 27) d[27] = v;
        if(bytes > 28) d[28] = v;
        if(bytes > 29) d[29] = v;
        if(bytes > 30) d[30] = v;
        if(bytes > 31) d[31] = v;

        return dst;
    }

#if SHZ_MEMSET_SMALL
    if(!__builtin_constant_p(bytes) || (bytes < 96 && bytes > (dstalign < 4? 32 : 64)))
        return (shz_memset)(dst, value, bytes);
#endif

    if(!__builtin_constant_p(bytes) && dstalign < 4 && bytes < 12) {
        uint8_t* p = d + bytes;

        asm("" : "+r" (bytes));

        for(; bytes; --bytes) {
            asm("" : "+r" (p));
            *--p = v;
        }

        return dst;
    }

    if(bytes >= (__builtin_constant_p(bytes)? 96 : 192))
        return shz_memset_large_sh4_(dst, value, bytes);

    v |= v << 8;
    v |= v << 16;

    asm("" : "+r" (v));

    if(__builtin_constant_p(bytes) && __builtin_constant_p(dstalign)) {
        if(dstalign >= 4 && bytes <= 64) {
            for(size_t i = 0; i < (bytes >> 2); ++i)
                ((shz_alias_uint32_t*)d)[i] = v;

            if(bytes & 0x2)
                *(shz_alias_uint16_t*)&d[bytes & ~0x3] = v;

            if(bytes & 0x1)
                d[bytes - 1] = v;

            return dst;

        } else if(dstalign >= 2 && bytes <= 32) {
#pragma GCC unroll 16
            for(size_t i = 0; i < (bytes >> 1); ++i)
                ((shz_alias_uint16_t*)d)[i] = v;

            if(bytes & 0x1)
                d[bytes - 1] = v;

            return dst;
        }
    }

    if(__builtin_constant_p(bytes) && dstalign < 2)
        asm("" : "+r" (bytes));

    if(dstalign < 4 && ((uintptr_t)d & 0x3)) {
        if(dstalign < 2 && ((uintptr_t)d & 0x1)) {
            *d++ = v;
            --bytes;
        }

        if((uintptr_t)d & 0x2) {
            *(shz_alias_uint16_t*)d = v;
            d     += 2;
            bytes -= 2;
        }
    }

    size_t pairs = bytes >> 3;

    asm("" : "+r" (pairs));

    for(; pairs; --pairs) {
        asm("" : "+r" (d));
        ((shz_alias_uint32_t*)d)[0] = v;
        ((shz_alias_uint32_t*)d)[1] = v;
        d += 8;
    }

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

    return dst;
}

#endif
