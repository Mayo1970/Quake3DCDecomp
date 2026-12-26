! Shinobi fibers: the context switch (hand-written; SA2 keeps sg_syf2.src). A frame holds, from the top: FPUL,
! FPSCR, PR, MACL, MACH, GBR, SPC, SSR, R14 twice, R13-R0, the second bank, both FPU banks and a flag.
        .text
        .global _syFbrCreateFiberMain
        .global _syFbrSwitchToFiber
        .global _syFbrSwitchToFiberNoFPU
        .global _syFbrDelayedSwitchToFiber
        .global _syFbrDelayedSwitchToFiberNoFPU

! r4 stack, r5 size, r6 entry, r7 argument. Builds the first frame and returns its address.
_syFbrCreateFiberMain:
        mov     r4,r0
        add     r5,r0
        mov.l   .Lk1,r1
        xor     r2,r2
        xor     r3,r3
.Lclear:
        ! 64 words: the registers.
        mov.l   r2,@-r0
        add     #1,r3
        cmp/eq  r1,r3
        bf      .Lclear
        ! The flag: the FPU registers are in the frame.
        mov.l   .Lk2,r1
        mov.l   r1,@-r0
        mov.l   r0,@-r15
        mov     r4,r2
        add     r5,r2
        mov     r2,r0
        ! SPC = the entry.
        mov.l   .Lk3,r1
        sub     r1,r0
        mov.l   r6,@r0
        mov     r2,r0
        ! R4 = the argument.
        mov.l   .Lk4,r1
        sub     r1,r0
        mov.l   r7,@r0
        mov     r2,r0
        ! SSR = the current SR.
        mov.l   .Lk5,r1
        sub     r1,r0
        stc     sr,r1
        mov.l   r1,@r0
        mov     r2,r0
        ! FPSCR = the current FPSCR.
        mov.l   .Lk6,r1
        sub     r1,r0
        sts     fpscr,r1
        mov.l   r1,@r0
        mov.l   @r15+,r0
        rts
        nop
        .align  2,0
.Lk1:   .long   64
.Lk2:   .long   0
.Lk3:   .long   28
.Lk4:   .long   80
.Lk5:   .long   32
.Lk6:   .long   8

! r4: the next fiber. The frame looks like an interrupt, so that RTE resumes it.
_syFbrSwitchToFiber:
        mov.l   r0,@-r15
        mov.l   r1,@-r15
        stc.l   sr,@-r15
        stc     sr,r0
        mov.l   .Lk7,r1
        mov.l   r0,@r1
        ! Block the interrupts until RTE loads SSR.
        mov.l   .Lk8,r1
        or      r1,r0
        ldc     r0,sr
        mov.l   @r15+,r0
        ldc     r0,ssr
        sts     pr,r0
        ldc     r0,spc
        mov.l   .Lk9,r0
        mov.l   r4,@r0
        mov.l   .Lk10,r0
        mov.l   .Lk11,r1
        mov.l   r1,@r0
        mov.l   @r15+,r1
        mov.l   .Lk38,r0
        jmp     @r0
        nop
.Lk7:   .long   .Lsr
.Lk8:   .long   240
.Lk9:   .long   .Lnext
.Lk10:  .long   .Lno_fpu
.Lk11:  .long   0

! r4: the next fiber. As above, but the FPU registers of this fiber are not saved. Invented name.
_syFbrSwitchToFiberNoFPU:
        mov.l   r0,@-r15
        mov.l   r1,@-r15
        stc.l   sr,@-r15
        stc     sr,r0
        mov.l   .Lk12,r1
        mov.l   r0,@r1
        mov.l   .Lk13,r1
        or      r1,r0
        ldc     r0,sr
        mov.l   @r15+,r0
        ldc     r0,ssr
        sts     pr,r0
        ldc     r0,spc
        mov.l   .Lk14,r0
        mov.l   r4,@r0
        mov.l   .Lk15,r0
        mov.l   .Lk16,r1
        mov.l   r1,@r0
        mov.l   @r15+,r1
        mov.l   .Lk38,r0
        jmp     @r0
        nop
.Lk12:  .long   .Lsr
.Lk13:  .long   240
.Lk14:  .long   .Lnext
.Lk15:  .long   .Lno_fpu
.Lk16:  .long   1
.Lresume:
        ! The interrupt returns here instead of its own address: put the saved SSR and SPC back, then switch.
        mov.l   r0,@-r15
        mov.l   .Lssr,r0
        ldc     r0,ssr
        mov.l   .Lspc,r0
        ldc     r0,spc
        mov.l   .Lk38,r0
        jmp     @r0
        nop
