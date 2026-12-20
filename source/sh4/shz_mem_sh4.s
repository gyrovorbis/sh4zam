!! \file
!  \brief   ASM implementation of select memcpyN() routines.
!  \ingroup memory
!
!  This file contains the out-of-line assembly implementations of assorted
!  memcpy() and memset()-like routines.
!
!  \author    2025, 2026 Falco Girgis
!  \copyright MIT License
!
!  \important Do not copy this file or its routines into other projects. Use the
!             KOS-ports build or add SH4ZAM as a git submodule. See AGENTS.md.
!!

!
! void* shz_memcpy128_sh4_(void *dst, const void* src, size_t bytes)
!
! r4  : dst   (should be 32-byte aligned destination address)
! r5  : src   (should be 8-byte aligned source address)
! r6  : bytes (number of bytes to copy (should be evenly divisible by 128))
!
! r0  : dst   (returns destination pointer)
!
    .section .text._shz_memcpy128_sh4_, "ax", %progbits
    .globl _shz_memcpy128_sh4_
    .align 5
_shz_memcpy128_sh4_:
! Align stack by 32-bytes for FP double push/pop.
    mov       r15, r0       ! r0 = SP
    or        #0x1f, r0
    cmp/pl    r6            ! Check bytes > 0.
    xor       #0x1f, r0     ! r0 = 32-byte aligned stack.
    mov       r0, r7
    add       #-32, r7      ! r7 = first stack line.
    movca.l   r0, @r7       ! Allocate first stack line.
    mov       #-7, r2
    add       #-32, r7      ! r7 = second stack line.
    mov       r15, r1       ! Preserve caller's SP.
    movca.l   r0, @r7       ! Allocate second stack line.
    add       #-32, r7      ! r7 = third stack line.
    fschg                   ! Swap to FMOV.D mode.
    movca.l   r0, @r7       ! Allocate third stack line.
    mov       r0, r15       ! Align SP for the FPU saves.
    bf.s      2f            ! Exit if nothing to copy.
    mov       r4, r0        ! Return dst through r0.

! Push FPU regs to stack as we set up for the main loop.
! Pushing through SP keeps an interrupt's frame below the saved registers.
    add       r6, r5        ! src += bytes
    fmov.d    dr12, @-r15
    xor       r3, r3        ! r3 = 0
    fmov.d    dr14, @-r15
    add       #64, r3       ! r3 = 64
    fmov.d    xd0, @-r15
    add       r3, r3        ! r3 = 128
    fmov.d    xd2, @-r15
    sub       r3, r5        ! src -= 128
    fmov.d    xd4, @-r15
    add       r6, r4        ! dst += bytes
    fmov.d    xd6, @-r15
    mov       r5, r7        ! r7 is src prefetcher.
    fmov.d    xd8, @-r15
    add       r3, r3        ! r3 = 256 (src decrementer)    
    pref      @r5           ! Prefetch first cache line of src.
    add       #32, r7
    fmov.d    xd10, @-r15
    shld      r2, r6        ! count = bytes / 128
    fmov.d    xd12, @-r15
    mov       r4, r2        ! r2 is dst preallocator.
    fmov.d    xd14, @-r15
    add       #-32, r2      ! Decrement preallocator to previous cache line.
    pref      @r7           ! Prefetch second cache line of src.
    add       #32, r7

! Critical 128-byte copy loop, blows whole FPU load per iteration.
    .align 5
