! Shinobi bu vmsasm: hand-written long word copy and 16-bit field access for the card file system.
        .text
        .global _vmsfs_memcpyl
        .global _vmsfs_getword_big
        .global _vmsfs_getword_little
        .global _vmsfs_setword_big
        .global _vmsfs_setword_little

! r4 destination, r5 source, r6 byte count (a multiple of 4, not 0)
_vmsfs_memcpyl:
        shlr2   r6
.Lcopy:
        mov.l   @r5+,r1
        dt      r6
        mov.l   r1,@r4
        bf/s    .Lcopy
        add     #4,r4
        rts
        nop

_vmsfs_getword_big:
        add     r5,r4
        mov.w   @r4,r1
        swap.b  r1,r1
        rts
        extu.w  r1,r0

_vmsfs_getword_little:
        add     r5,r4
        mov.w   @r4,r1
        rts
        extu.w  r1,r0

_vmsfs_setword_big:
        swap.b  r6,r6
        add     r5,r4
        rts
        mov.w   r6,@r4

_vmsfs_setword_little:
        add     r5,r4
        rts
        mov.w   r6,@r4
