! CRI MPV: copies one block of a skipped macroblock (hand-written; SA2 keeps mpvacmc5.src).
        .text
        .global _MPVACMC_PpicSkipBlk

! r4 motion copy, r5 block. Sends 8 rows of the source to the store queue and to the block; returns the queue.
_MPVACMC_PpicSkipBlk:
        mov.l   @(36,r4),r2
        fschg
        mov.l   @(28,r4),r3
        mov.l   @(20,r4),r0
        ! Four rows. The block is filled backwards, so that the stores can use a predecrement.
        fmov    @r2,dr0
        add     r3,r2
        fmov    @r2,dr2
        add     r3,r2
        fmov    @r2,dr4
        add     r3,r2
        fmov    @r2,dr6
        add     r3,r2
        fmov    dr0,@r0
        add     #8,r0
        fmov    dr2,@r0
        add     #8,r0
        fmov    dr4,@r0
        add     #8,r0
        fmov    dr6,@r0
        add     #24,r5
        pref    @r0
        add     #8,r0
        fmov    dr6,@r5
        fmov    dr4,@-r5
        fmov    dr2,@-r5
        fmov    dr0,@-r5
        fmov    @r2,dr0
        add     r3,r2
        fmov    @r2,dr2
        add     r3,r2
        fmov    @r2,dr4
        add     r3,r2
        fmov    @r2,dr6
        fmov    dr0,@r0
        add     #8,r0
        fmov    dr2,@r0
        add     #8,r0
        fmov    dr4,@r0
        add     #8,r0
        fmov    dr6,@r0
        add     #56,r5
        pref    @r0
        fmov    dr6,@r5
        add     #8,r0
        fmov    dr4,@-r5
        fmov    dr2,@-r5
        fmov    dr0,@-r5
        rts
        fschg
