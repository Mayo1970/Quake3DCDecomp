! sh4nlfzn __q_fmvn (hand-written): Structure copy entries for even and odd long word counts; both
! jump into one unrolled copy through a table.
        .text
        .global __quick_evn_mvn
        .global __quick_odd_mvn

__quick_evn_mvn:
        mov.l   r3,@-r15
        mov.l   .L5280,r3
        mov.l   @(r0,r3),r3
        add     #-4,r0
        jmp     @r3
        mov.l   @(r0,r2),r0
__quick_odd_mvn:
        mov.l   r3,@-r15
        mov.l   .L5280,r3
        mov.l   @(r0,r3),r3
        add     #-4,r0
        jmp     @r3
        mov.l   @(r0,r2),r3
.L5280:
        .long   .L52c8
        nop
.L5286:
        mov.l   @(56,r2),r3
        mov.l   r0,@(60,r1)
.L528a:
        mov.l   @(52,r2),r0
        mov.l   r3,@(56,r1)
.L528e:
        mov.l   @(48,r2),r3
        mov.l   r0,@(52,r1)
.L5292:
        mov.l   @(44,r2),r0
        mov.l   r3,@(48,r1)
.L5296:
        mov.l   @(40,r2),r3
        mov.l   r0,@(44,r1)
.L529a:
        mov.l   @(36,r2),r0
        mov.l   r3,@(40,r1)
.L529e:
        mov.l   @(32,r2),r3
        mov.l   r0,@(36,r1)
.L52a2:
        mov.l   @(28,r2),r0
        mov.l   r3,@(32,r1)
.L52a6:
        mov.l   @(24,r2),r3
        mov.l   r0,@(28,r1)
.L52aa:
        mov.l   @(20,r2),r0
        mov.l   r3,@(24,r1)
.L52ae:
        mov.l   @(16,r2),r3
        mov.l   r0,@(20,r1)
.L52b2:
        mov.l   @(12,r2),r0
        mov.l   r3,@(16,r1)
.L52b6:
        mov.l   @(8,r2),r3
        mov.l   r0,@(12,r1)
.L52ba:
        mov.l   @(4,r2),r0
        mov.l   r3,@(8,r1)
.L52be:
        mov.l   @r2,r3
        mov.l   r0,@(4,r1)
.L52c2:
        mov.l   r3,@r1
.L52c4:
        rts
        mov.l   @r15+,r3
.L52c8:
        .long   .L52c4
.L52cc:
        .long   .L52c2
.L52d0:
        .long   .L52be
.L52d4:
        .long   .L52ba
.L52d8:
        .long   .L52b6
.L52dc:
        .long   .L52b2
.L52e0:
        .long   .L52ae
.L52e4:
        .long   .L52aa
.L52e8:
        .long   .L52a6
.L52ec:
        .long   .L52a2
.L52f0:
        .long   .L529e
.L52f4:
        .long   .L529a
.L52f8:
        .long   .L5296
.L52fc:
        .long   .L5292
.L5300:
        .long   .L528e
.L5304:
        .long   .L528a
.L5308:
        .long   .L5286
