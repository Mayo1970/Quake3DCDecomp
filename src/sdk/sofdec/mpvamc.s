! CRI MPV: reads one predicted block of 8 by 8 pixels (hand-written; SA2 keeps mpvamc.src). The bytes go through
! EXTU.B because the load extends the sign, and SETT with ADDC adds the 1 that rounds an average.
        .text
        .global _MPVAMC_OneRef1
        .global _MPVAMC_OneRef1Byte
        .global _MPVAMC_OneRef1Word
        .global _MPVAMC_OneRef1Long
        .global _MPVAMC_OneRefV2
        .global _MPVAMC_OneRefH2
        .global _MPVAMC_OneRef4

! r4 motion copy: a whole-pixel vector. Jumps to the copy routine for the alignment of the source.
_MPVAMC_OneRef1:
        mov.l   @(36,r4),r5
        pref    @r5
        mov     r5,r0
        and     #3,r0
        mov.l   @(32,r4),r6
        shll2   r0
        mov.l   @(r0,r4),r1
        jmp     @r1
        mov.l   @(24,r4),r4
        nop

! r4 block, r5 source, r6 pitch: reads bytes and joins the first four of each row into one store.
_MPVAMC_OneRef1Byte:
        mov.l   r14,@-r15
        add     #-8,r4
        mov.l   r13,@-r15
        mov.l   r12,@-r15
        mov.l   r11,@-r15
        add     #-7,r6
        mov.l   r9,@-r15
        mov     #8,r9
        mov.b   @r5+,r0
.L1:
        mov.b   @r5+,r1
        add     #16,r4
        mov.b   @r5+,r2
        extu.b  r0,r7
        mov.b   @r5+,r3
        shll8   r1
        mov.b   @r5+,r11
        or      r1,r7
        mov.b   @r5+,r12
        extu.b  r2,r2
        mov.b   @r5+,r13
        shll8   r3
        mov.b   @r5,r14
        add     r6,r5
        mov.b   @r5+,r0
        swap.w  r7,r7
        mov.b   r14,@-r4
        or      r3,r2
        mov.b   r13,@-r4
        xtrct   r2,r7
        mov.b   r12,@-r4
        dt      r9
        mov.b   r11,@-r4
        bf/s    .L1
        mov.l   r7,@-r4
        mov.l   @r15+,r9
        mov.l   @r15+,r11
        mov.l   @r15+,r12
        mov.l   @r15+,r13
        rts
        mov.l   @r15+,r14

! r4 block, r5 source, r6 pitch: reads words, and joins two for each store.
_MPVAMC_OneRef1Word:
        add     #-6,r6
        mov     #8,r7
        add     #-8,r4
.L2:
        mov.w   @r5+,r0
        add     #8,r4
        dt      r7
        mov.w   @r5+,r1
        shll16  r0
        mov.w   @r5+,r2
        xtrct   r1,r0
        mov.w   @r5,r3
        shll16  r2
        mov.l   r0,@(0,r4)
        xtrct   r3,r2
        mov.l   r2,@(4,r4)
        bf/s    .L2
        add     r6,r5
        rts
        nop
        nop

! r4 block, r5 source, r6 pitch: reads longwords.
_MPVAMC_OneRef1Long:
        add     #-4,r6
        mov.l   @r5+,r3
        mov.l   @r5,r7
        add     r6,r5
        mov.l   @r5+,r1
        mov.l   @r5,r2
        mov.l   r3,@r4
        add     r6,r5
        mov.l   r7,@(4,r4)
        mov.l   @r5+,r3
        mov.l   @r5,r7
        add     r6,r5
        mov.l   r1,@(8,r4)
        mov.l   r2,@(12,r4)
        mov.l   @r5+,r1
        mov.l   @r5,r2
        mov.l   r3,@(16,r4)
        add     r6,r5
        mov.l   r7,@(20,r4)
        mov.l   @r5+,r7
        mov.l   @r5,r0
        add     r6,r5
        mov.l   r1,@(24,r4)
        mov.l   r2,@(28,r4)
        mov.l   @r5+,r2
        mov.l   @r5,r3
        mov.l   r7,@(32,r4)
        add     r6,r5
        mov.l   r0,@(36,r4)
        mov.l   @r5+,r7
        mov.l   @r5,r1
        add     r6,r5
        mov.l   r2,@(40,r4)
        mov.l   r3,@(44,r4)
        mov.l   @r5+,r3
        mov.l   @r5,r5
        mov.l   r7,@(48,r4)
        mov.l   r1,@(52,r4)
        mov.l   r3,@(56,r4)
        rts
        mov.l   r5,@(60,r4)
        nop

