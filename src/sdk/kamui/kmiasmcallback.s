! Kamui2 kmiasmcallback: call r4(r5, r6) on Kamui's own stack, saving the FPU and MAC state.
! The two stack words are named by address until their owner is known.
        .text
        .global _kmiExCallBackFunc

_kmiExCallBackFunc:
        mov.l   .Lsaved_sp,r0
        mov.l   r15,@r0
        mov.l   .Lstack_top,r15
        sts     fpscr,r0
        mov.l   r0,@-r15
        mov     #24,r1
        shll16  r1
        not     r1,r1
        and     r1,r0
        lds     r0,fpscr
        fmov    fr0,@-r15
        fmov    fr1,@-r15
        fmov    fr2,@-r15
        fmov    fr3,@-r15
        fmov    fr4,@-r15
        fmov    fr5,@-r15
        fmov    fr6,@-r15
        fmov    fr7,@-r15
        fmov    fr8,@-r15
        fmov    fr9,@-r15
        fmov    fr10,@-r15
        fmov    fr11,@-r15
        fmov    fr12,@-r15
        fmov    fr13,@-r15
        fmov    fr14,@-r15
        fmov    fr15,@-r15
        sts.l   macl,@-r15
        sts.l   mach,@-r15
        sts.l   pr,@-r15
        mov     r4,r3
        mov     r5,r4
        jsr     @r3
        mov     r6,r5
        lds.l   @r15+,pr
        lds.l   @r15+,mach
        lds.l   @r15+,macl
        fmov    @r15+,fr15
        fmov    @r15+,fr14
        fmov    @r15+,fr13
        fmov    @r15+,fr12
        fmov    @r15+,fr11
        fmov    @r15+,fr10
        fmov    @r15+,fr9
        fmov    @r15+,fr8
        fmov    @r15+,fr7
        fmov    @r15+,fr6
        fmov    @r15+,fr5
        fmov    @r15+,fr4
        fmov    @r15+,fr3
        fmov    @r15+,fr2
        fmov    @r15+,fr1
        fmov    @r15+,fr0
        mov.l   @r15+,r0
        lds     r0,fpscr
        mov.l   .Lsaved_sp,r0
        mov.l   @r0,r15
        rts
        nop
        .p2align 2,0
.Lsaved_sp:  .long  _kmyCallbackSavedSP
.Lstack_top: .long  _kmyCallbackStackTop
