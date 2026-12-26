! Shinobi syIntChkIsr: the exception exit used by the interrupt checker. It saves the banked
! registers, reports through syIntChkDump, then unwinds the frame the master handler pushed.
        .text
        .global _syIntBrkRteRte

_syIntBrkRteRte:
        mov.l   .Lbl_rb,r0
        stc     sr,r1
        or      r0,r1
        ldc     r1,sr
        mov.l   .Lint_stack,r0
        mov.l   @r0,r0
        tst     r0,r0
        bt/s    .Lcounted
        clrt
        mov.l   .Lnest,r0
        mov.l   @r0,r1
        add     #-1,r1
        mov.l   r1,@r0
        tst     r1,r1
.Lcounted:
        mov     #4,r0
        shll16  r0
        lds     r0,fpscr
        xor     r0,r0
        lds     r0,fpul
        frchg
        stc.l   r7_bank,@-r15
        stc.l   r6_bank,@-r15
        stc.l   r5_bank,@-r15
        stc.l   r4_bank,@-r15
        stc.l   r3_bank,@-r15
        stc.l   r2_bank,@-r15
        stc.l   r1_bank,@-r15
        stc.l   r0_bank,@-r15
        stc.l   sgr,@-r15
        stc.l   dbr,@-r15
        mov     r15,r5
        stc.l   sr,@-r15
        mov.l   .Lchk_dump,r0
        jsr     @r0
        nop
        ! T comes back with SR; the SGR word lands in r4 and is dropped.
        ldc.l   @r15+,sr
        ldc.l   @r15+,dbr
        mov.l   @r15+,r4
        ldc.l   @r15+,r0_bank
        ldc.l   @r15+,r1_bank
        ldc.l   @r15+,r2_bank
        ldc.l   @r15+,r3_bank
        ldc.l   @r15+,r4_bank
        ldc.l   @r15+,r5_bank
        ldc.l   @r15+,r6_bank
        ldc.l   @r15+,r7_bank
        fmov    @r15+,fr0
        fmov    @r15+,fr1
        fmov    @r15+,fr2
        fmov    @r15+,fr3
        fmov    @r15+,fr4
        fmov    @r15+,fr5
        fmov    @r15+,fr6
        fmov    @r15+,fr7
        fmov    @r15+,fr8
        fmov    @r15+,fr9
        fmov    @r15+,fr10
        fmov    @r15+,fr11
        fmov    @r15+,fr12
        fmov    @r15+,fr13
        fmov    @r15+,fr14
        fmov    @r15+,fr15
        frchg
        fmov    @r15+,fr0
        fmov    @r15+,fr1
        fmov    @r15+,fr2
        fmov    @r15+,fr3
        fmov    @r15+,fr4
        fmov    @r15+,fr5
        fmov    @r15+,fr6
        fmov    @r15+,fr7
        fmov    @r15+,fr8
        fmov    @r15+,fr9
        fmov    @r15+,fr10
        fmov    @r15+,fr11
        fmov    @r15+,fr12
        fmov    @r15+,fr13
        fmov    @r15+,fr14
        fmov    @r15+,fr15
        lds.l   @r15+,fpscr
        lds.l   @r15+,fpul
        mov.l   @r15+,r4
        mov.l   @r15+,r0
        mov.l   @r15+,r1
        mov.l   @r15+,r2
        mov.l   @r15+,r3
        mov.l   @r15+,r4
        mov.l   @r15+,r5
        mov.l   @r15+,r6
        mov.l   @r15+,r7
        mov.l   @r15+,r8
        mov.l   @r15+,r9
        mov.l   @r15+,r10
        mov.l   @r15+,r11
        mov.l   @r15+,r12
        mov.l   @r15+,r13
        mov.l   @r15+,r14
        lds.l   @r15+,macl
        lds.l   @r15+,mach
        ldc.l   @r15+,vbr
        ldc.l   @r15+,gbr
        lds.l   @r15+,pr
        ldc.l   @r15+,spc
        ldc.l   @r15+,ssr
        bf      .Lsame_stack
        mov.l   .Llast_stack,r15
        mov.l   @r15,r15
.Lsame_stack:
        mov.l   r0,@-r15
        mov     #-84,r0
        shll16  r0
        shll8   r0
        or      #16,r0
        jmp     @r0
        mov.l   @r15+,r0
        .p2align 2,0
.Lbl_rb:      .long  0x30000000
.Lnest:       .long  _syIntNestCount
.Llast_stack: .long  _syIntLastStack
.Lint_stack:  .long  _syIntIntStack
.Lchk_dump:   .long  _syIntChkDump