.Lswitch:
        ! R0 is on the stack. Save everything, change the stack, restore everything.
        mov.l   @r15+,r0
        sts.l   fpul,@-r15
        sts.l   fpscr,@-r15
        sts.l   pr,@-r15
        sts.l   macl,@-r15
        sts.l   mach,@-r15
        stc.l   gbr,@-r15
        stc.l   spc,@-r15
        stc.l   ssr,@-r15
        mov.l   r14,@-r15
        mov.l   r14,@-r15
        mov.l   r13,@-r15
        mov.l   r12,@-r15
        mov.l   r11,@-r15
        mov.l   r10,@-r15
        mov.l   r9,@-r15
        mov.l   r8,@-r15
        mov.l   r7,@-r15
        mov.l   r6,@-r15
        mov.l   r5,@-r15
        mov.l   r4,@-r15
        mov.l   r3,@-r15
        mov.l   r2,@-r15
        mov.l   r1,@-r15
        mov.l   r0,@-r15
        stc.l   r7_bank,@-r15
        stc.l   r6_bank,@-r15
        stc.l   r5_bank,@-r15
        stc.l   r4_bank,@-r15
        stc.l   r3_bank,@-r15
        stc.l   r2_bank,@-r15
        stc.l   r1_bank,@-r15
        stc.l   r0_bank,@-r15
        ! Save the FPU banks unless the caller asked for no FPU.
        mov.l   .Lk17,r0
        mov.l   @r0,r0
        cmp/eq  #0,r0
        bf      .Lsaved
        sts     fpscr,r0
        mov.l   .Lk18,r1
        and     r1,r0
        lds     r0,fpscr
        fmov.s  fr15,@-r15
        fmov.s  fr14,@-r15
        fmov.s  fr13,@-r15
        fmov.s  fr12,@-r15
        fmov.s  fr11,@-r15
        fmov.s  fr10,@-r15
        fmov.s  fr9,@-r15
        fmov.s  fr8,@-r15
        fmov.s  fr7,@-r15
        fmov.s  fr6,@-r15
        fmov.s  fr5,@-r15
        fmov.s  fr4,@-r15
        fmov.s  fr3,@-r15
        fmov.s  fr2,@-r15
        fmov.s  fr1,@-r15
        fmov.s  fr0,@-r15
        mov.l   .Lk19,r1
        or      r1,r0
        lds     r0,fpscr
        fmov.s  fr15,@-r15
        fmov.s  fr14,@-r15
        fmov.s  fr13,@-r15
        fmov.s  fr12,@-r15
        fmov.s  fr11,@-r15
        fmov.s  fr10,@-r15
        fmov.s  fr9,@-r15
        fmov.s  fr8,@-r15
        fmov.s  fr7,@-r15
        fmov.s  fr6,@-r15
        fmov.s  fr5,@-r15
        fmov.s  fr4,@-r15
        fmov.s  fr3,@-r15
        fmov.s  fr2,@-r15
        fmov.s  fr1,@-r15
        fmov.s  fr0,@-r15
.Lsaved:
        ! Keep the flag in the frame, and the stack pointer in the current fiber (-1: no fiber yet).
        mov.l   .Lno_fpu,r0
        mov.l   r0,@-r15
        mov.l   .Lk20,r0
        mov.l   @r0,r1
        mov.l   .Lk21,r2
        cmp/eq  r1,r2
        bt      .Lload
        mov     r1,r4
        mov     r15,r5
        mov.l   .Lk22,r0
        jsr     @r0
        nop
.Lload:
        ! Take the next fiber and its stack.
        mov.l   .Lk23,r0
        mov.l   @r0,r4
        mov.l   .Lk20,r0
        mov.l   r4,@r0
        mov.l   .Lk24,r0
        jsr     @r0
        nop
        mov     r0,r15
        mov.l   @r15+,r0
        mov.l   .Lk25,r1
        cmp/eq  r0,r1
        bf      .Lrestore
        sts     fpscr,r0
        mov.l   .Lk26,r1
        and     r1,r0
        mov.l   .Lk19,r1
        or      r1,r0
        lds     r0,fpscr
        fmov.s  @r15+,fr0
        fmov.s  @r15+,fr1
        fmov.s  @r15+,fr2
        fmov.s  @r15+,fr3
        fmov.s  @r15+,fr4
        fmov.s  @r15+,fr5
        fmov.s  @r15+,fr6
        fmov.s  @r15+,fr7
        fmov.s  @r15+,fr8
        fmov.s  @r15+,fr9
        fmov.s  @r15+,fr10
        fmov.s  @r15+,fr11
        fmov.s  @r15+,fr12
        fmov.s  @r15+,fr13
        fmov.s  @r15+,fr14
        fmov.s  @r15+,fr15
        mov.l   .Lk27,r1
        and     r1,r0
        lds     r0,fpscr
        fmov.s  @r15+,fr0
        fmov.s  @r15+,fr1
        fmov.s  @r15+,fr2
        fmov.s  @r15+,fr3
        fmov.s  @r15+,fr4
        fmov.s  @r15+,fr5
        fmov.s  @r15+,fr6
        fmov.s  @r15+,fr7
        fmov.s  @r15+,fr8
        fmov.s  @r15+,fr9
        fmov.s  @r15+,fr10
        fmov.s  @r15+,fr11
        fmov.s  @r15+,fr12
        fmov.s  @r15+,fr13
        fmov.s  @r15+,fr14
        fmov.s  @r15+,fr15
