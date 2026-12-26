! sh4nlfzn __bfswu (hand-written): Bit field store into a 16-bit word.
        .text
        .global __bfswu

__bfswu:
        mov.l   r3,@-r15
        swap.b  r1,r3
        mov.l   r1,@-r15
        extu.b  r1,r1
        mov.l   r4,@-r15
        extu.b  r3,r3
        mov.l   r5,@-r15
        mov     #32,r5
        mov.w   @r2,r4
        sub     r1,r5
        mov     r4,r1
        shld    r5,r0
        add     #16,r3
        shld    r3,r1
        xor     r0,r1
        neg     r5,r5
        shld    r5,r1
        shld    r5,r0
        neg     r5,r5
        sub     r3,r5
        shld    r5,r1
        mov.l   @r15+,r5
        xor     r4,r1
        mov.l   @r15+,r4
        mov.w   r1,@r2
        mov.l   @r15+,r1
        rts
        mov.l   @r15+,r3
