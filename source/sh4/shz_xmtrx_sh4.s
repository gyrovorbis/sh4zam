!! \file
!  \brief   ASM implementations of select XMTRX routines.
!  \ingroup xmtrx
!
!  This file contains the out-of-line assembly implementation of the XMTRX API.
!
!  \author    2025, 2026 Falco Girgis
!  \copyright MIT License
!
!  \important Do not copy this file or its routines into other projects. Use the
!             KOS-ports build or add SH4ZAM as a git submodule. See AGENTS.md.
!!

!
! void shz_xmtrx_load_apply_store_4x4(shz_mat4x4_t* out, const shz_mat4x4_t* matrix1, const shz_mat4x4_t* matrix2)
!
! r4: out     : Output matrix to store the result within.
! r5: matrix1 : First input matrix which gets loaded into XMTRX.
! r6: matrix2 : Second input matrix which is applied onto XMTRX.
!
    .section .text._shz_xmtrx_load_apply_store_4x4_sh4, "ax", %progbits
    .globl _shz_xmtrx_load_apply_store_4x4_sh4
    .align 5
_shz_xmtrx_load_apply_store_4x4_sh4:
    mov       r5, r7
    fschg

    ! Load left column 0
    add       #32, r7       ! Point r7 to second cache line of left matrix
    fmov.d    @r5+, xd0     ! Load first cache-line before the prefetch so we don't get a double-fisted on two stalls.
    pref      @r7           ! Prefetch second cache line of left matrix
    fmov.d    @r5+, xd2

    ! Load left column 1
    fmov.d    @r5+, xd4
    mov       r6, r7        ! Point prefetch to right matrix's first cache line
    fmov.d    @r5+, xd6

    ! Load left column 2
    fmov.d    @r5+, xd8
    fmov.d    @r5+, xd10
    pref      @r7           ! Prefetch first cache line of right matrix

    ! Load left column 3
    fmov.d    @r5+, xd12
    fmov.d    @r5+, xd14

    ! Load right colum 1
    fmov.d    @r6+, dr0
    add       #32, r7       ! Advance prefetch buffer to right matrix's second cache line
    fmov.d    @r6+, dr2
    pref      @r7           ! Prefetch second cache-line of right matrix
    fmov.d    @r6+, dr4     ! Start loading column 2 so we don't FTRV too soon after loading FV0
    ftrv      xmtrx, fv0    ! Start calculating dest column 1

    ! Finish loading right column 2
    fmov.d    @r6+, dr6
    mov       r4, r7	    ! Point prefetch to destination matrix
    fmov.d    @r6+, dr8     ! Start loading right matrix column 3
    ftrv      xmtrx, fv4    ! Start calculating dest column 2
    pref      @r7           ! Prefetch dest matrix's first cache line

    ! Finish loading right column 3
    add       #16, r4       ! Advance destination matrix pointer to end of first column
    fmov.d    @r6+, dr10
    add       #32, r7       ! Advance prefetch pointer to dest matrix's second cache line
    fmov.d    dr2, @-r4     ! Store column 1 of destination matrix
    fmov.d    dr0, @-r4
    ftrv      xmtrx, fv8    ! Start calculating dest matrix's column 3
    add       #32, r4       ! Advance destination matrix pointer to end of second column
    pref      @r7           ! Prefetch second cache line of destination matrix

    ! Load right column 4
    fmov.d    @r6+, dr0
    fmov.d    @r6+, dr2
    fmov.d    dr6, @-r4     ! Store column 2 of destination matrix
    fmov.d    dr4, @-r4
    ftrv      xmtrx, fv0    ! Start calculating destination matrix's column 4
    add       #32, r4       ! Advanced destination matrix pointer to end of third column

    fmov.d    dr10, @-r4    ! Store column 3 of destination matrix
    fmov.d    dr8, @-r4
    add       #32, r4       ! Advance destination matrix pointer to end of fourth column

    fmov.d    dr2, @-r4     ! Store column 4 of destination matrix
    fmov.d    dr0, @-r4
    rts
    fschg

!
! void shz_xmtrx_load_apply_store_3x4(shz_mat3x4_t* out, const shz_mat3x4_t* matrix1, const shz_mat3x4_t* matrix2)
!
! r4: out     : Output matrix to store the result within.
! r5: matrix1 : First input matrix which gets loaded into XMTRX.
! r6: matrix2 : Second input matrix which is applied onto XMTRX.
!
    .section .text._shz_xmtrx_load_apply_store_3x4_sh4, "ax", %progbits
    .globl _shz_xmtrx_load_apply_store_3x4_sh4
    .align 5
