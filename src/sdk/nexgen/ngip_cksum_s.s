! NexGen in_cksum (hand-written; R11b member ngip_cksum_s carries the assembler's tool id):
! Internet checksum over a list of (address, length) buffers, using ADDC chains.
        .text
        .global _in_cksum

! Add r0 & 0x7c bytes: jump into the tail of the unrolled chain below.
.Lpartial:
        mov.l   .Lchain_end,r1
        sub     r0,r1
        mov     #4,r2
        and     #7,r0
        tst     r2,r0
        add     r0,r1
        bt.s    .Leven
        clrt
        mov.l   @r4+,r2
        and     #3,r0
        addc    r2,r5
.Leven:
        jmp     @r1
        mov     #0,r2
        .p2align 2,0
.Lchain_end:
        .long   .Lchain_tail

! Add 128 bytes at r4 to r5.
.Lblock:
        mov     #0,r2
        add     #-128,r0
        mov.l   @r4+,r1
        addc    r2,r5
        mov.l   @r4+,r2
        addc    r1,r5
        mov.l   @r4+,r1
        addc    r2,r5
        mov.l   @r4+,r2
        addc    r1,r5
        mov.l   @r4+,r1
        addc    r2,r5
        mov.l   @r4+,r2
        addc    r1,r5
        mov.l   @r4+,r1
        addc    r2,r5
        mov.l   @r4+,r2
        addc    r1,r5
        mov.l   @r4+,r1
        addc    r2,r5
        mov.l   @r4+,r2
        addc    r1,r5
        mov.l   @r4+,r1
        addc    r2,r5
        mov.l   @r4+,r2
        addc    r1,r5
        mov.l   @r4+,r1
        addc    r2,r5
        mov.l   @r4+,r2
        addc    r1,r5
        mov.l   @r4+,r1
        addc    r2,r5
        mov.l   @r4+,r2
        addc    r1,r5
        mov.l   @r4+,r1
        addc    r2,r5
        mov.l   @r4+,r2
        addc    r1,r5
        mov.l   @r4+,r1
        addc    r2,r5
        mov.l   @r4+,r2
        addc    r1,r5
        mov.l   @r4+,r1
        addc    r2,r5
        mov.l   @r4+,r2
        addc    r1,r5
        mov.l   @r4+,r1
        addc    r2,r5
        mov.l   @r4+,r2
        addc    r1,r5
        mov.l   @r4+,r1
        addc    r2,r5
        mov.l   @r4+,r2
        addc    r1,r5
        mov.l   @r4+,r1
        addc    r2,r5
        mov.l   @r4+,r2
        addc    r1,r5
        mov.l   @r4+,r1
        addc    r2,r5
        mov.l   @r4+,r2
        addc    r1,r5
        mov.l   @r4+,r1
        addc    r2,r5
        mov.l   @r4+,r2
        addc    r1,r5
.Lchain_tail:
        mov     #0,r1
        addc    r2,r5
        rts
        addc    r1,r5

! r5 total length, r6 buffer list, r7 buffer count, r4 first address
_in_cksum:
        sts.l   pr,@-r15
        mov     r5,r0
        add     #1,r7
        tst     r0,r0
        mov     #0,r5
        bt.s    .Lnext
        mov     #0,r3
        bra     .Lbuffer
        nop
.Lload:
        mov.l   @(4,r6),r0
        mov.l   @r6,r4
        tst     r0,r0
        bt.s    .Lnext
        add     #8,r6
.Lbuffer:
        mov     #1,r1
        tst     r1,r4
        bt      .Laligned2
        extu.w  r5,r2
        shlr16  r5
        add     r2,r5
        mov.b   @r4+,r2
        add     #-1,r0
        extu.b  r2,r2
        add     r2,r5
        not     r3,r3
        shll8   r5
.Laligned2:
        mov     #1,r1
        cmp/hi  r1,r0
        bf.s    .Lbyte
        mov     #2,r1
        tst     r1,r4
        bt      .Laligned4
        extu.w  r5,r2
        shlr16  r5
        add     r2,r5
        mov.w   @r4+,r2
        add     #-2,r0
        extu.w  r2,r2
        add     r2,r5
.Laligned4:
        mov     #127,r1
        cmp/hi  r1,r0
        bf      .Lrest
.Lblocks:
        bsr     .Lblock
        clrt
        mov     #127,r1
        cmp/hi  r1,r0
        bt      .Lblocks
.Lrest:
        tst     #124,r0
        bt      .Lword
        bsr     .Lpartial
        clrt
.Lword:
        extu.w  r5,r2
        shlr16  r5
        add     r2,r5
        tst     #2,r0
        bt      .Lbyte
        mov.w   @r4+,r2
        add     #-2,r0
        extu.w  r2,r2
        add     r2,r5
.Lbyte:
        tst     #1,r0
        bt      .Lnext
        mov.b   @r4+,r2
        add     #-1,r0
        extu.b  r2,r2
        add     r2,r5
        not     r3,r3
        shll8   r5
.Lnext:
        dt      r7
        bf      .Lload
        tst     r3,r3
        bt      .Lfold
        extu.w  r5,r2
        shlr16  r5
        add     r2,r5
        shll8   r5
.Lfold:
        extu.w  r5,r2
        shlr16  r5
        add     r2,r5
        extu.w  r5,r2
        shlr16  r5
        add     r2,r5
        not     r5,r5
        lds.l   @r15+,pr
        rts
        extu.w  r5,r0
