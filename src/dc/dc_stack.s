! Moves the live stack (r15 up to the boot stack top) to below r4 and switches r15 to it.
        .text
        .global _DC_RelocateStack

! r4 new stack top
_DC_RelocateStack:
        mov.l   r5,@-r15
        mov.l   r6,@-r15
        mov.l   r7,@-r15
        mov     r15,r5
        mov.l   .Lstacktop,r6
        sub     r5,r6
        sub     r6,r4
        mov     r4,r7
        shlr2   r6
.Lcopy:
        mov.l   @r5+,r0
        dt      r6
        mov.l   r0,@r4
        bf/s    .Lcopy
        add     #4,r4
        mov     r7,r15
        mov.l   @r15+,r7
        mov.l   @r15+,r6
        mov.l   @r15+,r5
        rts
        nop
.Lstacktop:
        .long   0x8c00f400
