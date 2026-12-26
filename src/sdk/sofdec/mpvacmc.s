! CRI MPV: clamped output of an intra macroblock (hand-written; SA2 keeps mpvacmc.src).
        .text
        .global _MPVACMC_OutputIntra6blk

! r4 samples, r5 store queue, r6 output list, r7 clamp table. Writes six blocks of 8 by 8 pixels twice:
! to the place in the output list, then from there to the store queue.
_MPVACMC_OutputIntra6blk:
        mov.l   r14,@-r15
        mov     r7,r0
        mov.l   r13,@-r15
        mov     #6,r7
        mov.l   r12,@-r15
        fschg
        mov.l   r11,@-r15
        mov     #31,r11
        mov.l   r10,@-r15
        mov.l   @r6+,r10
.Lblock:
        mov.l   @r6+,r12
        cmp/eq  r7,r10
        mov.l   @r6+,r13
        bf      .Lcopy
        ! From this block on, 16 is taken off the luma: the clamp table pointer moves instead of each sample.
        add     #-16,r0
.Lcopy:
        mov     r12,r14
        mov     #8,r3
.Lrow:
        ! One row of eight pixels. MOVCA.L takes a cache line without a read when the row starts one.
        mov.w   @r4+,r1
        tst     r11,r12
        mov.w   @r4+,r2
        bf      .Lpixels
        movca.l r0,@r12
.Lpixels:
        mov.b   @(r0,r1),r1
        mov.b   @(r0,r2),r2
        mov.b   r1,@r12
        add     #1,r12
        mov.b   r2,@r12
        add     #1,r12
        mov.w   @r4+,r1
        dt      r3
        mov.w   @r4+,r2
        mov.b   @(r0,r1),r1
        mov.b   @(r0,r2),r2
        mov.b   r1,@r12
        add     #1,r12
        mov.b   r2,@r12
        add     #1,r12
        mov.w   @r4+,r1
        mov.w   @r4+,r2
        mov.b   @(r0,r1),r1
        mov.b   @(r0,r2),r2
        mov.b   r1,@r12
        add     #1,r12
        mov.b   r2,@r12
        add     #1,r12
        mov.w   @r4+,r1
        mov.w   @r4+,r2
        mov.b   @(r0,r1),r1
        mov.b   @(r0,r2),r2
        mov.b   r1,@r12
        add     #1,r12
        mov.b   r2,@r12
        add     #-7,r12
        bf/s    .Lrow
        add     r13,r12
        ! Copy the block to the queue. PREF sends each full queue of 32 bytes.
        fmov    @r14,dr0
        add     r13,r14
        fmov    @r14,dr2
        add     r13,r14
        fmov    @r14,dr4
        add     r13,r14
        fmov    @r14,dr6
        add     r13,r14
        fmov    dr0,@r5
        add     #8,r5
        fmov    dr2,@r5
        add     #8,r5
        fmov    dr4,@r5
        add     #8,r5
        fmov    dr6,@r5
        pref    @r5
        add     #8,r5
        fmov    @r14,dr0
        add     r13,r14
        fmov    @r14,dr2
        add     r13,r14
        fmov    @r14,dr4
        add     r13,r14
        fmov    @r14,dr6
        add     r13,r14
        fmov    dr0,@r5
        add     #8,r5
        fmov    dr2,@r5
        add     #8,r5
        fmov    dr4,@r5
        add     #8,r5
        fmov    dr6,@r5
        dt      r7
        pref    @r5
        bf/s    .Lblock
        add     #8,r5
        mov.l   @r15+,r10
        mov.l   @r15+,r11
        mov.l   @r15+,r12
        fschg
        mov.l   @r15+,r13
        rts
        mov.l   @r15+,r14