! r4 motion copy: a half-pixel vector in Y. Averages the source and src2, one row below it.
_MPVAMC_OneRefV2:
        mov.l   r14,@-r15
        mov.l   r13,@-r15
        mov.l   @(32,r4),r14
        mov.l   @(36,r4),r6
        mov     #8,r1
        mov.l   @(40,r4),r7
        mov.l   @(24,r4),r13
        add     #-7,r14
        mov.b   @r6+,r2
        mov.b   @r7+,r3
.L3:
        sett
        extu.b  r2,r2
        mov.b   @r6+,r4
        extu.b  r3,r3
        mov.b   @r7+,r5
        addc    r3,r2
        sett
        shar    r2
        extu.b  r4,r4
        mov.b   r2,@r13
        mov.b   @r6+,r2
        extu.b  r5,r0
        mov.b   @r7+,r3
        addc    r4,r0
        sett
        shar    r0
        extu.b  r2,r2
        mov.b   r0,@(1,r13)
        mov.b   @r6+,r4
        extu.b  r3,r0
        mov.b   @r7+,r5
        addc    r2,r0
        sett
        shar    r0
        extu.b  r4,r4
        mov.b   r0,@(2,r13)
        mov.b   @r6+,r2
        extu.b  r5,r0
        mov.b   @r7+,r3
        addc    r4,r0
        sett
        shar    r0
        extu.b  r2,r2
        mov.b   r0,@(3,r13)
        mov.b   @r6+,r4
        extu.b  r3,r0
        mov.b   @r7+,r5
        addc    r2,r0
        sett
        shar    r0
        extu.b  r4,r4
        mov.b   r0,@(4,r13)
        mov.b   @r6+,r2
        extu.b  r5,r0
        mov.b   @r7+,r3
        addc    r4,r0
        sett
        shar    r0
        extu.b  r2,r2
        mov.b   r0,@(5,r13)
        mov.b   @r6,r4
        extu.b  r3,r0
        mov.b   @r7,r5
        addc    r2,r0
        sett
        shar    r0
        extu.b  r4,r4
        mov.b   r0,@(6,r13)
        extu.b  r5,r0
        add     r14,r6
        addc    r4,r0
        add     r14,r7
        mov.b   @r6+,r2
        shar    r0
        mov.b   @r7+,r3
        dt      r1
        mov.b   r0,@(7,r13)
        bf/s    .L3
        add     #8,r13
        mov.l   @r15+,r13
        rts
        mov.l   @r15+,r14

! r4 motion copy: a half-pixel vector in X. Averages each pixel and the one to its right.
_MPVAMC_OneRefH2:
        mov.l   r14,@-r15
        mov.l   r13,@-r15
        mov     #1,r7
        mov.l   @(32,r4),r14
        mov     #7,r13
        mov.l   @(24,r4),r0
        mov     #8,r1
        mov.l   @(36,r4),r6
        add     #-8,r14
        mov.l   r12,@-r15
        add     #-8,r0
        mov.l   r11,@-r15
        mov     #6,r12
        mov.l   r10,@-r15
        mov     #5,r11
        mov.l   r9,@-r15
        mov     #4,r10
        mov.l   r8,@-r15
        mov     #3,r9
        mov     #2,r8
