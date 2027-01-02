! SH-4 vector and matrix helpers: XMTRX loads (FRCHG/FSCHG), FIPR/FTRV math, a sized copy
! and a store-queue display list copy. dcgl_xmtrxValid is cleared after each XMTRX change.
        .text
        .global _DC_LoadXMTRX
        .global _DC_StoreXMTRX
        .global _DC_MultXMTRX
        .global _DC_MultMatrixAligned
        .global _myGlMultMatrix
        .global _VectorNormalize
        .global _VectorNormalize2
        .global _VectorLength
        .global _CrossProduct
        .global _MatrixMultiply
        .global _BoxOnPlaneSide
        .global _Com_Memcpy
        .global _DC_CopyStripToSQ

! r4 matrix: load 16 floats into XMTRX
_DC_LoadXMTRX:
        frchg
        fschg
        fmov    @r4+,dr0
        fmov    @r4+,dr2
        fmov    @r4+,dr4
        fmov    @r4+,dr6
        fmov    @r4+,dr8
        fmov    @r4+,dr10
        fmov    @r4+,dr12
        fmov    @r4,dr14
        frchg
        fschg
        mov.l   .Lflag1,r0
        mov     #0,r4
        rts
        mov.l   r4,@r0
.Lflag1:
        .long   _dcgl_xmtrxValid
        nop

! r4 matrix: store XMTRX
_DC_StoreXMTRX:
        frchg
        fschg
        add     #64,r4
        fmov    dr14,@-r4
        fmov    dr12,@-r4
        fmov    dr10,@-r4
        fmov    dr8,@-r4
        fmov    dr6,@-r4
        fmov    dr4,@-r4
        fmov    dr2,@-r4
        fmov    dr0,@-r4
        fschg
        rts
        frchg

! r4 matrix: XMTRX = XMTRX * r4
_DC_MultXMTRX:
        fmov    fr12,@-r15
        fmov    fr13,@-r15
        fmov    fr14,@-r15
        fmov    fr15,@-r15
        fschg
        fmov    @r4+,dr0
        fmov    @r4+,dr2
        fmov    @r4+,dr4
        fmov    @r4+,dr6
        fmov    @r4+,dr8
        fmov    @r4+,dr10
        fmov    @r4+,dr12
        fmov    @r4,dr14
        fschg
        frchg
        ftrv    xmtrx,fv0
        ftrv    xmtrx,fv4
        ftrv    xmtrx,fv8
        ftrv    xmtrx,fv12
        frchg
        mov.l   .Lflag2,r0
        mov     #0,r4
        mov.l   r4,@r0
        fmov    @r15+,fr15
        fmov    @r15+,fr14
        fmov    @r15+,fr13
        rts
        fmov    @r15+,fr12
        .p2align 2,0
.Lflag2:
        .long   _dcgl_xmtrxValid

! r6 = r4 * r5 with r5 kept in XMTRX
_DC_MultMatrixAligned:
        fmov    fr12,@-r15
        fmov    fr13,@-r15
        fmov    fr14,@-r15
        fmov    fr15,@-r15
        fschg
        fmov    @r5+,dr0
        fmov    @r5+,dr2
        fmov    @r5+,dr4
        fmov    @r5+,dr6
        fmov    @r5+,dr8
        fmov    @r5+,dr10
        fmov    @r5+,dr12
        fmov    @r5,dr14
        frchg
        fmov    @r4+,dr0
        fmov    @r4+,dr2
        fmov    @r4+,dr4
        fmov    @r4+,dr6
        fmov    @r4+,dr8
        fmov    @r4+,dr10
        fmov    @r4+,dr12
        fmov    @r4,dr14
        ftrv    xmtrx,fv0
        ftrv    xmtrx,fv4
        ftrv    xmtrx,fv8
        ftrv    xmtrx,fv12
        add     #64,r6
        fmov    dr14,@-r6
        fmov    dr12,@-r6
        fmov    dr10,@-r6
        fmov    dr8,@-r6
        fmov    dr6,@-r6
        fmov    dr4,@-r6
        fmov    dr2,@-r6
        fmov    dr0,@-r6
        frchg
        fschg
        mov.l   .Lflag3,r0
        mov     #0,r4
        mov.l   r4,@r0
        fmov    @r15+,fr15
        fmov    @r15+,fr14
        fmov    @r15+,fr13
        rts
        fmov    @r15+,fr12
        .p2align 2,0
.Lflag3:
        .long   _dcgl_xmtrxValid

