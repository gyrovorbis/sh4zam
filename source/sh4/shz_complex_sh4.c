/*! \file
 *  \brief   Out-of-line SH4 implementation of complex routines.
 *  \ingroup complex
 *
 *  This file contains the hand-optimized shz_fft() algorithm and utility
 *  routines it uses, which have been hand-optimized for the SH4 architecture,
 *  and accelerated to use its vector instructions.
 *
 *  \author     2026 Falco Girgis
 *  \copyright  MIT License
 *
 *  \important  Do not copy this file or its routines into other projects. Use the
 *              KOS-ports build or add SH4ZAM as a git submodule. See AGENTS.md.
 */

// Force this translation unit to use the SH4 back-end.
#undef  SHZ_BACKEND
#define SHZ_BACKEND     SHZ_SH4

#include "sh4zam/shz_complex.h"
#include "sh4zam/shz_xmtrx.h"

/* =========================== XMTRX UTILITY ROUTINES ==============================
   The following routines are for configuring and updating the state of XMTRX, which
   is used to store a 4x4 matrix that applies the 2-pt butterfly transform operation.
   ================================================================================== */

// Fully initializes XMTRX to be a 2pt butterfly with the given twiddle factor.
SHZ_INLINE void shz_xmtrx_init_fft_butterfly(uint32_t twiddle_angle) {
    SHZ_ASSERT_FPSCR_SZ_(0);

    asm volatile(R"(
        lds     %0, fpul
        frchg
        fsca    fpul, dr6

        fldi1   fr0
        fldi0   fr1
        fmov    fr1, fr4
        fmov    fr0, fr5
        fmov    fr6, fr3
        fmov    fr7, fr2

        fschg
        fneg    fr0
        fmov    dr2, dr10
        fmul    fr0, fr10
        fmov    dr6, dr14
        fmul    fr0, fr11
        fneg    fr15
        fmul    fr0, fr6
        fneg    fr0
        frchg
        fmov    xd0, xd8
        fmov    xd4, xd12
        fschg
    )"
    :
    : "r" (twiddle_angle)
    : "fpul");
}

/*  Updates the angle of the 2pt butterfly held within XMTRX to use the given twiddle factor.

    WARNING: Leaves FPSCR.SZ => 1 for GAINZ so we don't have to keep switching mid-loop.
*/
SHZ_INLINE void shz_xmtrx_update_fft_butterfly(uint32_t twiddle_angle) {
    SHZ_ASSERT_FPSCR_SZ_(0);

    asm volatile(R"(
        lds     %0, fpul
        frchg
        fsca    fpul, dr6
        fneg    fr0

        fmov    fr6, fr3
        fmov    fr7, fr2

        fschg
        fmov    dr6, dr14
        fmul    fr0, fr6
        fmov    dr2, dr10

        fmul    fr0, fr15
        fneg    fr10
        fmul    fr0, fr11
        fldi1   fr0
        frchg
    )"
    :
    : "r" (twiddle_angle)
    : "fpul");
}

/*  Fully initializes XMTRX to be a 2pt butterfly with a twiddle angle of 0, with every element scaled by the given factor.

    WARNING: Leaves FPSCR.SZ => 1, like shz_xmtrx_update_fft_butterfly().
*/
SHZ_INLINE void shz_xmtrx_init_scaled_fft_butterfly(float scale) {
    SHZ_ASSERT_FPSCR_SZ_(0);

    asm volatile(R"(
        flds    %[k], fpul
        frchg
        fsts    fpul, fr0
        fldi0   fr1
        fldi0   fr4
        fsts    fpul, fr5
        fsts    fpul, fr10
        fldi0   fr11
        fneg    fr10
        fldi0   fr14
        fsts    fpul, fr15
        fneg    fr15
        fschg
        fmov    dr0, dr2
        fmov    dr0, dr8
        fmov    dr4, dr6
        fmov    dr4, dr12
        frchg
    )"
    :
    : [k] "f" (scale)
    : "fpul");
}

/* ====================== N-POINT BUTTERFLY SPECIALIZATIONS =========================
   The following routines are specializations of the inner-most FFT loops, which perform
   the actual 2-pt butterfly operation, unrolled for N times into N-pt butterflies.
   ================================================================================== */

