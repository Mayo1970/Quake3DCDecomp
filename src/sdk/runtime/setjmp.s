! sh4nlfzn setjmp (hand-written): setjmp: saves r8-r15, PR, the system registers and the FPU
! registers into the buffer.
        .text
        .global _setjmp

_setjmp:
        mov.l   r15,@r4
        mov.l   r14,@(4,r4)
        sts     pr,r14
        mov.l   r14,@(8,r4)
        mov.l   @(4,r4),r14
        mov.l   r13,@(12,r4)
        mov.l   r12,@(16,r4)
        mov.l   r11,@(20,r4)
        mov.l   r10,@(24,r4)
        mov.l   r9,@(28,r4)
        mov.l   r8,@(32,r4)
        mov.l   r7,@(36,r4)
        mov.l   r6,@(40,r4)
        mov.l   r5,@(44,r4)
        mov.l   r4,@(48,r4)
        add     #48,r4
        mov.l   r3,@(4,r4)
        mov.l   r2,@(8,r4)
        mov.l   r1,@(12,r4)
        mov.l   r0,@(16,r4)
        sts     mach,r0
        mov.l   r0,@(20,r4)
        sts     macl,r0
        mov.l   r0,@(24,r4)
        stc     gbr,r0
        mov.l   r0,@(28,r4)
        add     #92,r4
        sts     fpscr,r0
        mov.l   r0,@(8,r4)
        sts     fpul,r0
        mov.l   r0,@(4,r4)
        fmov    fr15,@r4
        fmov    fr14,@-r4
        fmov    fr13,@-r4
        fmov    fr12,@-r4
        fmov    fr11,@-r4
        fmov    fr10,@-r4
        fmov    fr9,@-r4
        fmov    fr8,@-r4
        fmov    fr7,@-r4
        fmov    fr6,@-r4
        fmov    fr5,@-r4
        fmov    fr4,@-r4
        fmov    fr3,@-r4
        fmov    fr2,@-r4
        fmov    fr1,@-r4
        fmov    fr0,@-r4
        add     #-32,r4
        mov.l   @r4,r4
        rts
        mov     #0,r0
