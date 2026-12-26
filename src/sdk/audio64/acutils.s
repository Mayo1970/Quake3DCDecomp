! Audio64 acutils (hand-written; R11b member with the assembler's tool id): SR mask and cache lines.
! tools/assembler.py encodes the brk mnemonic, which GNU as does not have.
        .text
        .global _acDebugBreak
        .global _acCkset_imask
        .global _acOCBI
        .global _acOCBP
        .global _acOCBWB

! Break only when the debug adapter's name is in the boot ROM work area.
_acDebugBreak:
        mov.l   .Lname,r1
        mova    .Ladapter,r0
.Lcompare:
        mov.l   @r1+,r3
        mov.l   @r0+,r2
        cmp/eq  r3,r2
        bt      .Lcompare
        tst     r2,r2
        bf      .Lno_adapter
        brk
.Lno_adapter:
        rts
        nop
        .p2align 2
.Lname:
        .long   0x8c004020
! "Katana Debug Adapter", then a zero word
.Ladapter:
        .long   0x6174614b, 0x4420616e, 0x67756265, 0x61644120, 0x72657470, 0

! Raise SR.IMASK to r4; keep it when it is already as high. Returns the old mask.
_acCkset_imask:
        mov     #-16,r2
        extu.b  r2,r2
        stc     sr,r0
        or      r0,r2
        ldc     r2,sr
        mov     r0,r1
        shlr2   r0
        shlr2   r0
        and     #15,r0
        extu.b  r4,r4
        cmp/ge  r4,r0
        bt      .Lset
        shll2   r4
        shll2   r4
        mov     #-16,r2
        extu.b  r2,r2
        not     r2,r2
        and     r2,r1
        or      r4,r1
.Lset:
        ldc     r1,sr
        rts
        nop

! Invalidate r5 bytes at r4. The first and last lines are written back first.
_acOCBI:
        mov     #-32,r2
        mov     r4,r1
        and     r2,r1
        add     r4,r5
        add     #-1,r5
        and     r2,r5
        ocbp    @r1
        cmp/hs  r5,r1
        bt.s    .Li_done
        add     #32,r1
        ocbp    @r5
        add     #-32,r5
.Li_line:
        ocbi    @r1
        cmp/hs  r5,r1
        bt.s    .Li_done
        add     #32,r1
        ocbi    @r1
        cmp/hs  r5,r1
        bf.s    .Li_line
        add     #32,r1
.Li_done:
        rts
        nop

_acOCBP:
        mov     #-32,r1
        mov     r4,r2
        and     r1,r2
        add     r5,r4
        add     #-1,r4
        and     r1,r4
.Lp_line:
        ocbp    @r2
        cmp/hs  r4,r2
        bt.s    .Lp_done
        add     #32,r2
        ocbp    @r2
        cmp/hs  r4,r2
        bf.s    .Lp_line
        add     #32,r2
.Lp_done:
        rts
        nop

_acOCBWB:
        mov     #-32,r1
        mov     r4,r2
        and     r1,r2
        add     r5,r4
        add     #-1,r4
        and     r1,r4
.Lw_line:
        ocbwb   @r2
        cmp/hs  r4,r2
        bt.s    .Lw_done
        add     #32,r2
        ocbwb   @r2
        cmp/hs  r4,r2
        bf.s    .Lw_line
        add     #32,r2
.Lw_done:
        rts
        nop