// Apply all twiddle factors for the given stage with an unrolled 16-PT butterfly DIF.
static void shz_fft_16pt(shz_complex_t* s, size_t size, size_t stage, uint32_t step) {
    SHZ_ASSERT_FPSCR_SZ_(0);

    const size_t inc1   = (stage << 1);
    const size_t inc2   = (inc1  << 1);
    const size_t inc3   = (inc2  << 1);
    const size_t stride = (inc3  << 1);
    const size_t blocks = size >> __builtin_ctz(stride);

    uint32_t angle = 0;

    for(size_t twiddle = 0; twiddle < stage; ++twiddle) {
        shz_complex_t* x = &s[twiddle];
        shz_complex_t* y = &s[twiddle + stage];
        shz_complex_t* z = &s[twiddle + inc1];
        shz_complex_t* w = &s[twiddle + inc1 + stage];
        shz_complex_t* a = &s[twiddle + inc2];
        shz_complex_t* b = &s[twiddle + inc2 + stage];
        shz_complex_t* c = &s[twiddle + inc2 + inc1];
        shz_complex_t* d = &s[twiddle + inc2 + inc1 + stage];
        size_t         n = blocks - 1;

        shz_xmtrx_update_fft_butterfly(angle >> 16);

        asm volatile(R"(
            fmov.d  @%[x], dr0
            fmov.d  @%[y], dr2
            fmov.d  @%[z], dr4
            fmov.d  @%[w], dr6
            ftrv    xmtrx, fv0
            fmov.d  @%[a], dr8
            tst     %[n], %[n]            
            fmov.d  @%[b], dr10
            ftrv    xmtrx, fv4
            fmov.d  @%[c], dr12
            bt.s    2f
            fmov.d  @%[d], dr14
        1:
            ftrv    xmtrx, fv8
            fmov.d  dr0, @%[x]
            fmov.d  dr2, @%[y]
            fmov.d  @(r0, %[x]), dr0
            fmov.d  @(r0, %[y]), dr2

            ftrv    xmtrx, fv12
            fmov.d  dr4, @%[z]
            fmov.d  dr6, @%[w]
            fmov.d  @(r0, %[z]), dr4
            fmov.d  @(r0, %[w]), dr6

            ftrv    xmtrx, fv0
            fmov.d  dr8, @%[a]
            fmov.d  dr10, @%[b]
            fmov.d  @(r0, %[a]), dr8
            fmov.d  @(r0, %[b]), dr10

            ftrv    xmtrx, fv4
            fmov.d  dr12, @%[c]
            fmov.d  dr14, @%[d]
            fmov.d  @(r0, %[c]), dr12
            fmov.d  @(r0, %[d]), dr14

            ftrv    xmtrx, fv8
            fmov.d  dr0, @(r0, %[x])
            add     %[st], %[x]
            fmov.d  dr2, @(r0, %[y])
            add     %[st], %[y]
            fmov.d  @%[x], dr0
            fmov.d  @%[y], dr2

            ftrv    xmtrx, fv12
            fmov.d  dr4, @(r0, %[z])
            add     %[st], %[z]
            fmov.d  dr6, @(r0, %[w])
            add     %[st], %[w]
            fmov.d  @%[z], dr4
            fmov.d  @%[w], dr6

            ftrv    xmtrx, fv0
            fmov.d  dr8, @(r0, %[a])
            add     %[st], %[a]
            fmov.d  dr10, @(r0, %[b])
            add     %[st], %[b]
            fmov.d  @%[a], dr8
            dt      %[n]
            fmov.d  @%[b], dr10

            ftrv    xmtrx, fv4
            fmov.d  dr12, @(r0, %[c])
            add     %[st], %[c]
            fmov.d  dr14, @(r0, %[d])
            add     %[st], %[d]
            fmov.d  @%[c], dr12
            bf/s    1b
            fmov.d  @%[d], dr14
        2:
            ftrv    xmtrx, fv8
            fmov.d  dr0, @%[x]
            fmov.d  dr2, @%[y]
            fmov.d  @(r0, %[x]), dr0
            fmov.d  @(r0, %[y]), dr2

            ftrv    xmtrx, fv12
            fmov.d  dr4, @%[z]
            fmov.d  dr6, @%[w]
            fmov.d  @(r0, %[z]), dr4
            fmov.d  @(r0, %[w]), dr6

            ftrv    xmtrx, fv0
            fmov.d  dr8, @%[a]
            fmov.d  dr10, @%[b]
            fmov.d  @(r0, %[a]), dr8
            fmov.d  @(r0, %[b]), dr10

            ftrv    xmtrx, fv4
            fmov.d  dr12, @%[c]
            fmov.d  dr14, @%[d]
            fmov.d  @(r0, %[c]), dr12
            fmov.d  @(r0, %[d]), dr14

            ftrv    xmtrx, fv8
            fmov.d  dr0, @(r0, %[x])
            fmov.d  dr2, @(r0, %[y])

            ftrv    xmtrx, fv12
            fmov.d  dr4, @(r0, %[z])
            fmov.d  dr6, @(r0, %[w])
            fmov.d  dr8, @(r0, %[a])
            fmov.d  dr10, @(r0, %[b])
            fmov.d  dr12, @(r0, %[c])
            fmov.d  dr14, @(r0, %[d])
        )"
        : [x] "+&r" (x), [y] "+&r" (y), [z] "+&r" (z), [w] "+&r" (w),
          [a] "+&r" (a), [b] "+&r" (b), [c] "+&r" (c), [d] "+&r" (d), [n] "+&r" (n),
          "=m" (*((shz_complex_t (*)[])s))
        : [st] "r" (stride * sizeof(shz_complex_t)), "z" (inc3 * sizeof(shz_complex_t)),
          "m" (*((const shz_complex_t (*)[])s))
        : "t", "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
          "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15");

        SHZ_FSCHG();

        angle -= step;
    }
}