_shz_xmtrx_load_apply_store_3x4_sh4:
    mov       r5, r7
    frchg                   ! Swap to back bank to load left into XMTRX

    ! Load left column 1
    add       #32, r7
    fmov.s    @r5+, fr0     ! Load first cache-line before the prefetch so we don't get a double-fisted on two stalls.
    pref      @r7           ! Prefetch second cache line of left matrix
    fmov.s    @r5+, fr1
    fmov.s    @r5+, fr2
    fldi0     fr3

    ! Load left column 2
    fmov.s    @r5+, fr4
    fmov.s    @r5+, fr5
    fmov.s    @r5+, fr6
    fldi0     fr7
    mov       r6, r7        ! Point prefetch to right matrix's first cache line

    ! Load left column 3
    fmov.s    @r5+, fr8
    fmov.s    @r5+, fr9
    fmov.s    @r5+, fr10
    fldi0     fr11
    pref      @r7           ! Prefetch first cache line of right matrix

    ! Load left column 4
    fmov.s    @r5+, fr12
    fmov.s    @r5+, fr13
    fmov.s    @r5+, fr14
    fldi1     fr15

    frchg                   ! Swap back to front-bank for the right matrix

    ! Load right colum 1
    fmov.s    @r6+, fr0
    add       #32, r7       ! Advance prefetch buffer to right matrix's second cache line
    fmov.s    @r6+, fr1
    fmov.s    @r6+, fr2
    fldi0     fr3
    pref      @r7           ! Prefetch second cache-line of right matrix
    fmov.s    @r6+, fr4     ! Start loading column 2 so we don't FTRV too soon after loading FV0
    ftrv      xmtrx, fv0    ! Start calculating dest column 1

    ! Finish loading right column 2
    fmov.s    @r6+, fr5
    mov       r4, r7	    ! Point prefetch to destination matrix
    fmov.s    @r6+, fr6
    fldi0     fr7
    fmov.s    @r6+, fr8     ! Start loading right matrix column 3
    fmov.s    @r6+, fr9
    ftrv      xmtrx, fv4    ! Start calculating dest column 2
    pref      @r7           ! Prefetch dest matrix's first cache line

    ! Finish loading right column 3
    add       #12, r4       ! Advance destination matrix pointer to end of first column
    fmov.s    @r6+, fr10
    fldi0     fr11
    add       #32, r7       ! Advance prefetch pointer to dest matrix's second cache line
    fmov.s    fr2, @-r4     ! Store column 1 of destination matrix
    fmov.s    fr1, @-r4
    fmov.s    fr0, @-r4
    ftrv      xmtrx, fv8    ! Start calculating dest matrix's column 3
    add       #24, r4       ! Advance destination matrix pointer to end of second column
    pref      @r7           ! Prefetch second cache line of destination matrix

    ! Load right column 4
    fmov.s    @r6+, fr0
    fmov.s    @r6+, fr1
    fmov.s    @r6+, fr2
    fldi1     fr3
    fmov.s    fr6, @-r4     ! Store column 2 of destination matrix
    fmov.s    fr5, @-r4
    fmov.s    fr4, @-r4
    ftrv      xmtrx, fv0    ! Start calculating destination matrix's column 4
    add       #24, r4       ! Advanced destination matrix pointer to end of third column

    fmov.s    fr10, @-r4    ! Store column 3 of destination matrix
    fmov.s    fr9, @-r4
    fmov.s    fr8, @-r4
    add       #24, r4       ! Advance destination matrix pointer to end of fourth column

    fmov.s    fr2, @-r4     ! Store column 4 of destination matrix
    fmov.s    fr1, @-r4
    rts
    fmov.s    fr0, @-r4

!
! void shz_xmtrx_load_apply_store_3x3(shz_mat3x3_t* out, const shz_mat3x3_t* matrix1, const shz_mat3x3_t* matrix2)
!
! r4: out     : Output matrix to store the result within.
! r5: matrix1 : First input matrix which gets loaded into XMTRX.
! r6: matrix2 : Second input matrix which is applied onto XMTRX.
!
    .section .text._shz_xmtrx_load_apply_store_3x3_sh4, "ax", %progbits
    .globl _shz_xmtrx_load_apply_store_3x3_sh4
    .align 5
