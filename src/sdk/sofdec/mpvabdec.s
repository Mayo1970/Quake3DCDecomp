! CRI MPV: the coefficients of one block (hand-written; SA2 keeps mpvabdec.src). r11-r14 hold the stream:
! the current word, the next word, the bits used and the read address. r6 holds the next 32 bits.
        .text
        .global _MPVABDEC_IntraBlock
        .global _MPVABDEC_NintraBlock
        .global _mpvabdec_IntraAc
        .global _MPVABDEC_EraseBlock6

! r4 decoder, r5 block parameters. Decodes the first coefficient as a difference, then the others.
_MPVABDEC_IntraBlock:
        mov.l   r14,@-r15
        mov.l   r13,@-r15
        mov.l   r12,@-r15
        mov.l   r11,@-r15
        mov.l   r10,@-r15
        mov.l   r9,@-r15
        mov.l   r8,@-r15
        mov.l   @(0,r4),r11
        mov.l   @(4,r4),r12
        mov.l   @(8,r4),r13
        mov.l   @(12,r4),r14
        mov     #16,r1
        cmp/gt  r1,r13
        mov     r11,r6
        bf/s    .L1
        shlr16  r6
        mov     #-48,r1
        add     r13,r1
        mov     r12,r0
        shld    r1,r0
        or      r0,r6
.L1:
        ! The size code: its table entry has the code length in the low 4 bits and the size above them.
        mov.l   @(44,r5),r0
        mov     r6,r10
        shlr8   r10
        shlr    r10
        mov.b   @(r0,r10),r10
        mov     #15,r1
        extu.b  r10,r10
        mov     r10,r7
        shlr2   r7
        shlr2   r7
        and     r1,r10
        tst     r7,r7
        bt      .L2
        ! The bits after it hold the difference. A first bit of 0 means a negative one.
        mov.l   @(48,r4),r0
        mov     r10,r1
        shll    r1
        add     r7,r10
        mov.w   @(r0,r1),r7
        mov     #-16,r0
        and     r7,r6
        shlr    r7
        not     r7,r7
        add     r10,r0
        mov     r7,r1
        and     r6,r1
        add     r1,r7
        shad    r0,r6
        shad    r0,r7
        rotl    r7
        add     r6,r7
        shll2   r7
        shll    r7
.L2:
        ! Drop the bits that were read, and load the next big-endian word when this one is empty.
        mov.l   @(40,r5),r0
        add     r10,r13
        mov     #32,r1
        cmp/ge  r1,r13
        bf      .L3
        sub     r1,r13
        mov     r12,r11
        mov.l   @r14+,r12
        shld    r13,r11
        swap.b  r12,r12
        swap.w  r12,r12
        swap.b  r12,r12
        bt      .L4
.L3:
        shld    r10,r11
.L4:
        ! Add the predictor and keep the sum as the new predictor.
        mov.l   @r0,r2
        mov.l   @(28,r5),r1
        add     r2,r7
        lds     r7,fpul
        float   fpul,fr4
        mov.l   r7,@r0
        mov     #0,r3
        fmov.s  fr4,@r1
        mov.l   @(44,r4),r8
        mov.l   r3,@(16,r5)
        bra     _mpvabdec_IntraAc
        mov.l   @(48,r5),r2
        nop

! r4 decoder, r5 block parameters. Clears the block, then decodes the first run and level.
_MPVABDEC_NintraBlock:
        fldi0   fr4
        fldi0   fr5
        mov.l   r14,@-r15
        mov.l   r13,@-r15
        mov.l   r12,@-r15
        mov.l   r11,@-r15
        mov.l   r10,@-r15
        mov.l   r9,@-r15
        mov.l   r8,@-r15
        mov.l   @(28,r5),r14
        mov     #1,r13
        shll8   r13
        add     r14,r13
        fschg
        fmov    dr4,@-r13
        fmov    dr4,@-r13
        fmov    dr4,@-r13
        fmov    dr4,@-r13
        fmov    dr4,@-r13
        fmov    dr4,@-r13
        fmov    dr4,@-r13
        fmov    dr4,@-r13
        fmov    dr4,@-r13
        fmov    dr4,@-r13
        fmov    dr4,@-r13
        fmov    dr4,@-r13
        fmov    dr4,@-r13
        fmov    dr4,@-r13
        fmov    dr4,@-r13
        fmov    dr4,@-r13
        fmov    dr4,@-r13
        fmov    dr4,@-r13
        fmov    dr4,@-r13
        fmov    dr4,@-r13
        fmov    dr4,@-r13
        fmov    dr4,@-r13
        fmov    dr4,@-r13
        fmov    dr4,@-r13
        fmov    dr4,@-r13
        fmov    dr4,@-r13
        fmov    dr4,@-r13
        fmov    dr4,@-r13
        fmov    dr4,@-r13
        fmov    dr4,@-r13
        fmov    dr4,@-r13
        fmov    dr4,@-r13
        fschg
        mov.l   @(0,r4),r11
        mov.l   @(4,r4),r12
        mov.l   @(8,r4),r13
        mov.l   @(12,r4),r14
        ! In the first position the code 1 means run 0 and level 1; there is no end-of-block code yet.
        tst     r13,r13
        bt/s    .L5
        mov     r11,r6
        mov     r13,r1
        add     #-32,r1
        mov     r12,r0
        shld    r1,r0
        or      r0,r6
