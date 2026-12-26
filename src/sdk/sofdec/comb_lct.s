! CRI Sofdec comb_lct (hand-written; SA2 keeps comb_lct.src): the twiddled index of column R4 and row R5.
! Each rotcr moves one bit through T, so the bits of both arguments alternate in R0.
        .text
        .global _mwYuvCombLct
_mwYuvCombLct:
        mov.l   .Lzero,r0
        rotcr   r5
        rotcr   r0
        rotcr   r4
        rotcr   r0
        rotcr   r5
        rotcr   r0
        rotcr   r4
        rotcr   r0
        rotcr   r5
        rotcr   r0
        rotcr   r4
        rotcr   r0
        rotcr   r5
        rotcr   r0
        rotcr   r4
        rotcr   r0
        rotcr   r5
        rotcr   r0
        rotcr   r4
        rotcr   r0
        rotcr   r5
        rotcr   r0
        rotcr   r4
        rotcr   r0
        rotcr   r5
        rotcr   r0
        rotcr   r4
        rotcr   r0
        rotcr   r5
        rotcr   r0
        rotcr   r4
        rotcr   r0
        shlr16  r0
        rts
        nop
        .p2align 2,0
.Lzero:
        .long   0
