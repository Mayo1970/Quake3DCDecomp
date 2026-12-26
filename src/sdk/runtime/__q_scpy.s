! sh4nlfzn __q_scpy (hand-written): strcpy for long-aligned strings.
        .text
        .global __quick_strcpy
        .global _quick_strcpy1

__quick_strcpy:
        mov.l   r3,@-r15
        mov.l   r4,@-r15
_quick_strcpy1:
        mov.l   r5,@-r15
        mov.l   r6,@-r15
        mov     r0,r3
        mov.l   @r1+,r4
        mov     #0,r6
.L531a:
        cmp/str r4,r6
        bt      .L5348
        mov.l   @r1+,r5
        mov.l   r4,@r0
        cmp/str r5,r6
        bt      .L533e
        mov.l   @r1+,r4
        mov.l   r5,@(4,r0)
        cmp/str r4,r6
        bt      .L5342
        mov.l   @r1+,r5
        mov.l   r4,@(8,r0)
        cmp/str r5,r6
        bt      .L5346
        mov.l   @r1+,r4
        mov.l   r5,@(12,r0)
        bra     .L531a
        add     #16,r0
.L533e:
        bra     .L5348
        add     #4,r0
.L5342:
        bra     .L5348
        add     #8,r0
.L5346:
        add     #12,r0
.L5348:
        add     #-4,r1
        mov     r0,r6
        mov.b   @r1+,r0
        cmp/eq  #0,r0
        mov.b   r0,@r6
        bt      .L5368
        mov.b   @r1+,r0
        cmp/eq  #0,r0
        mov.b   r0,@(1,r6)
        bt      .L5368
        mov.b   @r1+,r0
        cmp/eq  #0,r0
        mov.b   r0,@(2,r6)
        bt      .L5368
        mov.b   @r1+,r0
        mov.b   r0,@(3,r6)
.L5368:
        mov.l   @r15+,r6
        mov     r3,r0
        mov.l   @r15+,r5
        mov.l   @r15+,r4
        rts
        mov.l   @r15+,r3
