! sh4nlfzn __bfxbu (hand-written): extract an unsigned bit-field held in one byte. R1 packs width and position.
        .text
        .global __bfxbu
__bfxbu:
        mov.l   r1,@-r15
        swap.b  r1,r0
        mov.l   r3,@-r15
        extu.b  r0,r3
        mov.b   @r2,r0
        extu.b  r1,r1
        add     #-32,r1
        add     #24,r3
        shld    r3,r0
        shld    r1,r0
        mov.l   @r15+,r3
        rts
        mov.l   @r15+,r1
