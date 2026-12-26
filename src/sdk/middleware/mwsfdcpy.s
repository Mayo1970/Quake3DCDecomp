! CRI Middleware Sofdec player: copies stream data into the decoder through the store queues.
! SHC's output, edited by hand: SHC has no FSCHG, and R11, R12 and PR are saved for nothing.
        .text
        .global _mwPlySh4CpyMem

! void mwPlySh4CpyMem(void *dst, const void *src, Sint32 size)
_mwPlySh4CpyMem:
        mov.l   r14,@-r15
        mov     r6,r14
        cmp/pl  r14
        bf      empty
        mov     #31,r6
        mov     r4,r2
        tst     r6,r2
        bf      unaligned
        mov     r5,r1
        tst     r6,r1
        bf      unaligned
        mov     r14,r6
        bra     copy_lines
        mov.l   @r15+,r14
unaligned:
        mov.l   memcpy_address,r2
        mov     r14,r6
        jmp     @r2
        mov.l   @r15+,r14
empty:
        rts
        mov.l   @r15+,r14

! Both ends are 32-byte aligned. r9 is dst, r10 is src and r8 is the old SR.
! The frame has the queue address, the lines left and the QACR value.
copy_lines:
        mov.l   r12,@-r15
        fschg                           ! fmov moves register pairs
        mov.l   r11,@-r15
        mov     #-5,r3
        mov.l   r10,@-r15
        mov.l   r9,@-r15
        mov     r5,r10
        mov.l   r8,@-r15
        mov     r4,r9
        sts.l   pr,@-r15
        add     #-12,r15
        stc     sr,r8
        shad    r3,r6
        mov.l   r6,@(4,r15)
        mov     r9,r0
        nop
        shlr16  r0
        mov.l   offset_mask,r3
        shlr8   r0
        mov.l   queue_area,r2
        and     r9,r3
        and     #28,r0
        or      r2,r3
        mov.l   r0,@(8,r15)
        mov.l   r3,@r15
        pref    @r10
        mov.l   @(4,r15),r3
        cmp/pl  r3
        bf      done
next_line:
        mov     r10,r2
        add     #32,r2
        pref    @r2
        stc     sr,r0                   ! no interrupt may use the queues now
        mov.w   imask_clear,r3
        and     r3,r0
        or      #240,r0
        ldc     r0,sr
        mov.l   @r15,r3
        fmov    @r10+,dr0
        fmov    @r10+,dr2
        fmov    @r10+,dr4
        fmov    @r10+,dr6
        fmov    dr0,@r3
        add     #8,r3
        fmov    dr2,@r3
        add     #8,r3
        fmov    dr4,@r3
        add     #8,r3
        fmov    dr6,@r3
        add     #8,r3
        ocbi    @r9                     ! drop the cached line that the queue overwrites
        mov     r9,r4
        mov.l   @(8,r15),r2
        mov.l   qacr0,r3
        mov.l   r2,@r3
        mov.l   @(8,r15),r1
        mov.l   qacr1,r2
        mov.l   r1,@r2
        mov.l   @r15,r1
        pref    @r1                     ! writes the queue out
        ldc     r8,sr
        mov.l   @r15,r0
        add     #32,r9
        add     #32,r0
        mov.l   r0,@r15
        mov.l   @(4,r15),r3
        add     #-1,r3
        cmp/pl  r3
        bt/s    next_line
        mov.l   r3,@(4,r15)
done:
        add     #12,r15
        lds.l   @r15+,pr
        mov.l   @r15+,r8
        mov.l   @r15+,r9
        mov.l   @r15+,r10
        fschg
        mov.l   @r15+,r11
        rts
        mov.l   @r15+,r12

        .p2align 2
imask_clear: .short  -241
        .p2align 2,0
memcpy_address:
        .long   _memcpy
        .long   _syCacheOCBI            ! no instruction loads it: ocbi took the place of the call
offset_mask:
        .long   0x03ffffff
queue_area:
        .long   0xe0000000
qacr0:
        .long   0xff000038
qacr1:
        .long   0xff00003c
