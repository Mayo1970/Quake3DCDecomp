! CRI Sofdec: multiplication to 64 bits and division of 64 bits (hand-written; SA2 has it as inline assembly).
        .text
        .global _UTY_Dmulu
        .global _UTY_Dmuls
        .global _UTY_Div64u

! r4 * r5, unsigned: high word at r6, low word at r6 + 4.
_UTY_Dmulu:
        dmulu.l r4,r5
        add     #8,r6
        sts.l   macl,@-r6
        rts
        sts.l   mach,@-r6
        nop

! r4 * r5, signed: high word at r6, low word at r6 + 4.
_UTY_Dmuls:
        dmuls.l r4,r5
        add     #8,r6
        sts.l   macl,@-r6
        rts
        sts.l   mach,@-r6
        nop

! (r4:r5) / r6, unsigned. Returns -1 when the divisor is 0 or the quotient does not fit in 32 bits.
_UTY_Div64u:
        tst     r6,r6
        bt      .Loverflow
        cmp/hs  r6,r4
        bt      .Loverflow
        ! One quotient bit for each ROTCL and DIV1 pair.
        div0u
        rotcl   r5
        div1    r6,r4
        rotcl   r5
        div1    r6,r4
        rotcl   r5
        div1    r6,r4
        rotcl   r5
        div1    r6,r4
        rotcl   r5
        div1    r6,r4
        rotcl   r5
        div1    r6,r4
        rotcl   r5
        div1    r6,r4
        rotcl   r5
        div1    r6,r4
        rotcl   r5
        div1    r6,r4
        rotcl   r5
        div1    r6,r4
        rotcl   r5
        div1    r6,r4
        rotcl   r5
        div1    r6,r4
        rotcl   r5
        div1    r6,r4
        rotcl   r5
        div1    r6,r4
        rotcl   r5
        div1    r6,r4
        rotcl   r5
        div1    r6,r4
        rotcl   r5
        div1    r6,r4
        rotcl   r5
        div1    r6,r4
        rotcl   r5
        div1    r6,r4
        rotcl   r5
        div1    r6,r4
        rotcl   r5
        div1    r6,r4
        rotcl   r5
        div1    r6,r4
        rotcl   r5
        div1    r6,r4
        rotcl   r5
        div1    r6,r4
        rotcl   r5
        div1    r6,r4
        rotcl   r5
        div1    r6,r4
        rotcl   r5
        div1    r6,r4
        rotcl   r5
        div1    r6,r4
        rotcl   r5
        div1    r6,r4
        rotcl   r5
        div1    r6,r4
        rotcl   r5
        div1    r6,r4
        rotcl   r5
        div1    r6,r4
        rotcl   r5
        rts
        mov     r5,r0
.Loverflow:
        rts
        mov     #-1,r0