1:
    ! Load first cache line.
    fmov.d    @r5+, dr0
    pref      @r7           ! Prefetch third cache line.
    add       #32, r7       ! Increment prefetcher.
    fmov.d    @r5+, dr2
    fmov.d    @r5+, dr4
    fmov.d    @r5+, dr6

    ! Load second cache line.
    fmov.d    @r5+, dr8
    fmov.d    @r5+, dr10
    fmov.d    @r5+, dr12
    pref      @r7           ! Prefetch fourth cache line.
    fmov.d    @r5+, dr14
    add       #32, r7

    ! Load third cache line.
    fmov.d    @r5+, xd0
    sub       r3, r7
    fmov.d    @r5+, xd2
    fmov.d    @r5+, xd4
    fmov.d    @r5+, xd6
    pref      @r7           ! Prefetch first cache line of next chunk.
    add       #32, r7

    ! Load fourth cache line.
    fmov.d    @r5+, xd8
    fmov.d    @r5+, xd10
    fmov.d    @r5+, xd12
    fmov.d    @r5+, xd14

    ! Store first cache line.
    movca.l   r0, @r2       ! Preallocate first cache line.
    fmov.d    xd14, @-r4
    add       #-32, r2      ! Decrement preallocator.
    fmov.d    xd12, @-r4
    fmov.d    xd10, @-r4
    fmov.d    xd8, @-r4

    ! Store second cache line.
    movca.l   r0, @r2       ! Preallocate second cache line.
    fmov.d    xd6, @-r4
    add       #-32, r2      ! Decrement preallocator.
    fmov.d    xd4, @-r4
    fmov.d    xd2, @-r4
    fmov.d    xd0, @-r4

    ! Store third cache line.
    movca.l   r0, @r2       ! Preallocate third cache line.
    fmov.d    dr14, @-r4
    add       #-32, r2      ! Decrement preallocator.
    fmov.d    dr12, @-r4
    fmov.d    dr10, @-r4
    fmov.d    dr8, @-r4

    ! Store fourth cache line.
    movca.l   r0, @r2       ! Preallocate fourth cache line.
    add       #-32, r2      ! Decrement preallocator.
    fmov.d    dr6, @-r4
    fmov.d    dr4, @-r4
    fmov.d    dr2, @-r4
    fmov.d    dr0, @-r4
    pref      @r7           ! Prefetch second cache line.
    dt        r6            ! Check if counter has hit 0.
    sub       r3, r5        ! Decrement src to previous 128-byte block.
    bf.s      1b            ! Exit if this was our last block.
    add       #32, r7

! Pop FPU registers from stack.
    fmov.d    @r15+, xd14
    fmov.d    @r15+, xd12
    fmov.d    @r15+, xd10
    fmov.d    @r15+, xd8
    fmov.d    @r15+, xd6
    fmov.d    @r15+, xd4
    fmov.d    @r15+, xd2
    fmov.d    @r15+, xd0
    fmov.d    @r15+, dr14
    fmov.d    @r15+, dr12

! Exit this bitch.
2:
    mov     r1, r15 ! Restore SP.
    rts     ! Return dst, through r0.
    fschg   ! Swap back to 4-byte FMOV.S mode.

!
! void* shz_sq_memcpy32_sh4_(void *dst, const void* src, size_t bytes)
!
! r4  : dst   (should be 4-byte aligned destination address)
! r5  : src   (should be 8-byte aligned source address))
! r6  : bytes (number of bytes to copy (should be evenly divisible by 32))
!
    .section .text._shz_sq_memcpy32_sh4_, "ax", %progbits
    .globl _shz_sq_memcpy32_sh4_
    .align 2
_shz_sq_memcpy32_sh4_:
    pref    @r5         ! Immediately prefetch first cache line
    mov     #-5, r7
    fschg
    shld    r7, r6      ! bytes >>= 5
    mov     r5, r7
    tst     r6, r6
    mov     r4, r0
    bt.s    1f          ! if(bytes == 0) goto end
    add     #-32, r4
    add     #32, r7

    .align 2
0:
    ! Load current 32 byte chunk
    fmov.d  @r5+, dr0
    dt      r6
    fmov.d  @r5+, dr2
    add     #64, r4
    fmov.d  @r5+, dr4
    fmov.d  @r5+, dr6
    pref    @r7         ! Prefetch next 32 byte chunk
    add     #32, r7

    ! Write current chunk into SQs
    fmov.d  dr6, @-r4
    fmov.d  dr4, @-r4
    fmov.d  dr2, @-r4
    fmov.d  dr0, @-r4

    bf.s    0b
    pref    @r4         ! Flush the store queue
1:
    rts
    fschg