.L5:
        shll    r6
        bf      .L6
        mov     #2,r10
        shll    r6
        mov     #0,r9
        mov     #1,r7
        bra     .L18
        movt    r6
.L6:
        ! The tables are chosen by the number of zeros before the first 1.
        mov     r6,r7
        shlr16  r7
        shlr8   r7
        mov     #7,r1
        cmp/hi  r1,r7
        bf      .L10
        shlr    r7
        mov.l   @(16,r4),r0
        shll2   r7
        mov.l   @(r0,r7),r7
        extu.b  r7,r9
        mov     #64,r1
        cmp/eq  r1,r9
        bt      .L7
        mov     r7,r10
        shlr16  r10
        shlr8   r7
        mov     r10,r1
        add     #-33,r1
        exts.b  r7,r7
        bra     .L17
        shld    r1,r6
.L7:
        ! Escape: 6 bits of run, then 8 bits of level, or 16 bits when the low 7 of these are 0.
        mov     #-11,r1
        mov     r6,r7
        mov     #20,r10
        shld    r1,r7
        extu.w  r7,r7
        shlr2   r7
        mov     r7,r9
        shlr8   r9
        exts.b  r7,r0
        tst     #127,r0
        bf      .L8
        mov     #-5,r1
        shll    r0
        add     #8,r10
        shld    r1,r6
        extu.b  r6,r6
        or      r6,r0
.L8:
        mov     #0,r1
        cmp/gt  r0,r1
        bf      .L9
        neg     r0,r0
.L9:
        movt    r6
        bra     .L18
        mov     r0,r7
.L10:
        rotcr   r7
        rotcr   r7
        rotcr   r7
        bf      .L11
        mov     #-22,r1
        mov     #11,r10
        shld    r1,r6
        mov     #-2,r1
        mov.l   @(20,r4),r0
        and     r6,r1
        bra     .L16
        mov.w   @(r0,r1),r7
.L11:
        shll    r7
        bf      .L12
        mov     #-20,r1
        mov     #13,r10
        shld    r1,r6
        mov     #-2,r1
        mov.l   @(24,r4),r0
        and     r6,r1
        bra     .L16
        mov.w   @(r0,r1),r7
.L12:
        shll    r7
        bf      .L13
        mov     #-19,r1
        mov     #14,r10
        shld    r1,r6
        mov     #-2,r1
        mov.l   @(28,r4),r0
        and     r6,r1
        bra     .L16
        mov.w   @(r0,r1),r7
.L13:
        shll8   r6
        shll    r6
        bf/s    .L14
        mov     #-27,r1
        mov     #15,r10
        shld    r1,r6
        mov     #-2,r1
        mov.l   @(32,r4),r0
        and     r6,r1
        bra     .L16
        mov.w   @(r0,r1),r7
.L14:
        shll    r6
        bf      .L15
        mov     #16,r10
        shld    r1,r6
        mov     #-2,r1
        mov.l   @(36,r4),r0
        and     r6,r1
        bra     .L16
        mov.w   @(r0,r1),r7
.L15:
        shll    r6
        mov     #17,r10
        shld    r1,r6
        mov     #-2,r1
        mov.l   @(40,r4),r0
        and     r6,r1
        mov.w   @(r0,r1),r7
.L16:
        extu.b  r7,r9
        shlr8   r7
.L17:
        mov     #1,r1
        and     r1,r6
