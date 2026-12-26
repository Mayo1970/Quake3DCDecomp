! sh4nlfzn __s_mvn (hand-written): Structure copy of r0 bytes from r2 to r1 one byte at a time,
! unrolled by four.
        .text
        .global __slow_mvn

__slow_mvn:
        mov.l   r2,@-r15
        mov.l   r3,@-r15
        mov.l   r4,@-r15
        cmp/eq  #0,r0
        bt      .L7038
        mov     r2,r4
        add     r0,r4
.L7016:
        mov.b   @r2+,r0
        mov.b   r0,@r1
        cmp/hi  r2,r4
        bf      .L7038
        mov.b   @r2+,r0
        mov.b   r0,@(1,r1)
        cmp/hi  r2,r4
        bf      .L7038
        mov.b   @r2+,r0
        mov.b   r0,@(2,r1)
        cmp/hi  r2,r4
        bf      .L7038
        mov.b   @r2+,r0
        mov.b   r0,@(3,r1)
        cmp/hi  r2,r4
        add     #4,r1
        bt      .L7016
.L7038:
        mov.l   @r15+,r4
        mov.l   @r15+,r3
        rts
        mov.l   @r15+,r2
