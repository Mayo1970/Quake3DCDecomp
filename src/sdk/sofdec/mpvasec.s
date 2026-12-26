! CRI MPV: checks the link order and the sizes of the decoder sections (hand-written; SA2 keeps mpvasec.src).
! The sizes and addresses are words that strt1.s holds, so the check sees what the linker did.
        .text
        .global _mpvasec_IsNear
        .global _MPVASEC_CheckSectionSiz
        .global _MPVASEC_CheckSectionSeq

! r4 and r5: T and r0 are 1 when they are at most 11 apart, with bit 2 of the distance clear.
_mpvasec_IsNear:
        sub     r4,r5
        cmp/pz  r5
        mov     #-12,r1
        mov     r5,r0
        bt      .Lpositive
        neg     r0,r0
.Lpositive:
        tst     r1,r0
        rts
        movt    r0
        nop

! Returns 0 when sections PSGSFD00 to PSGSFD02 have the sizes that the library expects, else -1.
_MPVASEC_CheckSectionSiz:
        sts.l   pr,@-r15
        mov.l   .Lk9,r4
        mov.l   @r4,r4
        mov.l   .Lk13,r5
        bsr     _mpvasec_IsNear
        nop
        bf      .Lbad_size
        mov.l   .Lk10,r4
        mov.l   @r4,r4
        mov.l   .Lk14,r5
        bsr     _mpvasec_IsNear
        nop
        bf      .Lbad_size
        mov.l   .Lk11,r4
        mov.l   @r4,r4
        mov.l   .Lk15,r5
        bsr     _mpvasec_IsNear
        nop
        bf      .Lbad_size
        lds.l   @r15+,pr
        rts
        mov     #0,r0
.Lbad_size:
        lds.l   @r15+,pr
        rts
        mov     #-1,r0
        nop

! Returns 0 when PSGSFD01 comes after PSGSFD00 and PSGSFD02 after PSGSFD01, else -1.
_MPVASEC_CheckSectionSeq:
        sts.l   pr,@-r15
        mov.l   .Lk5,r4
        mov.l   @r4,r4
        mov.l   .Lk2,r5
        mov.l   @r5,r5
        bsr     _mpvasec_IsNear
        nop
        bf      .Lbad_order
        mov.l   .Lk6,r4
        mov.l   @r4,r4
        mov.l   .Lk3,r5
        mov.l   @r5,r5
        bsr     _mpvasec_IsNear
        nop
        bf      .Lbad_order
        lds.l   @r15+,pr
        rts
        mov     #0,r0
.Lbad_order:
        lds.l   @r15+,pr
        rts
        mov     #-1,r0
        nop
        ! The words of strt1.s for sections 0 to 3, then the sizes that the library expects. Section 3 is not checked.
.Lk1:   .long   __START_PSGSFD00
.Lk2:   .long   __START_PSGSFD01
.Lk3:   .long   __START_PSGSFD02
.Lk4:   .long   __START_PSGSFD03
.Lk5:   .long   __END_PSGSFD00
.Lk6:   .long   __END_PSGSFD01
.Lk7:   .long   __END_PSGSFD02
.Lk8:   .long   __END_PSGSFD03
.Lk9:   .long   __SIZE_PSGSFD00
.Lk10:  .long   __SIZE_PSGSFD01
.Lk11:  .long   __SIZE_PSGSFD02
.Lk12:  .long   __SIZE_PSGSFD03
.Lk13:  .long   6610
.Lk14:  .long   1582
.Lk15:  .long   24576
.Lk16:  .long   0
