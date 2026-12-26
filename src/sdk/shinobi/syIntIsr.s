! Shinobi syIntIsr: the exception and interrupt entry stubs that sit at VBR, and the master
! handlers that save the full context and call the handler registered for the event code.
        .text
        .global _syIntExpISRTop
        .global _syIntExpISRBottom
        .global _syIntExpMastISR
        .global _syIntISRTop
        .global _syIntISRBottom
        .global _syIntMastISR
        .global _syIntISRRTE
        .global _syIntISRRTE_Bottom
        .global _syIntMasterISR
        .global _syIntMasterISR_2
        .global _syIntLastStack
        .global _syIntIntStack
        .global _syIntEvent
        .global _syIntNestCount

_syIntExpISRTop:
        nop
        nop
        nop
        nop
        nop
        mov.l   r1,@-r15
        mov     r0,r1
        mova    .Lexp_r0,r0
        mov.l   r1,@r0
        mov     #-1,r1
        shll16  r1
        shll8   r1
        add     #36,r1
        mov.l   @r1,r1
        mov.l   .Lexp_event,r0
        mov.l   r1,@r0
        mov.l   _syIntExpMastISR,r1
        mov.l   .Lexp_r0,r0
        jmp     @r1
        nop
.Lexp_event: .long  _syIntEvent
.Lexp_r0:    .long  0
        .long   0xac004000
_syIntExpMastISR:
        .long   _syIntMasterISR

_syIntExpISRBottom:
_syIntISRTop:
        nop
        nop
        nop
        nop
        bra     .Lint_latch
        nop
        sts.l   pr,@-r15
        mov.l   r0,@-r15
        mov.l   r4,@-r15
        mov.l   r5,@-r15
        mov.l   .Lint_code,r4
        mov.l   .Lint_hook,r0
        mov.l   .Lint_arg,r5
        jsr     @r0
        nop
        mov.l   @r15+,r5
        mov.l   @r15+,r4
        mov.l   @r15+,r0
        lds.l   @r15+,pr
.Lint_latch:
        mov.l   r1,@-r15
        mov     r0,r1
        mova    .Lint_r0,r0
        mov.l   r1,@r0
        mov     #-1,r1
        shll16  r1
        shll8   r1
        add     #40,r1
        mov.l   @r1,r1
        mov.l   .Lint_event,r0
        mov.l   r1,@r0
        mov.l   _syIntMastISR,r1
        mov.l   .Lint_r0,r0
        jmp     @r1
        nop
.Lint_code:  .long  0x200
.Lint_arg:   .long  2
.Lint_event: .long  _syIntEvent
.Lint_r0:    .long  0
.Lint_hook:  .long  0xac004000
_syIntMastISR:
        .long   _syIntMasterISR

_syIntISRBottom:
_syIntISRRTE:
        rte
        nop
        sts.l   pr,@-r15
        mov.l   r0,@-r15
        mov.l   r4,@-r15
        mov.l   r5,@-r15
        mov.l   .Lrte_code,r4
        mov.l   .Lrte_hook,r0
        mov.l   .Lrte_arg,r5
        jsr     @r0
        nop
        mov.l   @r15+,r5
        mov.l   @r15+,r4
        mov.l   @r15+,r0
        lds.l   @r15+,pr
        rte
        nop
        .p2align 2,0
.Lrte_code: .long  0x200
.Lrte_arg:  .long  3
.Lrte_hook: .long  0xac004000

! Entered from the stubs with r1 pushed; handlers run with SR.BL clear and IMASK 15.
_syIntISRRTE_Bottom:
_syIntMasterISR:
        mov.l   @r15+,r1
        stc.l   ssr,@-r15
        stc.l   spc,@-r15
        sts.l   pr,@-r15
        stc.l   gbr,@-r15
        stc.l   vbr,@-r15
        sts.l   mach,@-r15
        sts.l   macl,@-r15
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
        stc.l   sr,@-r15
        sts.l   fpul,@-r15
        sts.l   fpscr,@-r15
        mov     #4,r0
        shll16  r0
        lds     r0,fpscr
        xor     r0,r0
        lds     r0,fpul
        fmov    fr15,@-r15
        fmov    fr14,@-r15
        fmov    fr13,@-r15
        fmov    fr12,@-r15
        fmov    fr11,@-r15
        fmov    fr10,@-r15
        fmov    fr9,@-r15
        fmov    fr8,@-r15
        fmov    fr7,@-r15
        fmov    fr6,@-r15
        fmov    fr5,@-r15
        fmov    fr4,@-r15
        fmov    fr3,@-r15
        fmov    fr2,@-r15
        fmov    fr1,@-r15
        fmov    fr0,@-r15
        frchg
        fmov    fr15,@-r15
        fmov    fr14,@-r15
        fmov    fr13,@-r15
        fmov    fr12,@-r15
        fmov    fr11,@-r15
        fmov    fr10,@-r15
        fmov    fr9,@-r15
        fmov    fr8,@-r15
        fmov    fr7,@-r15
        fmov    fr6,@-r15
        fmov    fr5,@-r15
        fmov    fr4,@-r15
        fmov    fr3,@-r15
        fmov    fr2,@-r15
        fmov    fr1,@-r15
        fmov    fr0,@-r15
        frchg
        stc     sr,r0
        mov.l   .Lclear_bl_a,r1
        and     r1,r0
        or      #240,r0
        ldc     r0,sr
        mov     #-2,r3
        shll8   r3
        stc     vbr,r14
        mov.l   .Levent_a,r4
        mov.l   @r4,r4
        mov     r4,r2
        add     r3,r2
        mov     #2,r0
        shll8   r0
        shar    r2
        shar    r2
        shar    r2
        add     r2,r14
        mov.l   @(r0,r14),r14
        tst     r14,r14
        bt      .La_none
        jsr     @r14
        nop
        mov.l   .Lset_bl_a,r0
        stc     sr,r1
        or      r0,r1
        ldc     r1,sr