// Applies the first stage, where each twiddle factor is used by exactly one 2-PT butterfly DIF.
static void shz_fft_first_stage(shz_complex_t* s, size_t stage, uint32_t step) {
    SHZ_ASSERT_FPSCR_SZ_(0);

    shz_complex_t* x = s;
    shz_complex_t* y = s + stage;
    size_t         n = (stage >> 1) - 1;
    uint32_t       a = -step;
    uint32_t       b = 0x40000000u + step;
    uint32_t       t;

    asm volatile(R"(
        fldi1   fr15
        fschg
        fmov.d  @%[x], dr4
        tst     %[n], %[n]
        fmov.d  @%[y], dr6
        bt.s    2f
        fneg    fr15
    1:
        ftrv    xmtrx, fv4
        swap.w  %[a], %[t]
        lds     %[t], fpul
        fsca    fpul, dr8
        swap.w  %[b], %[t]
        lds     %[t], fpul
        fsca    fpul, dr10
        sub     %[d], %[a]
        fmov.d  @(r0, %[x]), dr0
        add     %[d], %[b]
        fmov.d  @(r0, %[y]), dr2
        fmul    fr15, fr9
        fmov.d  dr4, @%[x]
        fmov.d  dr6, @%[y]
        fmov    dr10, xd2
        fmul    fr15, fr10
        fmov    dr8, xd14
        fmul    fr15, fr11
        fmov    dr10, xd10
        add     #8, %[x]        
        fneg    fr8
        add     #8, %[y]
        fneg    fr9
        fmov    dr8, xd6
        ftrv    xmtrx, fv0
        swap.w  %[a], %[t]
        lds     %[t], fpul
        fsca    fpul, dr8
        swap.w  %[b], %[t]
        lds     %[t], fpul
        fsca    fpul, dr10
        sub     %[d], %[a]
        fmov.d  @(r0, %[x]), dr4
        add     %[d], %[b]
        fmov.d  @(r0, %[y]), dr6
        fneg    fr9
        fmov.d  dr0, @%[x]
        add     #8, %[x]
        fmov.d  dr2, @%[y]
        fmov    dr10, xd2
        fmul    fr15, fr10
        fmov    dr8, xd14
        fmul    fr15, fr11
        fmov    dr10, xd10
        fmul    fr15, fr8
        fneg    fr9
        dt      %[n]
        fmov    dr8, xd6
        bf/s    1b
        add     #8, %[y]
    2:
        swap.w  %[a], %[t]
        ftrv    xmtrx, fv4
        lds     %[t], fpul
        fsca    fpul, dr8
        swap.w  %[b], %[t]
        lds     %[t], fpul
        fmov.d  @(r0, %[x]), dr0
        fsca    fpul, dr10
        fmov.d  @(r0, %[y]), dr2
        fmul    fr15, fr9
        fmov.d  dr4, @%[x]
        add     #8, %[x]
        fmov.d  dr6, @%[y]
        add     #8, %[y]
        fmov    dr10, xd2
        fmul    fr15, fr10
        fmov    dr8, xd14
        fmul    fr15, fr11
        fmov    dr10, xd10
        fmul    fr15, fr8
        fneg    fr9
        fmov    dr8, xd6
        ftrv    xmtrx, fv0
        fmov.d  dr0, @%[x]
        fmov.d  dr2, @%[y]
        fschg
    )"
    : [x] "+&r" (x), [y] "+&r" (y), [n] "+&r" (n), [a] "+&r" (a), [b] "+&r" (b), [t] "=&r" (t),
      "=m" (*((shz_complex_t (*)[])s))
    : [d] "r" (step), "z" (8), "m" (*((const shz_complex_t (*)[])s))
    : "t", "fpul", "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fr15");
}

