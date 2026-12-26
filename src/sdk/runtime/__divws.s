! sh4nlfzn __divws (hand-written): 16-bit signed division by DIV1 steps; a zero divisor sets errno.
        .text
        .global __divws

__divws:
        exts.w  r0,r0
        tst     r0,r0
        bt.s    .L2aea
        mov.l   r2,@-r15
        exts.w  r1,r1
        mov     #0,r2
        div0s   r2,r1
        subc    r2,r1
        shll16  r0
        div0s   r0,r1
        div1    r0,r1
        div1    r0,r1
        div1    r0,r1
        div1    r0,r1
        div1    r0,r1
        div1    r0,r1
        div1    r0,r1
        div1    r0,r1
        div1    r0,r1
        div1    r0,r1
        div1    r0,r1
        div1    r0,r1
        div1    r0,r1
        div1    r0,r1
        div1    r0,r1
        div1    r0,r1
        exts.w  r1,r0
        rotcl   r0
        addc    r2,r0
        rts
        mov.l   @r15+,r2
.L2aea:
        mov.l   .L2af4,r2
        mov.l   .L2af8,r1
        mov.l   r1,@r2
        rts
        mov.l   @r15+,r2
.L2af4:
        .long   _errno
.L2af8:
        .long   0x44e
