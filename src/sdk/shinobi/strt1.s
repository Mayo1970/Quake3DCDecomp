! Shinobi strt1 (hand-written; SA2 and JSR keep strt1.src): the program entry.
! Invalidates the instruction cache through CCR, then jumps to _INIT.
        .text
        .global __START_SYS

__START_SYS:
        nop
        nop
        nop
        nop
        nop
        nop
        mov.l   .Lccr,r0
        mov.l   @r0,r1
        mov.l   .Lkeep,r2
        and     r2,r1
        mov.w   .Lici,r2
        or      r2,r1
        mov.l   r1,@r0
        mov.l   .Linit,r0
        jmp     @r0
        nop
! CCR.ICI: invalidate the instruction cache.
.Lici:  .short  0x0800
        .p2align 2,0
.Lccr:
        .long   0xff00001c
.Lkeep:
        .long   0x000089af
.Linit:
        .long   __INIT
