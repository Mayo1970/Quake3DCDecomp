! CRI Sofdec: saves the registers that the inverse DCT changes and a C function must keep: FR12-FR15 and the
! second bank (hand-written; SA2 keeps sh_push.src). The area is aligned to 8 bytes first.
        .text
        .global _UTY_PushFr
        .global _UTY_PopFr

! r4: an area of 87 bytes or more.
_UTY_PushFr:
        fschg
        add     #87,r4
        mov     #-8,r1
        and     r1,r4
        fmov    dr12,@-r4
        fmov    dr14,@-r4
        fmov    xd0,@-r4
        fmov    xd2,@-r4
        fmov    xd4,@-r4
        fmov    xd6,@-r4
        fmov    xd8,@-r4
        fmov    xd10,@-r4
        fmov    xd12,@-r4
        fmov    xd14,@-r4
        rts
        fschg

! r4: the area that UTY_PushFr filled.
_UTY_PopFr:
        fschg
        add     #7,r4
        mov     #-8,r1
        and     r1,r4
        fmov    @r4+,xd14
        fmov    @r4+,xd12
        fmov    @r4+,xd10
        fmov    @r4+,xd8
        fmov    @r4+,xd6
        fmov    @r4+,xd4
        fmov    @r4+,xd2
        fmov    @r4+,xd0
        fmov    @r4+,dr14
        fmov    @r4+,dr12
        rts
        fschg