! the same product with single moves
_myGlMultMatrix:
        fmov    fr12,@-r15
        fmov    fr13,@-r15
        fmov    fr14,@-r15
        fmov    fr15,@-r15
        fmov    @r5+,fr0
        fmov    @r5+,fr1
        fmov    @r5+,fr2
        fmov    @r5+,fr3
        fmov    @r5+,fr4
        fmov    @r5+,fr5
        fmov    @r5+,fr6
        fmov    @r5+,fr7
        fmov    @r5+,fr8
        fmov    @r5+,fr9
        fmov    @r5+,fr10
        fmov    @r5+,fr11
        fmov    @r5+,fr12
        fmov    @r5+,fr13
        fmov    @r5+,fr14
        fmov    @r5,fr15
        frchg
        fmov    @r4+,fr0
        fmov    @r4+,fr1
        fmov    @r4+,fr2
        fmov    @r4+,fr3
        fmov    @r4+,fr4
        fmov    @r4+,fr5
        fmov    @r4+,fr6
        fmov    @r4+,fr7
        fmov    @r4+,fr8
        fmov    @r4+,fr9
        fmov    @r4+,fr10
        fmov    @r4+,fr11
        fmov    @r4+,fr12
        fmov    @r4+,fr13
        fmov    @r4+,fr14
        fmov    @r4,fr15
        ftrv    xmtrx,fv0
        ftrv    xmtrx,fv4
        ftrv    xmtrx,fv8
        ftrv    xmtrx,fv12
        add     #64,r6
        fmov    fr15,@-r6
        fmov    fr14,@-r6
        fmov    fr13,@-r6
        fmov    fr12,@-r6
        fmov    fr11,@-r6
        fmov    fr10,@-r6
        fmov    fr9,@-r6
        fmov    fr8,@-r6
        fmov    fr7,@-r6
        fmov    fr6,@-r6
        fmov    fr5,@-r6
        fmov    fr4,@-r6
        fmov    fr3,@-r6
        fmov    fr2,@-r6
        fmov    fr1,@-r6
        fmov    fr0,@-r6
        frchg
        mov.l   .Lflag4,r0
        mov     #0,r4
        mov.l   r4,@r0
        fmov    @r15+,fr15
        fmov    @r15+,fr14
        fmov    @r15+,fr13
        rts
        fmov    @r15+,fr12
        .p2align 2,0
.Lflag4:
        .long   _dcgl_xmtrxValid

! r4 vec3 in place; returns the old length
_VectorNormalize:
        fmov    @r4+,fr0
        fmov    @r4+,fr1
        fmov    @r4+,fr2
        fldi0   fr3
        fmov    fr0,fr4
        fmov    fr1,fr5
        fmov    fr2,fr6
        fmov    fr3,fr7
        fipr    fv4,fv0
        fsqrt   fr3
        fcmp/eq fr3,fr7
        bt/s    .Lvn_ret
        fldi1   fr4
        fdiv    fr3,fr4
        fmul    fr4,fr0
        fmul    fr4,fr1
        fmul    fr4,fr2
        fmov    fr2,@-r4
        fmov    fr1,@-r4
        fmov    fr0,@-r4
.Lvn_ret:
        rts
        fmov    fr3,fr0

! r4 in, r5 out; a zero vector clears r5 with 16-bit stores
_VectorNormalize2:
        fmov    @r4+,fr0
        fmov    @r4+,fr1
        fmov    @r4,fr2
        fldi0   fr3
        fmov    fr0,fr4
        fmov    fr1,fr5
        fmov    fr2,fr6
        fmov    fr3,fr7
        fipr    fv4,fv0
        fsqrt   fr3
        fcmp/eq fr3,fr7
        bt/s    .Lvn2_zero
        fldi1   fr4
        fdiv    fr3,fr4
        fmul    fr4,fr0
        fmul    fr4,fr1
        fmul    fr4,fr2
        add     #12,r5
        fmov    fr2,@-r5
        fmov    fr1,@-r5
        fmov    fr0,@-r5
        rts
        fmov    fr3,fr0
.Lvn2_zero:
        mov     #0,r0
        add     #12,r5
        mov.w   r0,@-r5
        mov.w   r0,@-r5
        mov.w   r0,@-r5
        rts
        fldi0   fr0

_VectorLength:
        fmov    @r4+,fr0
        fmov    @r4+,fr1
        fmov    @r4,fr2
        fldi0   fr3
        fmov    fr0,fr4
        fmov    fr1,fr5
        fmov    fr2,fr6
        fmov    fr3,fr7
        fipr    fv4,fv0
        fsqrt   fr3
        rts
        fmov    fr3,fr0