.L18:
        mov.l   @(44,r4),r8
        ! Drop the bits that were read.
        add     r10,r13
        mov     #32,r1
        cmp/ge  r1,r13
        bf      .L19
        sub     r1,r13
        mov     r12,r11
        mov.l   @r14+,r12
        shld    r13,r11
        swap.b  r12,r12
        swap.w  r12,r12
        swap.b  r12,r12
        bt      .L20
.L19:
        shld    r10,r11
.L20:
        ! Place = zigzag[run]; value = (2 * level + 1) * quantizer * matrix / 16, made odd toward zero.
        add     r9,r8
        mov.b   @r8,r3
        mov.l   @(36,r5),r1
        shll    r7
        mov.l   r3,@(16,r5)
        add     #1,r7
        mul.l   r1,r7
        mov.l   @(32,r5),r0
        sts     macl,r7
        mov.b   @(r0,r3),r1
        extu.b  r1,r1
        mul.l   r1,r7
        mov     #-4,r1
        sts     macl,r0
        shad    r1,r0
        add     #-1,r0
        tst     r6,r6
        or      #1,r0
        bt      .L21
        neg     r0,r0
.L21:
        lds     r0,fpul
        float   fpul,fr4
        mov.l   @(28,r5),r0
        shll2   r3
        fmov.s  fr4,@(r0,r3)
        shlr2   r3
        bra     _mpvabdec_IntraAc
        mov.l   @(48,r5),r2

! The other coefficients of both kinds of block, up to the end-of-block code. Returns 0 when the last
! coefficient is also the first one, so that the caller can use the fast transform.
_mpvabdec_IntraAc:
        tst     r13,r13
        bt/s    .L22
        mov     r11,r6
        mov     r13,r1
        add     #-32,r1
        mov     r12,r0
        shld    r1,r0
        or      r0,r6
.L22:
        shll    r6
        bf      .L24
        ! The code 10 ends the block, and 11 is run 0 and level 1.
        shll    r6
        bt      .L23
        mov     #-1,r9
        bra     .L36
        mov     #2,r10
.L23:
        mov     #3,r10
        shll    r6
        mov     #0,r9
        mov     #1,r7
        bra     .L36
        movt    r6
.L24:
        ! The same choice of tables as for the first coefficient.
        mov     r6,r7
        shlr16  r7
        shlr8   r7
        mov     #7,r1
        cmp/hi  r1,r7
        bf      .L28
        shlr    r7
        mov.l   @(16,r4),r0
        shll2   r7
        mov.l   @(r0,r7),r7
        extu.b  r7,r9
        mov     #64,r1
        cmp/eq  r1,r9
        bt      .L25
        mov     r7,r10
        shlr16  r10
        shlr8   r7
        mov     r10,r1
        add     #-33,r1
        exts.b  r7,r7
        bra     .L35
        shld    r1,r6
.L25:
        ! Escape, as above.
        mov     #-11,r1
        mov     r6,r7
        mov     #20,r10
        shld    r1,r7
        extu.w  r7,r7
        shlr2   r7
        mov     r7,r9
        shlr8   r9
        exts.b  r7,r0
        tst     #127,r0
        bf      .L26
        mov     #-5,r1
        shll    r0
        add     #8,r10
        shld    r1,r6
        extu.b  r6,r6
        or      r6,r0
.L26:
        mov     #0,r1
        cmp/gt  r0,r1
        bf      .L27
        neg     r0,r0
.L27:
        movt    r6
        bra     .L36
        mov     r0,r7
.L28:
        rotcr   r7
        rotcr   r7
        rotcr   r7
        bf      .L29
        mov     #-22,r1
        mov     #11,r10
        shld    r1,r6
        mov     #-2,r1
        mov.l   @(20,r4),r0
        and     r6,r1
        bra     .L34
        mov.w   @(r0,r1),r7
.L29:
        shll    r7
        bf      .L30
        mov     #-20,r1
        mov     #13,r10
        shld    r1,r6
        mov     #-2,r1
        mov.l   @(24,r4),r0
        and     r6,r1
        bra     .L34
        mov.w   @(r0,r1),r7
.L30:
        shll    r7
        bf      .L31
        mov     #-19,r1
        mov     #14,r10
        shld    r1,r6
        mov     #-2,r1
        mov.l   @(28,r4),r0
        and     r6,r1
        bra     .L34
        mov.w   @(r0,r1),r7
