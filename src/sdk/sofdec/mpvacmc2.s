! CRI MPV: output of a macroblock with one prediction (hand-written; SA2 keeps mpvacmc2.src).
        .text
        .global _MPVACMC_OneMakeMbTaSub

! r4 store queue, r5 macroblock (clamp table, residuals, prediction), r6 pattern of the coded blocks.
! A block without residuals goes to the queue as it is; the others get prediction + residual, clamped.
_MPVACMC_OneMakeMbTaSub:
        mov.l   @(0,r5),r0
        mov     r6,r7
        mov.l   @(4,r5),r6
        mov.l   @(8,r5),r5
        mov.l   r14,@-r15
        fschg
        mov.l   r13,@-r15
        mov     #64,r14
        mov.l   r12,@-r15
        shll    r14
        mov.l   r11,@-r15
        mov     #6,r12
        mov.l   r10,@-r15
.Lblock:
        ! The next pattern bit; a block that is not coded has no residuals to go past, except in the pointer.
        shll    r7
        bt      .Lcoded
        add     r14,r6
.Lcoded:
        bf      .Lsend
        ! Add a row of residuals to the prediction, in place.
        mov     r5,r3
        mov.b   @r5+,r1
        mov     #8,r13
        mov.w   @r6+,r2
        extu.b  r1,r1
.Lrow:
        mov.b   @r5+,r10
        add     r2,r1
        mov.w   @r6+,r11
        mov.b   @(r0,r1),r1
        extu.b  r10,r10
        mov.b   @r5+,r2
        add     r11,r10
        mov.b   @(r0,r10),r10
        mov.b   r1,@r3
        add     #1,r3
        mov.b   r10,@r3
        add     #1,r3
        mov.w   @r6+,r1
        mov.b   @r5+,r11
        extu.b  r2,r2
        mov.w   @r6+,r10
        add     r1,r2
        mov.b   @(r0,r2),r2
        extu.b  r11,r11
        mov.b   @r5+,r1
        add     r10,r11
        mov.b   @(r0,r11),r11
        mov.b   r2,@r3
        add     #1,r3
        mov.b   r11,@r3
        add     #1,r3
        mov.w   @r6+,r2
        mov.b   @r5+,r10
        extu.b  r1,r1
        mov.w   @r6+,r11
        add     r2,r1
        mov.b   @(r0,r1),r1
        extu.b  r10,r10
        mov.b   @r5+,r2
        add     r11,r10
        mov.b   @(r0,r10),r10
        mov.b   r1,@r3
        add     #1,r3
        mov.b   r10,@r3
        add     #1,r3
        mov.w   @r6+,r1
        mov.b   @r5+,r11
        extu.b  r2,r2
        mov.w   @r6+,r10
        add     r1,r2
        mov.b   @(r0,r2),r2
        extu.b  r11,r11
        mov.b   @r5+,r1
        add     r10,r11
        mov.b   @(r0,r11),r11
        dt      r13
        mov.b   r2,@r3
        add     #1,r3
        mov.b   r11,@r3
        add     #1,r3
        mov.w   @r6+,r2
        bf/s    .Lrow
        extu.b  r1,r1
        add     #-65,r5
        add     #-2,r6
.Lsend:
        ! Send the 64 pixels to the store queue.
        fmov    @r5+,dr0
        fmov    @r5+,dr2
        fmov    @r5+,dr4
        fmov    @r5+,dr6
        fmov    dr0,@r4
        add     #8,r4
        fmov    dr2,@r4
        add     #8,r4
        fmov    dr4,@r4
        add     #8,r4
        fmov    dr6,@r4
        pref    @r4
        add     #8,r4
        fmov    @r5+,dr0
        fmov    @r5+,dr2
        fmov    @r5+,dr4
        fmov    @r5+,dr6
        fmov    dr0,@r4
        add     #8,r4
        fmov    dr2,@r4
        add     #8,r4
        fmov    dr4,@r4
        add     #8,r4
        fmov    dr6,@r4
        dt      r12
        pref    @r4
        bf/s    .Lblock
        add     #8,r4
        mov.l   @r15+,r10
        mov.l   @r15+,r11
        fschg
        mov.l   @r15+,r12
        mov.l   @r15+,r13
        rts
        mov.l   @r15+,r14
