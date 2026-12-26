! sh4nlfzn __modls (hand-written): Signed 32-bit remainder r1 % r0 by DIV1 steps; a zero divisor
! sets errno and returns 0.
        .text
        .global __modls

__modls:
        tst     r0,r0
        mov.l   r2,@-r15
        bt      .L6e7a
        mov.l   r3,@-r15
        mov     #0,r2
        mov.l   r4,@-r15
        div0s   r2,r1
        movt    r4
        subc    r3,r3
        subc    r2,r1
        div0s   r0,r3
        rotcl   r1
        div1    r0,r3
        rotcl   r1
        div1    r0,r3
        rotcl   r1
        div1    r0,r3
        rotcl   r1
        div1    r0,r3
        rotcl   r1
        div1    r0,r3
        rotcl   r1
        div1    r0,r3
        rotcl   r1
        div1    r0,r3
        rotcl   r1
        div1    r0,r3
        rotcl   r1
        div1    r0,r3
        rotcl   r1
        div1    r0,r3
        rotcl   r1
        div1    r0,r3
        rotcl   r1
        div1    r0,r3
        rotcl   r1
        div1    r0,r3
        rotcl   r1
        div1    r0,r3
        rotcl   r1
        div1    r0,r3
        rotcl   r1
        div1    r0,r3
        rotcl   r1
        div1    r0,r3
        rotcl   r1
        div1    r0,r3
        rotcl   r1
        div1    r0,r3
        rotcl   r1
        div1    r0,r3
        rotcl   r1
        div1    r0,r3
        rotcl   r1
        div1    r0,r3
        rotcl   r1
        div1    r0,r3
        rotcl   r1
        div1    r0,r3
        rotcl   r1
        div1    r0,r3
        rotcl   r1
        div1    r0,r3
        rotcl   r1
        div1    r0,r3
        rotcl   r1
        div1    r0,r3
        rotcl   r1
        div1    r0,r3
        rotcl   r1
        div1    r0,r3
        rotcl   r1
        div1    r0,r3
        rotcl   r1
        div1    r0,r3
        div0s   r2,r3
        movt    r2
        xor     r4,r2
        rotcr   r2
        bf      .L6e6e
        div0s   r0,r3
        shar    r3
        div1    r0,r3
.L6e6e:
        add     r4,r3
        mov     r3,r0
        mov.l   @r15+,r4
        mov.l   @r15+,r3
        rts
        mov.l   @r15+,r2
.L6e7a:
        mov.l   .L6e88,r1
        mov.l   .L6e8c,r2
        mov     #0,r0
        mov.l   r2,@r1
        rts
        mov.l   @r15+,r2
        nop
.L6e88:
        .long   _errno
.L6e8c:
        .long   0x44e