// Applies the second stage, where each twiddle factor is used by two 2-PT butterfly DIFs.
static void shz_fft_second_stage(shz_complex_t* s, size_t stage, uint32_t step) {
    SHZ_ASSERT_FPSCR_SZ_(0);

    shz_complex_t* x = s;
    shz_complex_t* y = s + stage;
    size_t         n = stage - 1;
    uint32_t       a = -step;
    uint32_t       b = 0x40000000u + step;
    uint32_t       t;

    shz_xmtrx_update_fft_butterfly(0);

    asm volatile(R"(
        fmov.d  @%[x], dr0
        fmov.d  @%[y], dr2
        fldi1   fr15
        tst     %[n], %[n]
        fmov.d  @(r0, %[x]), dr4
        fneg    fr15
        bt.s      2f    
        fmov.d  @(r0, %[y]), dr6
    1:
        swap.w  %[a], %[t]
        ftrv    xmtrx, fv0
        lds     %[t], fpul
        fsca    fpul, dr8
        swap.w  %[b], %[t]
        ftrv    xmtrx, fv4
        lds     %[t], fpul
        fsca    fpul, dr10
        sub     %[d], %[a]
        fmov.d  dr0, @%[x]
        add     %[d], %[b]
        fmov.d  dr2, @%[y]
        fmul    fr15, fr9
        fmov.d  dr4, @(r0, %[x])
        add     #8, %[x]
        fmov.d  dr6, @(r0, %[y])
        add     #8, %[y]
        fmov    dr10, xd2
        fmul    fr15, fr10
        fmov.d  @%[x], dr0
        fmul    fr15, fr11
        fmov.d  @%[y], dr2
        fmov    dr8, xd14
        fmul    fr15, fr8
        fmov    dr10, xd10
        dt      %[n]
        fmov.d  @(r0, %[x]), dr4
        fneg    fr9
        fmov.d  @(r0, %[y]), dr6
        bf/s    1b
        fmov    dr8, xd6
    2:
        ftrv    xmtrx, fv0
        ftrv    xmtrx, fv4
        fmov.d  dr0, @%[x]
        fmov.d  dr2, @%[y]
        fmov.d  dr4, @(r0, %[x])
        fmov.d  dr6, @(r0, %[y])
    )"
    : [x] "+&r" (x), [y] "+&r" (y), [n] "+&r" (n), [a] "+&r" (a), [b] "+&r" (b), [t] "=&r" (t),
      "=m" (*((shz_complex_t (*)[])s))
    : [d] "r" (step), "z" (stage * 2 * sizeof(shz_complex_t)), "m" (*((const shz_complex_t (*)[])s))
    : "t", "fpul", "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fr15");

    SHZ_FSCHG();
}

