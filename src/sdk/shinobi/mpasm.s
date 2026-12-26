! Shinobi mpasm (hand-written): reverse the byte order of R5 longwords at R4 in place, then return 0.
        .text
        .global _mpdrv_swaplong
_mpdrv_swaplong:
        mov.l   @r4,r0
        swap.b  r0,r1
        swap.w  r1,r0
        swap.b  r0,r1
        dt      r5
        mov.l   r1,@r4
        bf.s    _mpdrv_swaplong
        add     #4,r4
        rts
        mov     #0,r0