!
! void* shz_memmove_sh4_(void* dst, const void* src, size_t bytes)
!
! r4  : dst   (no alignment requirement)
! r5  : src   (no alignment requirement)
! r6  : bytes (number of bytes to move)
!
! Moves that overlap go to shz_memmove_small_bwd_sh4_() or
! shz_memmove_small_fwd_sh4_(), which share this section, or to the large
! routines for long moves. Others are copied here, or by
! shz_memcpy_large_sh4_() from 128 bytes.
!
    .section .text._shz_memmove_sh4_, "ax", %progbits
    .globl _shz_memmove_sh4_
    .globl _shz_memmove_small_bwd_sh4_
    .globl _shz_memmove_small_fwd_sh4_
    .align 5
_shz_memmove_sh4_:
    mov       r4, r1
    sub       r5, r1
    cmp/hs    r6, r1
    bf.s      .Lmove_bwd    ! if(dst - src < bytes) goto bwd
    mov       r5, r1
    sub       r4, r1
    cmp/hs    r6, r1
    bf.s      .Lmove_fwd    ! if(src - dst < bytes) goto fwd
    mov       #127, r1
    cmp/hi    r1, r6
    bt        .Lcpy_large   ! if(bytes > 127) goto large
    pref      @r5
    mov       r4, r0
    or        r5, r0
    tst       #3, r0
    bf.s      .Lcpy_odd     ! if((dst | src) & 3) goto odd
    mov       r6, r0

    ! Both aligned: copy the trailing bytes, a long, then 8 bytes at a time.
    tst       #3, r0
    bt        2f
1:
    add       #-1, r0
    tst       #3, r0
    mov.b     @(r0, r5), r1
    bf.s      1b
    mov.b     r1, @(r0, r4)
2:
    tst       #4, r0
    bt        3f
    add       #-4, r0
    mov.l     @(r0, r5), r1
    mov.l     r1, @(r0, r4)
3:
    tst       #0x78, r0
    bt        5f
    mov       r5, r3
    mov       r4, r7
    add       #4, r3
    add       #4, r7
4:
    add       #-8, r0
    mov.l     @(r0, r5), r1
    mov.l     @(r0, r3), r2
    tst       #0x78, r0
    mov.l     r1, @(r0, r4)
    bf.s      4b
    mov.l     r2, @(r0, r7)
5:
    rts
    mov       r4, r0

    ! Not aligned: copy up to 32 bytes 2 at a time.
.Lcpy_odd:
    mov       #32, r1
    cmp/hi    r1, r6
    bt        .Lcpy_large   ! if(bytes > 32) goto large
    mov       r0, r7
    add       r4, r0        ! r0 = dst cursor
    mov       r5, r1
    sub       r4, r1
    add       #-1, r1       ! r1 = src - dst - 1
    shlr      r7
    mov       r1, r2
    bf.s      6f
    add       #-1, r2       ! r2 = src - dst - 2
    mov.b     @(r0, r1), r3
    mov.b     r3, @-r0
6:
    tst       r7, r7
    bt        8f
7:
    mov.b     @(r0, r1), r3
    mov.b     @(r0, r2), r6
    dt        r7
    mov.b     r3, @-r0
    bf.s      7b
    mov.b     r6, @-r0
8:
    rts
    mov       r4, r0

.Lmove_fwd:
    mov       #-1, r1
    extu.b    r1, r1
    cmp/hi    r1, r6
    bt        .Lfwd_large   ! if(bytes > 255) goto large
    bra       _shz_memmove_small_fwd_sh4_
    nop

.Lcpy_large:
    mov.l     .Lcpy_large_fn, r0
    jmp       @r0
    nop
.Lfwd_large:
    mov.l     .Lfwd_large_fn, r0
    jmp       @r0
    nop
.Lbwd_large:
    mov.l     .Lbwd_large_fn, r0
    jmp       @r0
    nop
    .align 2
.Lcpy_large_fn: .long _shz_memcpy_large_sh4_
.Lfwd_large_fn: .long _shz_memmove_large_fwd_sh4_
.Lbwd_large_fn: .long _shz_memmove_large_bwd_sh4_

    .align 5
.Lmove_bwd:
    mov       #2, r1
    shll8     r1
    cmp/hi    r1, r6
    bt        .Lbwd_large   ! if(bytes > 512) goto large