// Applies the third stage, where each twiddle factor is used by four 2-PT butterfly DIFs.
static void shz_fft_third_stage(shz_complex_t* s, size_t stage, uint32_t step) {
    SHZ_ASSERT_FPSCR_SZ_(0);
    shz_complex_t* p   = s;
    shz_complex_t* q   = s;
    size_t         n   = stage - 1;
    uint32_t       ang = -step;
    uint32_t       bng = 0x40000000u + step;
    uint32_t       t;

    shz_xmtrx_update_fft_butterfly(0);

    asm volatile(R"(
            fldi1   fr15
            fmov.d  @%[p], dr0
            fneg    fr15
            fmov.d  @(r0, %[p]), dr2
            add     %[S], %[p]
            fmov.d  @%[p], dr4
            tst     %[n], %[n]
            fmov.d  @(r0, %[p]), dr6
            bt.s    2f
            add     %[S], %[p]
        1:
            swap.w  %[ang], %[t]
            ftrv    xmtrx, fv0
            lds     %[t], fpul
            fsca    fpul, dr8
            swap.w  %[bng], %[t]
            ftrv    xmtrx, fv4
            lds     %[t], fpul
            fsca    fpul, dr10
            sub     %[d], %[ang]
            fmov.d  dr0, @%[q]
            add     %[d], %[bng]
            fmul    fr15, fr9
            fmov.d  dr2, @(r0, %[q])
            add     %[S], %[q]
            fmov.d  @%[p], dr0
            fmov.d  @(r0, %[p]), dr2
            add     %[S], %[p]
            ftrv    xmtrx, fv0
            fmov.d  dr4, @%[q]
            fmov.d  dr6, @(r0, %[q])
            add     %[S], %[q]
            fmov.d  @%[p], dr4
            fmov.d  @(r0, %[p]), dr6
            sub     %[W], %[p]
            ftrv    xmtrx, fv4
            fmov.d  dr0, @%[q]
            fmov.d  dr2, @(r0, %[q])
            add     %[S], %[q]
            fmov.d  dr4, @%[q]
            fmov.d  dr6, @(r0, %[q])
            sub     %[W], %[q]
            fmov.d  @%[p], dr0
            fmov.d  @(r0, %[p]), dr2
            add     %[S], %[p]
            fmov    dr10, xd2
            fmul    fr15, fr10
            fmov.d  @%[p], dr4
            fmov.d  @(r0, %[p]), dr6
            fmul    fr15, fr11
            fmov    dr8, xd14
            add     %[S], %[p]
            fmul    fr15, fr8
            fmov    dr10, xd10
            dt      %[n]
            fneg    fr9
            bf/s    1b
            fmov    dr8, xd6
        2:
            ftrv    xmtrx, fv0
            ftrv    xmtrx, fv4
            fmov.d  dr0, @%[q]
            fmov.d  dr2, @(r0, %[q])
            add     %[S], %[q]
            fmov.d  @%[p], dr0
            fmov.d  @(r0, %[p]), dr2
            add     %[S], %[p]
            ftrv    xmtrx, fv0
            fmov.d  dr4, @%[q]
            fmov.d  dr6, @(r0, %[q])
            add     %[S], %[q]
            fmov.d  @%[p], dr4
            fmov.d  @(r0, %[p]), dr6
            sub     %[W], %[p]
            ftrv    xmtrx, fv4
            fmov.d  dr0, @%[q]
            fmov.d  dr2, @(r0, %[q])
            add     %[S], %[q]
            fmov.d  dr4, @%[q]
            fmov.d  dr6, @(r0, %[q])
            sub     %[W], %[q]
    )"
    : [p] "+&r" (p), [q] "+&r" (q), [n] "+&r" (n), [ang] "+&r" (ang), [bng] "+&r" (bng), [t] "=&r" (t),
      "=m" (*((shz_complex_t (*)[])s))
    : [d] "r" (step), [S] "r" (stage * 2 * sizeof(shz_complex_t)),
      [W] "r" ((4 - 1) * stage * 2 * sizeof(shz_complex_t) - sizeof(shz_complex_t)),
      "z" (stage * sizeof(shz_complex_t)), "m" (*((const shz_complex_t (*)[])s))
    : "t", "fpul", "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fr15");

    SHZ_FSCHG();
}

