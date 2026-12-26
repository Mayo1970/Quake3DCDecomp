! sh4nlfzn __modlu (hand-written): Unsigned 32-bit remainder r1 % r0 by DIV1 steps; a zero divisor
! sets errno and returns 0.
        .text
        .global __modlu

__modlu:
        tst     r0,r0
        bt      .L6f30
        mov.l   r3,@-r15
        mov     #0,r3
        mov.l   r4,@-r15
        mov     r0,r4
        div0u
        rotcl   r1
        div1    r4,r3
        rotcl   r1
        div1    r4,r3
        rotcl   r1
        div1    r4,r3
        rotcl   r1
        div1    r4,r3
        rotcl   r1
        div1    r4,r3
        rotcl   r1
        div1    r4,r3
        rotcl   r1
        div1    r4,r3
        rotcl   r1
        div1    r4,r3
        rotcl   r1
        div1    r4,r3
        rotcl   r1
        div1    r4,r3
        rotcl   r1
        div1    r4,r3
        rotcl   r1
        div1    r4,r3
        rotcl   r1
        div1    r4,r3
        rotcl   r1
        div1    r4,r3
        rotcl   r1
        div1    r4,r3
        rotcl   r1
        div1    r4,r3
        rotcl   r1
        div1    r4,r3
        rotcl   r1
        div1    r4,r3
        rotcl   r1
        div1    r4,r3
        rotcl   r1
        div1    r4,r3
        rotcl   r1
        div1    r4,r3
        rotcl   r1
        div1    r4,r3
        rotcl   r1
        div1    r4,r3
        rotcl   r1
        div1    r4,r3
        rotcl   r1
        div1    r4,r3
        rotcl   r1
        div1    r4,r3
        rotcl   r1
        div1    r4,r3
        rotcl   r1
        div1    r4,r3
        rotcl   r1
        div1    r4,r3
        rotcl   r1
        div1    r4,r3
        rotcl   r1
        div1    r4,r3
        rotcl   r1
        div1    r4,r3
        bf      .L6f28
        mov     r3,r0
        mov.l   @r15+,r4
        rts
        mov.l   @r15+,r3
.L6f28:
        add     r3,r0
        mov.l   @r15+,r4
        rts
        mov.l   @r15+,r3
.L6f30:
        mov.l   r2,@-r15
        mov.l   .L6f40,r1
        mov.l   .L6f44,r2
        mov     #0,r0
        mov.l   r2,@r1
        rts
        mov.l   @r15+,r2
        nop
.L6f40:
        .long   _errno
.L6f44:
        .long   0x44e