_CrossProduct:
        fmov    @r4+,fr0
        fmov    @r4+,fr1
        fmov    @r4,fr2
        fmov    fr0,fr3
        fmov    fr1,fr4
        fmov    fr2,fr5
        fmov    @r5+,fr6
        fmov    @r5+,fr7
        fmov    @r5,fr8
        fmul    fr7,fr0
        fmul    fr8,fr3
        fmul    fr6,fr4
        fmul    fr7,fr5
        fmul    fr8,fr1
        fmul    fr6,fr2
        fsub    fr5,fr1
        fsub    fr3,fr2
        fsub    fr4,fr0
        add     #12,r6
        fmov    fr0,@-r6
        fmov    fr2,@-r6
        rts
        fmov    fr1,@-r6

! 3x3 product through XMTRX; the w terms are zero
_MatrixMultiply:
        frchg
        fmov    @r5+,fr0
        fmov    @r5+,fr1
        fmov    @r5+,fr2
        fmov    @r5+,fr4
        fmov    @r5+,fr5
        fmov    @r5+,fr6
        fmov    @r5+,fr8
        fmov    @r5+,fr9
        fmov    @r5,fr10
        frchg
        fmov    @r4+,fr0
        fmov    @r4+,fr1
        fmov    @r4+,fr2
        fmov    @r4+,fr4
        fmov    @r4+,fr5
        fmov    @r4+,fr6
        fmov    @r4+,fr8
        fmov    @r4+,fr9
        fmov    @r4,fr10
        fldi0   fr3
        fldi0   fr7
        fldi0   fr11
        ftrv    xmtrx,fv0
        ftrv    xmtrx,fv4
        ftrv    xmtrx,fv8
        add     #36,r6
        fmov    fr10,@-r6
        fmov    fr9,@-r6
        fmov    fr8,@-r6
        fmov    fr6,@-r6
        fmov    fr5,@-r6
        fmov    fr4,@-r6
        fmov    fr2,@-r6
        fmov    fr1,@-r6
        fmov    fr0,@-r6
        mov.l   .Lflag5,r0
        mov     #0,r4
        rts
        mov.l   r4,@r0
        .p2align 2,0
.Lflag5:
        .long   _dcgl_xmtrxValid

! r4 emins, r5 emaxs, r6 plane; the signbits pick which corner goes to fv4 and fv8
_BoxOnPlaneSide:
        fmov    @r6+,fr0
        fmov    @r6+,fr1
        fmov    @r6+,fr2
        fmov    @r6+,fr3
        fldi0   fr7
        fldi0   fr11
        mov.l   @r6,r0
        shlr8   r0
        and     #7,r0
        shll2   r0
        mov     r0,r7
        mova    .Lbops_tab,r0
        mov.l   @(r0,r7),r0
        jmp     @r0
        nop
.Lbops0:
        fmov    @r4+,fr8
        fmov    @r4+,fr9
        fmov    @r4,fr10
        fmov    @r5+,fr4
        fmov    @r5+,fr5
        fmov    @r5,fr6
        bra     .Lbops_dot
        nop
.Lbops1:
        fmov    @r4+,fr4
        fmov    @r4+,fr9
        fmov    @r4,fr10
        fmov    @r5+,fr8
        fmov    @r5+,fr5
        fmov    @r5,fr6
        bra     .Lbops_dot
        nop
.Lbops2:
        fmov    @r4+,fr8
        fmov    @r4+,fr5
        fmov    @r4,fr10
        fmov    @r5+,fr4
        fmov    @r5+,fr9
        fmov    @r5,fr6
        bra     .Lbops_dot
        nop
.Lbops3:
        fmov    @r4+,fr4
        fmov    @r4+,fr5
        fmov    @r4,fr10
        fmov    @r5+,fr8
        fmov    @r5+,fr9
        fmov    @r5,fr6
        bra     .Lbops_dot
        nop
.Lbops4:
        fmov    @r4+,fr8
        fmov    @r4+,fr9
        fmov    @r4,fr6
        fmov    @r5+,fr4
        fmov    @r5+,fr5
        fmov    @r5,fr10
        bra     .Lbops_dot
        nop
.Lbops5:
        fmov    @r4+,fr4
        fmov    @r4+,fr9
        fmov    @r4,fr6
        fmov    @r5+,fr8
        fmov    @r5+,fr5
        fmov    @r5,fr10
        bra     .Lbops_dot
        nop
.Lbops6:
        fmov    @r4+,fr8
        fmov    @r4+,fr5
        fmov    @r4,fr6
        fmov    @r5+,fr4
        fmov    @r5+,fr9
        fmov    @r5,fr10
        bra     .Lbops_dot
        nop