// Applies the fourth stage, where each twiddle factor is used by eight 2-PT butterfly DIFs.
static void shz_fft_fourth_stage(shz_complex_t* s, size_t stage, uint32_t step) {
    SHZ_ASSERT_FPSCR_SZ_(0);
    shz_complex_t* p   = s;
    shz_complex_t* q   = s;
    size_t         n   = stage - 1;
    uint32_t       ang = -step;
    uint32_t       bng = 0x40000000u + step;
    uint32_t       t;

    shz_xmtrx_update_fft_butterfly(0);

    asm volatile(R"(
            fldi1   fr15
            fmov.d  @%[p], dr0
            fneg    fr15
            fmov.d  @(r0, %[p]), dr2
            add     %[S], %[p]
            fmov.d  @%[p], dr4
            tst     %[n], %[n]
            fmov.d  @(r0, %[p]), dr6
            add     %[S], %[p]
            bt.s    2f
        1:
            ftrv    xmtrx, fv0
            swap.w  %[ang], %[t]
            lds     %[t], fpul
            fsca    fpul, dr8
            swap.w  %[bng], %[t]
            ftrv    xmtrx, fv4
            lds     %[t], fpul
            fsca    fpul, dr10
            sub     %[d], %[ang]
            fmov.d  dr0, @%[q]
            add     %[d], %[bng]
            fmov.d  dr2, @(r0, %[q])
            fmul    fr15, fr9
            fmov.d  @%[p], dr0
            add     %[S], %[q]
            fmov.d  @(r0, %[p]), dr2
            add     %[S], %[p]
            fmov.d  dr4, @%[q]
            ftrv    xmtrx, fv0
            fmov.d  dr6, @(r0, %[q])
            fmov.d  @%[p], dr4
            add     %[S], %[q]    
            fmov.d  @(r0, %[p]), dr6
            add     %[S], %[p]
            fmov.d  dr0, @%[q]
            ftrv    xmtrx, fv4
            fmov.d  dr2, @(r0, %[q])
            add     %[S], %[q]
            fmov.d  @%[p], dr0
            fmov.d  @(r0, %[p]), dr2
            add     %[S], %[p]
            ftrv    xmtrx, fv0
            fmov.d  dr4, @%[q]
            fmov.d  dr6, @(r0, %[q])
            add     %[S], %[q]
            fmov.d  @%[p], dr4
            fmov.d  @(r0, %[p]), dr6
            add     %[S], %[p]
            ftrv    xmtrx, fv4
            fmov.d  dr0, @%[q]
            fmov.d  dr2, @(r0, %[q])
            add     %[S], %[q]
            fmov.d  @%[p], dr0
            fmov.d  @(r0, %[p]), dr2
            add     %[S], %[p]
            ftrv    xmtrx, fv0
            fmov.d  dr4, @%[q]
            fmov.d  dr6, @(r0, %[q])
            add     %[S], %[q]
            fmov.d  @%[p], dr4
            fmov.d  @(r0, %[p]), dr6
            sub     %[W], %[p]
            ftrv    xmtrx, fv4
            fmov.d  dr0, @%[q]
            fmov.d  dr2, @(r0, %[q])
            add     %[S], %[q]
            fmov.d  dr4, @%[q]
            fmov.d  dr6, @(r0, %[q])
            sub     %[W], %[q]
            fmov.d  @%[p], dr0
            fmov.d  @(r0, %[p]), dr2
            add     %[S], %[p]
            fmov    dr10, xd2
            fmul    fr15, fr10
            fmov.d  @%[p], dr4
            fmov.d  @(r0, %[p]), dr6
            fmul    fr15, fr11
            fmov    dr8, xd14
            add     %[S], %[p]
            fmul    fr15, fr8
            fmov    dr10, xd10
            dt      %[n]
            fneg    fr9
            bf/s    1b
            fmov    dr8, xd6
        2:
            ftrv    xmtrx, fv0
            ftrv    xmtrx, fv4
            fmov.d  dr0, @%[q]
            fmov.d  dr2, @(r0, %[q])
            add     %[S], %[q]
            fmov.d  @%[p], dr0
            fmov.d  @(r0, %[p]), dr2
            add     %[S], %[p]
            ftrv    xmtrx, fv0
            fmov.d  dr4, @%[q]
            fmov.d  dr6, @(r0, %[q])
            add     %[S], %[q]
            fmov.d  @%[p], dr4
            fmov.d  @(r0, %[p]), dr6
            add     %[S], %[p]
            ftrv    xmtrx, fv4
            fmov.d  dr0, @%[q]
            fmov.d  dr2, @(r0, %[q])
            add     %[S], %[q]
            fmov.d  @%[p], dr0
            fmov.d  @(r0, %[p]), dr2
            add     %[S], %[p]
            ftrv    xmtrx, fv0
            fmov.d  dr4, @%[q]
            fmov.d  dr6, @(r0, %[q])
            add     %[S], %[q]
            fmov.d  @%[p], dr4
            fmov.d  @(r0, %[p]), dr6
            add     %[S], %[p]
            ftrv    xmtrx, fv4
            fmov.d  dr0, @%[q]
            fmov.d  dr2, @(r0, %[q])
            add     %[S], %[q]
            fmov.d  @%[p], dr0
            fmov.d  @(r0, %[p]), dr2
            add     %[S], %[p]
            ftrv    xmtrx, fv0
            fmov.d  dr4, @%[q]
            fmov.d  dr6, @(r0, %[q])
            add     %[S], %[q]
            fmov.d  @%[p], dr4
            fmov.d  @(r0, %[p]), dr6
            sub     %[W], %[p]
            ftrv    xmtrx, fv4
            fmov.d  dr0, @%[q]
            fmov.d  dr2, @(r0, %[q])
            add     %[S], %[q]
            fmov.d  dr4, @%[q]
            fmov.d  dr6, @(r0, %[q])
            sub     %[W], %[q]
    )"
    : [p] "+&r" (p), [q] "+&r" (q), [n] "+&r" (n), [ang] "+&r" (ang), [bng] "+&r" (bng), [t] "=&r" (t),
      "=m" (*((shz_complex_t (*)[])s))
    : [d] "r" (step), [S] "r" (stage * 2 * sizeof(shz_complex_t)),
      [W] "r" ((8 - 1) * stage * 2 * sizeof(shz_complex_t) - sizeof(shz_complex_t)),
      "z" (stage * sizeof(shz_complex_t)), "m" (*((const shz_complex_t (*)[])s))
    : "t", "fpul", "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
      "fr8", "fr9", "fr10", "fr11", "fr15");

    SHZ_FSCHG();
}