.La_none:
        mov     #4,r0
        shll16  r0
        lds     r0,fpscr
        xor     r0,r0
        lds     r0,fpul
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
        ldc.l   @r15+,sr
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
        mov.l   r0,@-r15
        mov.l   r1,@-r15
        mov.l   .Levent_a,r1
        mov.l   .Lfirst_irq_a,r0
        mov.l   @r1,r1
        shll8   r0
        cmp/ge  r0,r1
        bf/s    .La_rte
        mov.l   @r15+,r1
        stc     vbr,r0
        jmp     @r0
        mov.l   @r15+,r0
.Lfirst_irq_a: .long 2
.La_rte:
        mov.l   @r15+,r0
        rte
        nop
        nop
.Lclear_bl_a: .long  0xefffffff
.Lset_bl_a:   .long  0x10000000
.Levent_a:    .long  _syIntEvent

! The nesting variant: counts depth and switches to syIntIntStack on the outermost event.
_syIntMasterISR_2:
        mov     r0,r1
        mova    .Lend,r0
        mov.l   r1,@-r0
        add     #-4,r0
        mov.l   @r0,r1
        add     #1,r1
        mov.l   r1,@r0
        add     #4,r0
        dt      r1
        mov.l   @r0,r0
        bf/s    .Lb_nested
        mov.l   @r15+,r1
        mov.l   r0,@-r15
        mova    _syIntLastStack,r0
        add     #4,r15
        mov.l   r15,@r0
        add     #-4,r15
        mov.l   @r15+,r0
        mov.l   _syIntIntStack,r15
.Lb_nested:
        stc.l   ssr,@-r15
        stc.l   spc,@-r15
        sts.l   pr,@-r15
        stc.l   gbr,@-r15
        stc.l   vbr,@-r15
        sts.l   mach,@-r15
        sts.l   macl,@-r15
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
        stc.l   sr,@-r15
        sts.l   fpul,@-r15
        sts.l   fpscr,@-r15
        mov     #4,r0
        shll16  r0
        lds     r0,fpscr
        xor     r0,r0
        lds     r0,fpul
        fmov    fr15,@-r15
        fmov    fr14,@-r15
        fmov    fr13,@-r15
        fmov    fr12,@-r15
        fmov    fr11,@-r15
        fmov    fr10,@-r15
        fmov    fr9,@-r15
        fmov    fr8,@-r15
        fmov    fr7,@-r15
        fmov    fr6,@-r15
        fmov    fr5,@-r15
        fmov    fr4,@-r15
        fmov    fr3,@-r15
        fmov    fr2,@-r15
        fmov    fr1,@-r15
        fmov    fr0,@-r15
        frchg
        fmov    fr15,@-r15
        fmov    fr14,@-r15
        fmov    fr13,@-r15
        fmov    fr12,@-r15
        fmov    fr11,@-r15
        fmov    fr10,@-r15
        fmov    fr9,@-r15
        fmov    fr8,@-r15
        fmov    fr7,@-r15
        fmov    fr6,@-r15
        fmov    fr5,@-r15
        fmov    fr4,@-r15
        fmov    fr3,@-r15
        fmov    fr2,@-r15
        fmov    fr1,@-r15
        fmov    fr0,@-r15
        frchg
        stc     sr,r0
        mov.l   .Lclear_bl_b,r1
        and     r1,r0
        or      #240,r0
        ldc     r0,sr
        mov     #-2,r3
        shll8   r3
        stc     vbr,r14
        mova    _syIntEvent,r0
        mov.l   @r0,r4
        mov     r4,r2
        add     r3,r2
        mov     #2,r0
        shll8   r0
        shar    r2
        shar    r2
        shar    r2
        add     r2,r14
        mov.l   @(r0,r14),r14
        tst     r14,r14
        bt      .Lb_none
        jsr     @r14
        nop
.Lb_none:
        mov.l   .Lset_bl_rb_b,r0
        stc     sr,r1
        or      r0,r1
        ldc     r1,sr
        mova    _syIntNestCount,r0
        mov.l   @r0,r1
        add     #-1,r1
        mov.l   r1,@r0
        tst     r1,r1
        mov     #4,r0
        shll16  r0
        lds     r0,fpscr
        xor     r0,r0
        lds     r0,fpul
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
        bf      .Lb_keep
        mov.l   _syIntLastStack,r15
.Lb_keep:
        mov.l   r0,@-r15
        mov.l   r1,@-r15
        mov.l   .Levent_b,r1
        mov.l   .Lfirst_irq_b,r0
        mov.l   @r1,r1
        shll8   r0
        cmp/ge  r0,r1
        bf/s    .Lb_rte
        mov.l   @r15+,r1
        stc     vbr,r0
        jmp     @r0
        mov.l   @r15+,r0
        .p2align 2,0
.Lfirst_irq_b: .long 2
.Lb_rte:
        mov.l   @r15+,r0
        rte
        nop
        nop
.Lclear_bl_b:  .long  0xefffffff
.Lset_bl_rb_b: .long  0x30000000
.Levent_b:     .long  _syIntEvent
_syIntLastStack: .long 0
_syIntIntStack:  .long 0
_syIntEvent:     .long 0
_syIntNestCount: .long 0
! r0 of the interrupted code while the nesting variant counts
        .long   0
.Lend:
