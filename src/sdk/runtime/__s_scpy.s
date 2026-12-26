! sh4nlfzn __s_scpy (hand-written): strcpy from r1 to r0 one byte at a time; long-aligned strings go
! to quick_strcpy1.
        .text
        .global __slow_strcpy

__slow_strcpy:
        mov.l   r3,@-r15
        mov.l   r4,@-r15
        mov     #3,r3
        mov     r0,r4
        and     r3,r4
        and     r1,r3
        or      r4,r3
        tst     r3,r3
        bt      .L7084
        mov     r0,r4
        mov.b   @r1+,r0
        mov     r4,r3
.L7058:
        cmp/eq  #0,r0
        mov.b   r0,@r3
        bt      .L707c
        mov.b   @r1+,r0
        cmp/eq  #0,r0
        mov.b   r0,@(1,r3)
        bt      .L707c
        mov.b   @r1+,r0
        cmp/eq  #0,r0
        mov.b   r0,@(2,r3)
        bt      .L707c
        mov.b   @r1+,r0
        cmp/eq  #0,r0
        mov.b   r0,@(3,r3)
        bt      .L707c
        mov.b   @r1+,r0
        bra     .L7058
        add     #4,r3
.L707c:
        mov     r4,r0
        mov.l   @r15+,r4
        rts
        mov.l   @r15+,r3
.L7084:
        mov.l   .L708c,r3
        jmp     @r3
        nop
        nop
.L708c:
        .long   _quick_strcpy1