// Applies the last stage and the bit-reversal of a DIF FFT together, writing each butterfly straight to its reversed index.
static void shz_fft_last_stage(shz_complex_t* s, size_t size, bool inverse) {
    SHZ_ASSERT_FPSCR_SZ_(0);

    const unsigned bits = __builtin_ctz(size) - 2;
    const unsigned lo   = bits >> 1;
    const unsigned hi   = bits - lo;
    const size_t   rows = 1u << hi;
    const size_t   step = (2 * sizeof(shz_complex_t)) << lo;
    const size_t   half = size * (sizeof(shz_complex_t) / 2);
    uint32_t       off[rows];

    off[0] = 0;
    for(size_t k = 1; k < rows; ++k)
        off[k] = (off[k >> 1] >> 1) | ((k & 1) << (hi + 3));

    if(inverse)
        shz_xmtrx_init_scaled_fft_butterfly(1.0f / (float)size);
    else
        shz_xmtrx_update_fft_butterfly(0);

    for(size_t a = 0; a < (1u << lo); ++a) {
        const uintptr_t row = (uintptr_t)s + (off[a] >> (hi - lo) << hi);
        uintptr_t       p   = (uintptr_t)s + a * (2 * sizeof(shz_complex_t));

        for(size_t b = 0; b < rows; ++b, p += step) {
            const uintptr_t q = row + off[b];

            if(p <= q) {
                asm volatile(R"(
                    fmov.d  @%[pa], dr0
                    fmov.d  @%[pb], dr2
                    fmov.d  @(r0, %[pa]), dr4
                    fmov.d  @(r0, %[pb]), dr6
                    ftrv    xmtrx, fv0
                    fmov.d  @%[qa], dr8
                    fmov.d  @%[qb], dr10
                    ftrv    xmtrx, fv4
                    fmov.d  @(r0, %[qa]), dr12
                    fmov.d  @(r0, %[qb]), dr14
                    ftrv    xmtrx, fv8
                    fmov.d  dr0, @%[qa]
                    fmov.d  dr2, @(r0, %[qa])
                    ftrv    xmtrx, fv12
                    fmov.d  dr4, @%[qb]
                    fmov.d  dr6, @(r0, %[qb])
                    fmov.d  dr8, @%[pa]
                    fmov.d  dr10, @(r0, %[pa])
                    fmov.d  dr12, @%[pb]
                    fmov.d  dr14, @(r0, %[pb])
                )"
                :
                : [pa] "r" (p), [pb] "r" (p + sizeof(shz_complex_t)),
                  [qa] "r" (q), [qb] "r" (q + sizeof(shz_complex_t)), "z" (half)
                : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7",
                  "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15",
                  "memory");
            }
        }
    }

    SHZ_FSCHG();
}