.Lrestore:
        ldc.l   @r15+,r0_bank
        ldc.l   @r15+,r1_bank
        ldc.l   @r15+,r2_bank
        ldc.l   @r15+,r3_bank
        ldc.l   @r15+,r4_bank
        ldc.l   @r15+,r5_bank
        ldc.l   @r15+,r6_bank
        ldc.l   @r15+,r7_bank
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
        mov.l   @r15+,r14
        ldc.l   @r15+,ssr
        ldc.l   @r15+,spc
        ldc.l   @r15+,gbr
        lds.l   @r15+,mach
        lds.l   @r15+,macl
        lds.l   @r15+,pr
        lds.l   @r15+,fpscr
        lds.l   @r15+,fpul
        rte
        nop
        .align  2,0
.Lk17:  .long   .Lno_fpu
.Lk18:  .long   0xffcfffff
.Lk19:  .long   0x200000
.Lk20:  .long   _sygFbrCurrent
.Lk21:  .long   0xffffffff
.Lk22:  .long   _syFbrSetSp
.Lk23:  .long   .Lnext
.Lk24:  .long   _syFbrGetSp
.Lk25:  .long   0
.Lk26:  .long   0xffefffff
.Lk27:  .long   0xffdfffff

! r4: the next fiber. For an interrupt handler: the switch comes after the return from the interrupt.
_syFbrDelayedSwitchToFiber:
        mov.l   r0,@-r15
        mov.l   r1,@-r15
        mov.l   .Lk28,r0
        mov.l   .Lk29,r1
        mov.l   r1,@r0
        mov.l   .Lk39,r0
        jmp     @r0
        nop
.Lk28:  .long   .Lno_fpu
.Lk29:  .long   0

! r4: the next fiber. As above, without the FPU registers. Invented name.
_syFbrDelayedSwitchToFiberNoFPU:
        mov.l   r0,@-r15
        mov.l   r1,@-r15
        mov.l   .Lk30,r0
        mov.l   .Lk31,r1
        mov.l   r1,@r0
.Ldelay:
        mov.l   r2,@-r15
        mov.l   r3,@-r15
        mov.l   .Lk32,r3
        mov.l   r4,@r3
        ! The saved SPC and SSR are the two words below the top of the interrupt stack.
        mov.l   .Lk33,r0
        mov.l   @r0,r0
        add     #-8,r0
        mov     r0,r1
        add     #4,r0
        mov.l   @r1,r2
        mov.l   .Lk37,r3
        cmp/eq  r2,r3
        bt      .Ldone
        ! Keep both, block the interrupts in the saved SSR, and send the return to .Lresume. Once is enough.
        mov.l   @r0,r2
        mov.l   .Lk34,r3
        mov.l   r2,@r3
        mov.l   .Lk35,r3
        or      r3,r2
        mov.l   r2,@r0
        mov.l   @r1,r2
        mov.l   .Lk36,r3
        mov.l   r2,@r3
        mov.l   .Lk37,r3
        mov.l   r3,@r1
.Ldone:
        mov.l   @r15+,r3
        mov.l   @r15+,r2
        mov.l   @r15+,r1
        mov.l   @r15+,r0
        rts
        nop
        .align  2,0
.Lk30:  .long   .Lno_fpu
.Lk31:  .long   1
.Lk32:  .long   .Lnext
.Lk33:  .long   _sygFbrISRstack
.Lk34:  .long   .Lssr
.Lk35:  .long   0x10000000
.Lk36:  .long   .Lspc
        ! Variables between the code: the SR of the last switch, the next fiber, the flag for no FPU, SSR and SPC.
.Lsr:   .long   0
.Lnext: .long   0
.Lno_fpu:.long   0
.Lssr:  .long   0
.Lspc:  .long   0
.Lk37:  .long   .Lresume
.Lk38:  .long   .Lswitch
.Lk39:  .long   .Ldelay