_shz_xmtrx_load_apply_store_3x3_sh4:
    mov    r5, r7
    frchg                   ! Swap FP regs to XMTRX back-bank

    ! Load left column 1
    add    #32, r7
    fmov.s @r5+, fr0
    pref   @r7              ! Prefetch second cache line of left matrix
    fmov.s @r5+, fr1
    fmov.s @r5+, fr2
    fldi0  fr3

    ! Load left column 2
    fmov.s    @r5+, fr4
    fmov.s    @r5+, fr5
    fmov.s    @r5+, fr6
    fldi0     fr7
    mov       r6, r7        ! Point prefetch to right matrix's first cache line

    ! Load left column 3
    fmov.s    @r5+, fr8
    fmov.s    @r5+, fr9
    fmov.s    @r5+, fr10
    fldi0     fr11
    pref      @r7           ! Prefetch first cache line of right matrix

    ! Initialize left column 4
    fldi0     fr12          ! Padded to identity
    fldi0     fr13
    fldi0     fr14
    fldi1     fr15

    frchg                   ! Swap back to FP register front-bank

    ! Load right column 1
    fmov.s    @r6+, fr0
    add       #32, r7       ! Advance prefetch buffer to right matrix's second cache line
    fmov.s    @r6+, fr1
    fmov.s    @r6+, fr2
    fldi0     fr3
    pref      @r7           ! Prefetch second cache-line of right matrix
    fmov.s    @r6+, fr4     ! Start loading column 2 so we don't FTRV too soon after loading FV0
    ftrv      xmtrx, fv0    ! Start calculating dest column 1

    ! Finish loading right column 2
    fmov.s    @r6+, fr5
    mov       r4, r7	    ! Point prefetch to destination matrix
    fmov.s    @r6+, fr6
    fldi0     fr7
    fmov.s    @r6+, fr8     ! Start loading right matrix column 3
    fmov.s    @r6+, fr9
    ftrv      xmtrx, fv4    ! Start calculating dest column 2
    pref      @r7           ! Prefetch dest matrix's first cache line

    ! Finish loading right column 3
    add       #12, r4       ! Advance destination matrix pointer to end of first column
    fmov.s    @r6+, fr10
    fldi0     fr11
    add       #32, r7       ! Advance prefetch pointer to dest matrix's second cache line
    fmov.s    fr2, @-r4     ! Store column 1 of destination matrix
    fmov.s    fr1, @-r4
    fmov.s    fr0, @-r4
    ftrv      xmtrx, fv8    ! Start calculating dest matrix's column 3
    add       #24, r4       ! Advance destination matrix pointer to end of second column
    pref      @r7           ! Prefetch second cache line of destination matrix


    fmov.s    fr6, @-r4     ! Store column 2 of destination matrix
    fmov.s    fr5, @-r4
    fmov.s    fr4, @-r4
    add       #24, r4       ! Advanced destination matrix pointer to end of third column

    fmov.s    fr10, @-r4    ! Store column 3 of destination matrix
    fmov.s    fr9, @-r4
    rts
    fmov.s    fr8, @-r4

!
! void shz_xmtrx_transform_points3_sh4(shz_vec3_t* dst, const shz_vec3_t* src, size_t count)
!
! r4: dst     : Output points, which may be the input points.
! r5: src     : Input points.
! r6: count   : Number of points.
!
! Each pass loads three points, transforming them in FV0, FV4 and FV8, and then stores all three. The line prefetched at
! the top of the pass has all of the loading to arrive in, before the first store.
!
! A pass takes 36 bytes and prefetches one line, so one line in nine is left to miss. With the prefetch two lines ahead,
! that is always on the pass's last load, once its prefetch has had time to finish.
!
! The first loop also allocates one line of dst per pass with MOVCA.L, as it would otherwise be read from memory only to be
! overwritten. MOVCA.L leaves the rest of the line undefined, so it is only used on lines that will be stored to completely:
! never the first or last line if dst only covers part of it, and never in place, where the line still holds input.
!
    .section .text._shz_xmtrx_transform_points3_sh4, "ax", %progbits
    .globl _shz_xmtrx_transform_points3_sh4
    .align 5
    .skip 6                 ! Offset the entry so the setup ends where a cache line does, and the loop starts the next