/* Main entry-point for performing an FFT in-place over the given buffer of the given size.

   NOTE: Buffer must be 8-byte aligned for pairwise loads/stores into the FPU, and size must
         be a power-of-two.

   This particular algorithm is a radix-2 decimation in frequency domain (DIF) FFT, where the
   innermost loops of 2-point butterfly operations have been unrolled to N-points per iteration.
*/
static void shz_fft_run(shz_complex_t* s, size_t size, bool inverse) {
    // Buffer must be 8-byte aligned and a nonzero power-of-two size.
    assert(size && !(size & (size - 1)));
    SHZ_ASSERT_ALIGNED(s, 8);

    if(size == 2) {
        const shz_complex_t a = s[0];
        const shz_complex_t b = s[1];

        s[0] = shz_caddf(a, b);
        s[1] = shz_csubf(a, b);

        if(inverse) {
            s[0] = shz_cscalef(s[0], 0.5f);
            s[1] = shz_cscalef(s[1], 0.5f);
        }
        return;
    }

    // Preinitialize XMTRX with an FFT butterfly matrix.
    shz_xmtrx_init_fft_butterfly(0);

    // Loop for each stage of the FFT.
    for(size_t twiddle = size >> 1, pairs = 1; twiddle > 0; twiddle >>= 1, pairs <<= 1) {
        // Twiddle increment for the current stage, as a fraction of a turn in 32-bit fixed-point.
        const uint32_t twiddle_mag  = 0x80000000u >> __builtin_ctz(twiddle);
        const uint32_t twiddle_step = inverse? -twiddle_mag : twiddle_mag;

        /* Select the unrolled, optimized inner loop implementation,
           based on how many pairs are being processed at the current stage.
        */
        if(twiddle == 1)
            shz_fft_last_stage(s, size, inverse);           // Last stage, fused with bit-reversal.
        else if(pairs == 8)
            shz_fft_fourth_stage(s, twiddle, twiddle_step); // Fourth stage, pipelined.
        else if(pairs == 4)
            shz_fft_third_stage(s, twiddle, twiddle_step);  // Third stage, pipelined.
        else if(!(pairs & 7))
            shz_fft_16pt(s, size, twiddle, twiddle_step);   // 16-PT DIF butterfly.
        else if(pairs == 2)
            shz_fft_second_stage(s, twiddle, twiddle_step); // Second stage, pipelined.
        else
            shz_fft_first_stage(s, twiddle, twiddle_step);  // First stage, pipelined.
    }
}

void shz_fft_dc(shz_complex_t* s, size_t size) {
    shz_fft_run(s, size, false);
}

void shz_ifft_dc(shz_complex_t* s, size_t size) {
    shz_fft_run(s, size, true);
}
