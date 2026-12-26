! sh4nlfzn __strcmp (hand-written): strcmp: slow_strcmp1 aligns first; quick_strcmp1 compares long
! words with CMP/STR.
        .text
        .global __slow_strcmp1
        .global __quick_strcmp1

__slow_strcmp1:
        mov     r4,r0
        or      r5,r0
        tst     #3,r0
        bf      .L7104
__quick_strcmp1:
        mov.l   @r5+,r3
        mov     #0,r2
.L709c:
        mov.l   @r4+,r0
        cmp/str r2,r3
        bt      .L70ce
        cmp/eq  r0,r3
        mov.l   @r5+,r1
        bf      .L70cc
        mov.l   @r4+,r0
        cmp/str r2,r1
        bt      .L70ce
        cmp/eq  r0,r1
        mov.l   @r5+,r3
        bf      .L70cc
        mov.l   @r4+,r0
        cmp/str r2,r3
        bt      .L70ce
        cmp/eq  r0,r3
        mov.l   @r5+,r1
        bf      .L70cc
        mov.l   @r4+,r0
        cmp/str r2,r1
        bt      .L70ce
        cmp/eq  r0,r1
        mov.l   @r5+,r3
        bt      .L709c
.L70cc:
        add     #-4,r5
.L70ce:
        add     #-4,r5
        mov.b   @r5+,r1
        add     #-4,r4
        mov.b   @r4+,r0
        cmp/eq  r2,r1
        bt      .L70fa
        cmp/eq  r0,r1
        bf      .L70fa
        mov.b   @r5+,r1
        mov.b   @r4+,r0
        cmp/eq  r2,r1
        bt      .L70fa
        cmp/eq  r0,r1
        bf      .L70fa
        mov.b   @r5+,r1
        mov.b   @r4+,r0
        cmp/eq  r2,r1
        bt      .L70fa
        cmp/eq  r0,r1
        bf      .L70fa
        mov.b   @r4+,r0
        mov.b   @r5+,r1
.L70fa:
        rts
        sub     r1,r0
        rts
        sub     r3,r0
        nop
.L7104:
        mov.b   @r4+,r0
        cmp/eq  #0,r0
        mov.b   @r5+,r3
        bt      .L7134
        cmp/eq  r0,r3
        bf      .L7134
        mov.b   @r4+,r0
        mov.b   @r5+,r3
        cmp/eq  #0,r0
        bt      .L7134
        cmp/eq  r0,r3
        bf      .L7134
        mov.b   @r4+,r0
        mov.b   @r5+,r3
        cmp/eq  #0,r0
        bt      .L7134
        cmp/eq  r0,r3
        bf      .L7134
        mov.b   @r4+,r0
        mov.b   @r5+,r3
        cmp/eq  #0,r0
        bt      .L7134
        cmp/eq  r0,r3
        bt      .L7104
.L7134:
        rts
        sub     r3,r0