.L31:
        shll8   r6
        shll    r6
        bf/s    .L32
        mov     #-27,r1
        mov     #15,r10
        shld    r1,r6
        mov     #-2,r1
        mov.l   @(32,r4),r0
        and     r6,r1
        bra     .L34
        mov.w   @(r0,r1),r7
.L32:
        shll    r6
        bf      .L33
        mov     #16,r10
        shld    r1,r6
        mov     #-2,r1
        mov.l   @(36,r4),r0
        and     r6,r1
        bra     .L34
        mov.w   @(r0,r1),r7
.L33:
        shll    r6
        mov     #17,r10
        shld    r1,r6
        mov     #-2,r1
        mov.l   @(40,r4),r0
        and     r6,r1
        mov.w   @(r0,r1),r7
.L34:
        extu.b  r7,r9
        shlr8   r7
.L35:
        mov     #1,r1
        and     r1,r6
.L36:
        ! Drop the bits that were read.
        add     r10,r13
        mov     #32,r1
        cmp/ge  r1,r13
        bf      .L37
        sub     r1,r13
        mov     r12,r11
        mov.l   @r14+,r12
        shld    r13,r11
        swap.b  r12,r12
        swap.w  r12,r12
        swap.b  r12,r12
        bt      .L38
.L37:
        shld    r10,r11
.L38:
        ! A run of -1 ends the block.
        add     #1,r9
        mov.l   @(36,r5),r1
        tst     r9,r9
        add     r9,r8
        bt      .L40
        shll    r7
        mov.l   @(32,r5),r0
        add     r2,r7
        mov.b   @r8,r3
        mul.l   r1,r7
        mov.b   @(r0,r3),r1
        sts     macl,r7
        extu.b  r1,r1
        mul.l   r1,r7
        mov     #-4,r1
        sts     macl,r0
        shad    r1,r0
        add     #-1,r0
        tst     r6,r6
        or      #1,r0
        bt      .L39
        neg     r0,r0
.L39:
        lds     r0,fpul
        float   fpul,fr4
        mov.l   @(28,r5),r0
        shll2   r3
        fmov.s  fr4,@(r0,r3)
        bra     _mpvabdec_IntraAc
        shlr2   r3
.L40:
        ! End of block: write the stream state back.
        mov.l   r11,@(0,r4)
        mov.l   r12,@(4,r4)
        mov.l   r13,@(8,r4)
        mov.l   r14,@(12,r4)
        mov.l   @(16,r5),r1
        cmp/eq  r1,r3
        bt      .L41
        neg     r3,r3
.L41:
        mov     r3,r0
        mov.l   @r15+,r8
        mov.l   @r15+,r9
        mov.l   @r15+,r10
        mov.l   @r15+,r11
        mov.l   @r15+,r12
        mov.l   @r15+,r13
        rts
        mov.l   @r15+,r14
        nop

! r4 coefficients: clears six blocks, 64 floats each.
_MPVABDEC_EraseBlock6:
        mov     #6,r1
        fldi0   fr4
        mov     r1,r2
        shll8   r1
        fldi0   fr5
        add     r4,r1
        fschg
.L42:
        fmov    dr4,@-r1
        fmov    dr4,@-r1
        fmov    dr4,@-r1
        fmov    dr4,@-r1
        fmov    dr4,@-r1
        fmov    dr4,@-r1
        fmov    dr4,@-r1
        fmov    dr4,@-r1
        fmov    dr4,@-r1
        fmov    dr4,@-r1
        fmov    dr4,@-r1
        fmov    dr4,@-r1
        fmov    dr4,@-r1
        fmov    dr4,@-r1
        fmov    dr4,@-r1
        fmov    dr4,@-r1
        fmov    dr4,@-r1
        fmov    dr4,@-r1
        fmov    dr4,@-r1
        fmov    dr4,@-r1
        fmov    dr4,@-r1
        fmov    dr4,@-r1
        fmov    dr4,@-r1
        fmov    dr4,@-r1
        fmov    dr4,@-r1
        fmov    dr4,@-r1
        fmov    dr4,@-r1
        fmov    dr4,@-r1
        fmov    dr4,@-r1
        dt      r2
        fmov    dr4,@-r1
        fmov    dr4,@-r1
        bf/s    .L42
        fmov    dr4,@-r1
        rts
        fschg