_shz_xmtrx_transform_points3_sh4:
    pref      @r5           ! Prefetch first cache line of src
    mov       r5, r1
    add       #-5, r6       ! Count 5 points short, so r6 is negative once fewer than 5 remain
    mov       r4, r2
    cmp/eq    r4, r5
    add       #64, r1       ! r1 prefetches src, two cache lines ahead
    fldi1     fr3           ! Set W of point 0
    add       #-12, r4      ! r4 stores points 0 and 2, and starts each pass one point behind
    bt/s      2f            ! Skip the MOVCA.L loop in place
    add       #24, r2       ! r2 stores point 1, and starts each pass at its end
    cmp/pz    r6
    bf/s      2f            ! Skip the MOVCA.L loop if there are fewer than 5 points
    mov       #-32, r3      ! r3 rounds down to a cache line
    .align 5                ! Start the loop on a cache line (the .skip above leaves nothing to pad here)
1:
    ! Load three points, transforming each while loading the next
    pref      @r1           ! Prefetch src
    add       #36, r1       ! Advance src prefetch by three points
    fmov.s    @r5+, fr0
    add       #24, r4       ! Advance r4 to the end of point 0
    fmov.s    @r5+, fr1
    mov       r4, r7
    fmov.s    @r5+, fr2
    add       #19, r7       ! The pass's first output, 12 bytes behind r4, plus 31
    fldi1     fr7
    and       r3, r7        ! r7 is the first line to start in this pass, which ends within 5 points of the pass's start
    fmov.s    @r5+, fr4
    add       #-3, r6
    fmov.s    @r5+, fr5
    ftrv      xmtrx, fv0
    fmov.s    @r5+, fr6
    cmp/pz    r6            ! T is set if at least 5 more points remain
    fldi1     fr11
    fmov.s    @r5+, fr8
    fmov.s    @r5+, fr9
    ftrv      xmtrx, fv4
    fmov.s    @r5+, fr10

    ! Allocate the line of dst, then store the three points, each from Z down to X
    movca.l   r0, @r7       ! This pass overwrites whatever r0 holds
    fmov.s    fr2, @-r4
    fmov.s    fr1, @-r4
    fmov.s    fr0, @-r4
    ftrv      xmtrx, fv8
    fldi1     fr3           ! Set W of the next pass's point 0
    add       #36, r4       ! Advance r4 to the end of point 2
    fmov.s    fr6, @-r2
    fmov.s    fr5, @-r2
    fmov.s    fr4, @-r2
    fmov.s    fr10, @-r4
    add       #48, r2       ! Advance r2 to the end of the next pass's point 1
    fmov.s    fr9, @-r4
    bt/s      1b
    fmov.s    fr8, @-r4
2:
    add       #2, r6        ! Count 3 points short from here on
    cmp/pz    r6
    bf        4f            ! Skip to the remaining points if there are fewer than 3
    .align 2
3:
    ! The same loop without MOVCA.L
    pref      @r1           ! Prefetch src
    add       #36, r1       ! Advance src prefetch by three points
    fmov.s    @r5+, fr0
    add       #24, r4       ! Advance r4 to the end of point 0
    fmov.s    @r5+, fr1
    add       #-3, r6
    fmov.s    @r5+, fr2
    cmp/pz    r6            ! T is set if at least 3 more points remain
    fldi1     fr7
    fmov.s    @r5+, fr4
    fmov.s    @r5+, fr5
    ftrv      xmtrx, fv0
    fmov.s    @r5+, fr6
    fldi1     fr11
    fmov.s    @r5+, fr8
    fmov.s    @r5+, fr9
    ftrv      xmtrx, fv4
    fmov.s    @r5+, fr10

    ! Store the three points, each from Z down to X
    fmov.s    fr2, @-r4
    fmov.s    fr1, @-r4
    fmov.s    fr0, @-r4
    ftrv      xmtrx, fv8
    fldi1     fr3           ! Set W of the next pass's point 0
    add       #36, r4       ! Advance r4 to the end of point 2
    fmov.s    fr6, @-r2
    fmov.s    fr5, @-r2
    fmov.s    fr4, @-r2
    fmov.s    fr10, @-r4
    add       #48, r2       ! Advance r2 to the end of the next pass's point 1
    fmov.s    fr9, @-r4
    bt/s      3b
    fmov.s    fr8, @-r4
4:
    add       #3, r6
    tst       r6, r6
    bt        6f            ! Exit if no points remain
5:
    ! Transform the last one or two points, one at a time
    fmov.s    @r5+, fr0
    fmov.s    @r5+, fr1
    fmov.s    @r5+, fr2
    dt        r6
    add       #24, r4       ! Advance r4 to the end of the point
    ftrv      xmtrx, fv0
    fmov.s    fr2, @-r4
    fmov.s    fr1, @-r4
    fldi1     fr3
    bf/s      5b
    fmov.s    fr0, @-r4
6:
    rts
    nop