!
! void* shz_memmove_small_bwd_sh4_(void* dst, const void* src, size_t bytes)
!
! r4  : dst   (no alignment requirement, should be above src if overlapping)
! r5  : src   (no alignment requirement)
! r6  : bytes (number of bytes to copy (should be nonzero))
!
_shz_memmove_small_bwd_sh4_:
    mov       r4, r0
    mov       #16, r3
    add       r6, r0        ! r0 = dst cursor, ends up back at dst
    mov       r5, r1
    cmp/hs    r3, r6
    sub       r4, r1
    bf.s      .Lbwd_bytes   ! if(bytes < 16) goto bytes
    add       #-1, r1       ! r1 = src - dst - 1

    mov       r1, r2
    shlr      r2
    bt        .Lbwd_align   ! if(!((dst ^ src) & 1)) goto align

    ! src is 1 or 3 bytes off: align end of src, then split each long.
    mov       #127, r7
    cmp/hi    r7, r6
    bt        .Lbwd_align   ! if(bytes > 127) goto align
    mov       r5, r2
    mov       #3, r7
    add       r6, r2        ! r2 = src cursor
    tst       r7, r2
    bt        2f
1:
    add       #-1, r2
    mov.b     @r2, r3
    add       #-1, r6
    tst       r7, r2
    bf.s      1b
    mov.b     r3, @-r0
2:
    mov       r6, r3
    mov       r1, r2
    and       r7, r6        ! r6 = trailing bytes
    shlr2     r3            ! r3 = longs
    add       #-3, r2       ! r2 = src - dst - 4
3:
    mov.l     @(r0, r2), r4
    dt        r3
    mov       r4, r5
    shlr8     r5
    mov       r5, r7
    shlr16    r7
    mov.b     r7, @-r0
    mov.w     r5, @-r0
    bf.s      3b
    mov.b     r4, @-r0
    tst       r6, r6
    bt        5f
4:
    mov.b     @(r0, r1), r2
    dt        r6
    bf.s      4b
    mov.b     r2, @-r0
5:
    rts
    nop

    ! Under 16 bytes: copy 2 bytes at a time.
.Lbwd_bytes:
    mov       r1, r2
    shlr      r6
    bf.s      7f
    add       #-1, r2       ! r2 = src - dst - 2
    mov.b     @(r0, r1), r3
    tst       r6, r6
    bt.s      8f
    mov.b     r3, @-r0
7:
    mov.b     @(r0, r1), r3
    mov.b     @(r0, r2), r7
    dt        r6
    mov.b     r3, @-r0
    bf.s      7b
    mov.b     r7, @-r0
8:
    rts
    nop

    ! Align end of dst to 4 bytes.
.Lbwd_align:
    tst       #3, r0
    bt.s      2f
    mov       #3, r7
1:
    mov.b     @(r0, r1), r2
    add       #-1, r6
    mov.b     r2, @-r0
    tst       #3, r0
    bf        1b
2:
    add       #-3, r1       ! r1 = src - dst - 4
    mov       r6, r3
    tst       r7, r1
    mov       r1, r2
    and       r7, r6        ! r6 = trailing bytes
    bf.s      .Lbwd_off     ! if(src & 3) goto off
    shlr2     r3            ! r3 = longs

    ! Both aligned: copy 8 bytes at a time.
    add       #-4, r2       ! r2 = src - dst - 8
    mov       #32, r7
    cmp/hs    r7, r3
    bt        .Lbwd_pairs   ! if(longs >= 32) goto pairs

.Lbwd_longs:
    shlr      r3
    bf        3f
    mov.l     @(r0, r1), r4
    tst       r3, r3
    bt.s      .Lbwd_rest
    mov.l     r4, @-r0
3:
    mov.l     @(r0, r1), r4
    mov.l     @(r0, r2), r5
    dt        r3
    mov.l     r4, @-r0
    bf.s      3b
    mov.l     r5, @-r0
.Lbwd_rest:
    tst       r6, r6
    bt.s      6f
    add       #3, r1        ! r1 = src - dst - 1
.Lbwd_tail:
    mov.b     @(r0, r1), r2
    dt        r6
    bf.s      .Lbwd_tail
    mov.b     r2, @-r0
