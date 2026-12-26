! sh4nlfzn __q_mvn (hand-written): Structure copy of r0 bytes from r2 to r1 in long words: up to 64
! bytes it jumps into an unrolled copy through a table, past that it loops.
        .text
        .global __quick_mvn

__quick_mvn:
        mov.l   r3,@-r15
        mov     #64,r3
        cmp/hs  r0,r3
        bf      .L6fe8
        mov.l   .L6f58,r3
        mov.l   @(r0,r3),r3
        jmp     @r3
        nop
.L6f58:
        .long   .L6fa4
        nop
.L6f5e:
        mov.l   @(60,r2),r0
        mov.l   r0,@(60,r1)
.L6f62:
        mov.l   @(56,r2),r0
        mov.l   r0,@(56,r1)
.L6f66:
        mov.l   @(52,r2),r0
        mov.l   r0,@(52,r1)
.L6f6a:
        mov.l   @(48,r2),r0
        mov.l   r0,@(48,r1)
.L6f6e:
        mov.l   @(44,r2),r0
        mov.l   r0,@(44,r1)
.L6f72:
        mov.l   @(40,r2),r0
        mov.l   r0,@(40,r1)
.L6f76:
        mov.l   @(36,r2),r0
        mov.l   r0,@(36,r1)
.L6f7a:
        mov.l   @(32,r2),r0
        mov.l   r0,@(32,r1)
.L6f7e:
        mov.l   @(28,r2),r0
        mov.l   r0,@(28,r1)
.L6f82:
        mov.l   @(24,r2),r0
        mov.l   r0,@(24,r1)
.L6f86:
        mov.l   @(20,r2),r0
        mov.l   r0,@(20,r1)
.L6f8a:
        mov.l   @(16,r2),r0
        mov.l   r0,@(16,r1)
.L6f8e:
        mov.l   @(12,r2),r0
        mov.l   r0,@(12,r1)
.L6f92:
        mov.l   @(8,r2),r0
        mov.l   r0,@(8,r1)
.L6f96:
        mov.l   @(4,r2),r0
        mov.l   r0,@(4,r1)
.L6f9a:
        mov.l   @r2,r0
        mov.l   r0,@r1
.L6f9e:
        rts
        mov.l   @r15+,r3
        nop
.L6fa4:
        .long   .L6f9e
.L6fa8:
        .long   .L6f9a
.L6fac:
        .long   .L6f96
.L6fb0:
        .long   .L6f92
.L6fb4:
        .long   .L6f8e
.L6fb8:
        .long   .L6f8a
.L6fbc:
        .long   .L6f86
.L6fc0:
        .long   .L6f82
.L6fc4:
        .long   .L6f7e
.L6fc8:
        .long   .L6f7a
.L6fcc:
        .long   .L6f76
.L6fd0:
        .long   .L6f72
.L6fd4:
        .long   .L6f6e
.L6fd8:
        .long   .L6f6a
.L6fdc:
        .long   .L6f66
.L6fe0:
        .long   .L6f62
.L6fe4:
        .long   .L6f5e
.L6fe8:
        mov.l   r2,@-r15
        mov     r2,r3
        add     r0,r3
.L6fee:
        mov.l   @r2+,r0
        cmp/hs  r2,r3
        bf      .L7002
        mov.l   r0,@r1
        mov.l   @r2+,r0
        cmp/hs  r2,r3
        bf      .L7002
        mov.l   r0,@(4,r1)
        bra     .L6fee
        add     #8,r1
.L7002:
        mov.l   @r15+,r2
        rts
        mov.l   @r15+,r3
