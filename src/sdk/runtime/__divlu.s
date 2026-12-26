! sh4nlfzn __divlu (hand-written): Unsigned 32-bit division r1 / r0 by DIV1 steps; a zero divisor
! sets errno and returns 0.
        .text
        .global __divlu

__divlu:
        tst     r0,r0
        mov.l   r2,@-r15
        bt      .L6db2
        mov     #0,r2
        div0u
        rotcl   r1
        div1    r0,r2
        rotcl   r1
        div1    r0,r2
        rotcl   r1
        div1    r0,r2
        rotcl   r1
        div1    r0,r2
        rotcl   r1
        div1    r0,r2
        rotcl   r1
        div1    r0,r2
        rotcl   r1
        div1    r0,r2
        rotcl   r1
        div1    r0,r2
        rotcl   r1
        div1    r0,r2
        rotcl   r1
        div1    r0,r2
        rotcl   r1
        div1    r0,r2
        rotcl   r1
        div1    r0,r2
        rotcl   r1
        div1    r0,r2
        rotcl   r1
        div1    r0,r2
        rotcl   r1
        div1    r0,r2
        rotcl   r1
        div1    r0,r2
        rotcl   r1
        div1    r0,r2
        rotcl   r1
        div1    r0,r2
        rotcl   r1
        div1    r0,r2
        rotcl   r1
        div1    r0,r2
        rotcl   r1
        div1    r0,r2
        rotcl   r1
        div1    r0,r2
        rotcl   r1
        div1    r0,r2
        rotcl   r1
        div1    r0,r2
        rotcl   r1
        div1    r0,r2
        rotcl   r1
        div1    r0,r2
        rotcl   r1
        div1    r0,r2
        rotcl   r1
        div1    r0,r2
        rotcl   r1
        div1    r0,r2
        rotcl   r1
        div1    r0,r2
        rotcl   r1
        div1    r0,r2
        rotcl   r1
        div1    r0,r2
        rotcl   r1
        mov     r1,r0
        rts
        mov.l   @r15+,r2
.L6db2:
        mov.l   .L6dc0,r2
        mov.l   .L6dc4,r1
        mov     #0,r0
        mov.l   r1,@r2
        rts
        mov.l   @r15+,r2
        nop
.L6dc0:
        .long   _errno
.L6dc4:
        .long   0x44e