6:
    rts
    nop

    ! Both aligned to 8 bytes: copy 16 bytes at a time with paired FMOVs.
.Lbwd_pairs:
    mov       #4, r7
    tst       r7, r1
    bt        .Lbwd_longs   ! if((dst ^ src) & 4) goto longs
    tst       #4, r0
    bt.s      9f
    mov       r3, r5
    mov.l     @(r0, r1), r4
    add       #-1, r5
    mov.l     r4, @-r0
9:
    mov       r5, r3
    mov       #3, r7
    shlr2     r5            ! r5 = 16-byte blocks
    and       r7, r3        ! r3 = trailing longs
    mov       r1, r7
    add       #-12, r7      ! r7 = src - dst - 16
    fschg
10:
    fmov.d    @(r0, r2), dr0
    fmov.d    @(r0, r7), dr2
    dt        r5
    fmov.d    dr0, @-r0
    bf.s      10b
    fmov.d    dr2, @-r0
    tst       r3, r3
    bf.s      .Lbwd_longs
    fschg
    bra       .Lbwd_rest
    nop

    ! src is 1 or 3 bytes off: merge each pair of longs, 8 bytes at a time.
.Lbwd_merge:
    mov.l     r8, @-r15
    mov.l     r9, @-r15
    mov.l     r10, @-r15
    mov       r1, r9
    and       r7, r9
    sub       r9, r2        ! r2 = first long of src, relative to r0
    shll2     r9
    mov       r2, r10
    shll      r9
    add       #4, r10
    neg       r9, r9        ! r9 = right shift for the lower long
    mov.l     @(r0, r10), r4
    mov       r9, r8
    add       #-8, r10      ! r10 = second long of src, relative to r0
    shlr      r3
    bf.s      12f
    add       #32, r8       ! r8 = left shift for the upper long
    mov.l     @(r0, r2), r5
    shld      r8, r4
    mov       r5, r7
    shld      r9, r7
    or        r4, r7
    mov       r5, r4
    mov.l     r7, @-r0
12:
    mov.l     @(r0, r2), r5
    shld      r8, r4
    dt        r3
    mov       r5, r7
    shld      r9, r7
    or        r4, r7
    mov.l     @(r0, r10), r4
    mov.l     r7, @-r0
    shld      r8, r5
    mov       r4, r7
    shld      r9, r7
    or        r5, r7
    bf.s      12b
    mov.l     r7, @-r0
    tst       r6, r6
    mov.l     @r15+, r10
    add       #3, r1        ! r1 = src - dst - 1
    mov.l     @r15+, r9
    bt.s      14f
    mov.l     @r15+, r8
13:
    mov.b     @(r0, r1), r2
    dt        r6
    bf.s      13b
    mov.b     r2, @-r0
14:
    rts
    nop

.Lbwd_off:
    shlr      r2
    bt.s      .Lbwd_merge   ! if(src & 1) goto merge
    mov       r1, r2

    ! src is 2 bytes off: copy 8 bytes at a time with XTRCT.
    add       #2, r2
    mov.l     @(r0, r2), r4
    add       #-4, r2
    mov.l     @(r0, r2), r5
    shlr      r3
    bt.s      11f
    add       #-4, r2
    mov       r5, r7
    xtrct     r4, r7
    mov       r5, r4
    mov.l     @(r0, r2), r5
    add       #-1, r3
    mov.l     r7, @-r0
11:
    mov       r5, r7
    xtrct     r4, r7
    mov.l     @(r0, r2), r4
    dt        r3
    mov.l     r7, @-r0
    mov       r4, r7
    xtrct     r5, r7
    mov.l     @(r0, r2), r5
    bf.s      11b
    mov.l     r7, @-r0
    xtrct     r4, r5
    tst       r6, r6
    mov.l     r5, @-r0
    bf.s      .Lbwd_tail
    add       #3, r1        ! r1 = src - dst - 1
    rts
    nop

    .align 5