.Lbops7:
        fmov    @r4+,fr4
        fmov    @r4+,fr5
        fmov    @r4,fr6
        fmov    @r5+,fr8
        fmov    @r5+,fr9
        fmov    @r5,fr10
        bra     .Lbops_dot
        nop
.Lbops_dot:
        fipr    fv0,fv4
        fipr    fv0,fv8
        mov     #0,r7
        fcmp/gt fr7,fr3
        stc     sr,r0
        not     r0,r0
        and     #1,r0
        add     r0,r7
        fcmp/gt fr11,fr3
        stc     sr,r0
        and     #1,r0
        shal    r0
        add     r0,r7
        rts
        mov     r7,r0
.Lbops_tab:
        .long   .Lbops0
        .long   .Lbops1
        .long   .Lbops2
        .long   .Lbops3
        .long   .Lbops4
        .long   .Lbops5
        .long   .Lbops6
        .long   .Lbops7

! r4 destination, r5 source, r6 bytes; copies in the widest unit all three allow
_Com_Memcpy:
        cmp/pl  r6
        bf/s    .Lcp_ret
        mov     r4,r0
        or      r5,r0
        or      r6,r0
        tst     #7,r0
        bf      .Lcp4
        fschg
        shlr2   r6
        shlr    r6
.Lcp8_loop:
        fmov    @r5+,dr0
        dt      r6
        fmov    dr0,@r4
        bf/s    .Lcp8_loop
        add     #8,r4
        rts
        fschg
.Lcp4:
        tst     #3,r0
        bf      .Lcp2
        shlr2   r6
.Lcp4_loop:
        mov.l   @r5+,r0
        dt      r6
        mov.l   r0,@r4
        bf/s    .Lcp4_loop
        add     #4,r4
        rts
        nop
.Lcp2:
        tst     #1,r0
        bf      .Lcp1_loop
        shlr    r6
.Lcp2_loop:
        mov.w   @r5+,r0
        dt      r6
        mov.w   r0,@r4
        bf/s    .Lcp2_loop
        add     #2,r4
        rts
        nop
.Lcp1_loop:
        mov.b   @r5+,r0
        dt      r6
        mov.b   r0,@r4
        bf/s    .Lcp1_loop
        add     #1,r4
.Lcp_ret:
        rts
        nop

! r4 list of indices, r5 count: copies 32-byte vertices through store queue 0
_DC_CopyStripToSQ:
        fschg
        mov.l   .Lbuf,r6
        mov.l   @(8,r6),r1
        mov.l   @r1,r2
        mov.l   @r6,r1
        shll2   r2
        add     r1,r2
        mov.l   @r2,r1
        mov     r5,r0
        shll2   r0
        shll2   r0
        shll    r0
        add     r1,r0
        mov.l   r0,@r2
        mov     r1,r3
        shlr16  r3
        shlr8   r3
        mov.l   .Lqacr0,r0
        mov.l   r3,@r0
        mov.l   .Lqacr1,r0
        mov.l   r3,@r0
        mov.l   .Lareamask,r0
        and     r0,r1
        mov.l   .Lsqbase,r0
        or      r0,r1
        mov.l   .Lverts,r6
.Lsq_loop:
        mov.l   @r4+,r3
        mov     r3,r0
        shll8   r3
        shlr2   r3
        shll2   r0
        shll    r0
        sub     r0,r3
        add     r6,r3
        add     #24,r3
        mov.l   .Leos,r0
        dt      r5
        bt      .Lsq_last
        mov.l   .Lsqbase,r0
.Lsq_last:
        mov.l   r0,@r3
        mov     r1,r0
        fmov    @r3+,dr0
        fmov    dr0,@r1
        add     #8,r1
        fmov    @r3+,dr0
        fmov    dr0,@r1
        add     #8,r1
        fmov    @r3+,dr0
        fmov    dr0,@r1
        add     #8,r1
        fmov    @r3,dr0
        fmov    dr0,@r1
        add     #8,r1
        bf/s    .Lsq_loop
        pref    @r0
        rts
        fschg
        .p2align 2,0
.Lbuf:
        .long   _dc_vertexBuffDesc
.Lqacr0:
        .long   0xff000038
.Lqacr1:
        .long   0xff00003c
.Lareamask:
        .long   0x03ffffff
.Lsqbase:
        .long   0xe0000000
.Lverts:
        .long   _dcgl_vertexes
.Leos:
        .long   0xf0000000
