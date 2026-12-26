! Kamui2 kmiMemCopy: block copy and clear in the widest unit that the addresses and size allow,
! 8-byte units through the FPU in pair mode (FSCHG); plus a one-line cache write-back.
        .text
        .global _kmyMemCopy
        .global _kmiMemCopy8
        .global _kmiMemCopy4
        .global _kmiMemCopy2
        .global _kmiMemCopy1
        .global _kmyZeroMemory
        .global _kmiZeroMemory8
        .global _kmiZeroMemory4
        .global _kmiZeroMemory2
        .global _kmiZeroMemory1
        .global _kmyPurgeCache

! r4 destination, r5 source, r6 bytes
_kmyMemCopy:
        mov     r4,r0
        or      r5,r0
        or      r6,r0
        tst     #7,r0
        bf      .Lc4
_kmiMemCopy8:
        fschg
        shlr2   r6
        shlr    r6
.Lc8_loop:
        fmov    @r5+,dr0
        dt      r6
        fmov    dr0,@r4
        bf/s    .Lc8_loop
        add     #8,r4
        rts
        fschg
.Lc4:
        tst     #3,r0
        bf      .Lc2
_kmiMemCopy4:
        shlr2   r6
.Lc4_loop:
        mov.l   @r5+,r0
        dt      r6
        mov.l   r0,@r4
        bf/s    .Lc4_loop
        add     #4,r4
        rts
        nop
.Lc2:
        tst     #1,r0
        bf      _kmiMemCopy1
_kmiMemCopy2:
        shlr    r6
.Lc2_loop:
        mov.w   @r5+,r0
        dt      r6
        mov.w   r0,@r4
        bf/s    .Lc2_loop
        add     #2,r4
        rts
        nop
_kmiMemCopy1:
        mov.b   @r5+,r0
        dt      r6
        mov.b   r0,@r4
        bf/s    _kmiMemCopy1
        add     #1,r4
        rts
        nop

! r4 destination, r5 bytes
_kmyZeroMemory:
        mov     r4,r0
        or      r5,r0
        tst     #7,r0
        bf      .Lz4
_kmiZeroMemory8:
        fldi0   fr0
        fldi0   fr1
        fschg
        shlr2   r5
        shlr    r5
.Lz8_loop:
        dt      r5
        fmov    dr0,@r4
        bf/s    .Lz8_loop
        add     #8,r4
        rts
        fschg
.Lz4:
        tst     #3,r0
        bf      .Lz2
_kmiZeroMemory4:
        mov.l   .Lzero4,r0
        shlr2   r5
.Lz4_loop:
        dt      r5
        mov.l   r0,@r4
        bf/s    .Lz4_loop
        add     #4,r4
        rts
        nop
        .p2align 2,0
.Lzero4: .long  0
.Lz2:
        tst     #1,r0
        bf      _kmiZeroMemory1
_kmiZeroMemory2:
        mov.l   .Lzero2,r0
        shlr    r5
.Lz2_loop:
        dt      r5
        mov.w   r0,@r4
        bf/s    .Lz2_loop
        add     #2,r4
        rts
        nop
        .p2align 2,0
.Lzero2: .long  0
_kmiZeroMemory1:
        mov.l   .Lzero1,r0
.Lz1_loop:
        dt      r5
        mov.b   r0,@r4
        bf/s    .Lz1_loop
        add     #1,r4
        rts
        nop
        .p2align 2,0
.Lzero1: .long  0

_kmyPurgeCache:
        rts
        ocbwb   @r4