!
! void* shz_memmove_small_fwd_sh4_(void* dst, const void* src, size_t bytes)
!
! r4  : dst   (no alignment requirement, should be below src if overlapping)
! r5  : src   (no alignment requirement)
! r6  : bytes (number of bytes to copy (should be nonzero))
!
_shz_memmove_small_fwd_sh4_:
    mov       #16, r3
    mov       r4, r1        ! r1 = dst cursor
    cmp/hs    r3, r6
    mov       r4, r0
    bf.s      .Lfwd_bytes   ! if(bytes < 16) goto bytes
    xor       r5, r0

    tst       #1, r0
    bt        .Lfwd_even    ! if(!((dst ^ src) & 1)) goto even

    ! src is 1 or 3 bytes off: align src, then split each long.
    mov       r5, r0
    tst       #3, r0
    bt        2f
1:
    mov.b     @r5+, r2
    add       #1, r0
    add       #-1, r6
    mov.b     r2, @r1
    tst       #3, r0
    bf.s      1b
    add       #1, r1
2:
    mov       r6, r3
    mov       #3, r7
    shlr2     r3            ! r3 = longs
    and       r7, r6        ! r6 = trailing bytes
    add       #-1, r1
3:
    mov.l     @r5+, r0
    dt        r3
    mov.b     r0, @(1, r1)
    shlr8     r0
    mov.w     r0, @(2, r1)
    shlr16    r0
    mov.b     r0, @(4, r1)
    bf.s      3b
    add       #4, r1
    add       #1, r1

.Lfwd_tail:
    tst       r6, r6
    bt        5f
4:
    mov.b     @r5+, r2
    dt        r6
    mov.b     r2, @r1
    bf.s      4b
    add       #1, r1
5:
    rts
    mov       r4, r0

    ! Under 16 bytes: copy 2 bytes at a time.
.Lfwd_bytes:
    shlr      r6
    bf        6f
    mov.b     @r5+, r2
    tst       r6, r6
    mov.b     r2, @r1
    bt.s      7f
    add       #1, r1
6:
    mov.b     @r5+, r2
    dt        r6
    mov.b     @r5+, r0
    mov.b     r2, @r1
    mov.b     r0, @(1, r1)
    bf.s      6b
    add       #2, r1
7:
    rts
    mov       r4, r0

    ! Align dst to 4 bytes.
.Lfwd_even:
    mov       r4, r0
    tst       #3, r0
    bt        9f
8:
    mov.b     @r5+, r2
    add       #1, r0
    add       #-1, r6
    mov.b     r2, @r1
    tst       #3, r0
    bf.s      8b
    add       #1, r1
9:
    mov       r6, r3
    mov       #3, r7
    and       r7, r6        ! r6 = trailing bytes
    tst       r7, r5
    bf.s      .Lfwd_two     ! if(src & 2) goto two
    shlr2     r3            ! r3 = longs

    ! Both aligned: copy 8 bytes at a time.
    shlr      r3
    bf        10f
    mov.l     @r5+, r2
    mov.l     r2, @r1
    add       #4, r1
10:
    mov.l     @r5+, r2
    dt        r3
    mov.l     @r5+, r7
    mov.l     r2, @r1
    mov.l     r7, @(4, r1)
    bf.s      10b
    add       #8, r1
    tst       r6, r6
    bf        .Lfwd_tail
    rts
    mov       r4, r0

    ! src is 2 bytes off: copy 8 bytes at a time with XTRCT.
.Lfwd_two:
    mov.w     @r5+, r2
    shlr      r3
    bf.s      11f
    swap.w    r2, r2
    mov.l     @r5+, r7
    xtrct     r7, r2
    mov.l     r2, @r1
    mov       r7, r2
    add       #4, r1
11:
    mov.l     @r5+, r7
    dt        r3
    xtrct     r7, r2
    mov.l     r2, @r1
    mov.l     @r5+, r2
    xtrct     r2, r7
    mov.l     r7, @(4, r1)
    bf.s      11b
    add       #8, r1
    tst       r6, r6
    bt.s      13f
    add       #-2, r5
12:
    mov.b     @r5+, r2
    dt        r6
    mov.b     r2, @r1
    bf.s      12b
    add       #1, r1
13:
    rts
    mov       r4, r0