.L4:
        mov.b   @r6+,r2
        mov.b   @r6+,r3
        add     #8,r0
        mov.b   @r6+,r4
        extu.b  r2,r2
        extu.b  r3,r3
        sett
        extu.b  r4,r4
        mov.b   @r6+,r5
        addc    r3,r2
        sett
        shar    r2
        extu.b  r5,r5
        mov.b   r2,@r0
        mov.b   @r6+,r2
        addc    r4,r3
        sett
        shar    r3
        extu.b  r2,r2
        mov.b   r3,@(r0,r7)
        mov.b   @r6+,r3
        addc    r5,r4
        sett
        shar    r4
        extu.b  r3,r3
        mov.b   r4,@(r0,r8)
        mov.b   @r6+,r4
        addc    r2,r5
        sett
        shar    r5
        extu.b  r4,r4
        mov.b   r5,@(r0,r9)
        mov.b   @r6+,r5
        addc    r3,r2
        sett
        shar    r2
        extu.b  r5,r5
        mov.b   r2,@(r0,r10)
        mov.b   @r6,r2
        addc    r4,r3
        sett
        shar    r3
        extu.b  r2,r2
        mov.b   r3,@(r0,r11)
        addc    r5,r4
        sett
        shar    r4
        addc    r2,r5
        mov.b   r4,@(r0,r12)
        shar    r5
        mov.b   r5,@(r0,r13)
        dt      r1
        bf/s    .L4
        add     r14,r6
        mov.l   @r15+,r8
        mov.l   @r15+,r9
        mov.l   @r15+,r10
        mov.l   @r15+,r11
        mov.l   @r15+,r12
        mov.l   @r15+,r13
        rts
        mov.l   @r15+,r14

! r4 motion copy: a half-pixel vector in X and Y. Averages four pixels. Each column sum (this row plus
! the next row) serves two pixels.
_MPVAMC_OneRef4:
        mov.l   r14,@-r15
        mov     #8,r1
        mov.l   @(32,r4),r14
        mov.l   r13,@-r15
        mov.l   r12,@-r15
        mov.l   r11,@-r15
        add     #-8,r14
        mov.l   @(36,r4),r6
        mov.l   @(40,r4),r7
        mov.l   @(24,r4),r13
        mov.b   @r6+,r2
        mov.b   @r7+,r3
.L5:
        extu.b  r2,r2
        mov.b   @r6+,r4
        extu.b  r3,r3
        mov.b   @r7+,r5
        add     r3,r2
        mov.b   @r6+,r11
        extu.b  r4,r4
        mov.b   @r7+,r12
        extu.b  r5,r5
        add     r5,r4
        extu.b  r11,r11
        extu.b  r12,r12
        add     r12,r11
        mov.b   @r7+,r3
        mov     r2,r0
        add     r4,r0
        mov.b   @r6+,r2
        add     #2,r0
        shlr2   r0
        extu.b  r2,r2
        mov.b   r0,@r13
        extu.b  r3,r3
        add     r3,r2
        mov.b   @r7+,r5
        mov     r4,r0
        add     r11,r0
        mov.b   @r6+,r4
        add     #2,r0
        shlr2   r0
        extu.b  r4,r4
        mov.b   r0,@(1,r13)
        extu.b  r5,r5
        add     r5,r4
        mov.b   @r7+,r12
        mov     r11,r0
        add     r2,r0
        mov.b   @r6+,r11
        add     #2,r0
        shlr2   r0
        extu.b  r11,r11
        mov.b   r0,@(2,r13)
        extu.b  r12,r12
        add     r12,r11
        mov.b   @r7+,r3
        mov     r2,r0
        add     r4,r0
        mov.b   @r6+,r2
        add     #2,r0
        shlr2   r0
        extu.b  r2,r2
        mov.b   r0,@(3,r13)
        extu.b  r3,r3
        add     r3,r2
        mov.b   @r7+,r5
        mov     r4,r0
        add     r11,r0
        mov.b   @r6+,r4
        add     #2,r0
        shlr2   r0
        extu.b  r4,r4
        mov.b   r0,@(4,r13)
        extu.b  r5,r5
        add     r5,r4
        mov.b   @r7,r12
        mov     r11,r0
        add     r2,r0
        mov.b   @r6,r11
        add     #2,r0
        shlr2   r0
        extu.b  r11,r11
        mov.b   r0,@(5,r13)
        extu.b  r12,r12
        add     r12,r11
        mov     r2,r0
        add     r4,r0
        add     #2,r0
        shlr2   r0
        mov.b   r0,@(6,r13)
        mov     r4,r0
        add     r11,r0
        add     #2,r0
        shlr2   r0
        mov.b   r0,@(7,r13)
        add     r14,r6
        mov.b   @r6+,r2
        add     r14,r7
        mov.b   @r7+,r3
        dt      r1
        bf/s    .L5
        add     #8,r13
        mov.l   @r15+,r11
        mov.l   @r15+,r12
        mov.l   @r15+,r13
        rts
        mov.l   @r15+,r14
