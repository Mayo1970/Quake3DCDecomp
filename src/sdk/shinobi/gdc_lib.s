! Shinobi gdc_lib: GD-ROM calls through the boot ROM vector at 0x8c0000bc.
! r7 picks the call; r6 is 0, or -1 for the two gdBt calls.
        .text
        .global _gdGdcReqCmd
        .global _gdGdcGetCmdStat
        .global _gdGdcExecServer
        .global _gdGdcInitSystem
        .global _gdGdcGetDrvStat
        .global _gdGdcG1DmaEnd
        .global _gdGdcReqDmaTrans
        .global _gdGdcCheckDmaTrans
        .global _gdGdcReadAbort
        .global _gdGdcReset
        .global _gdGdcChangeDataType
        .global _gdBtGdcReInitEntry
        .global _gdBtGdcAddDesc

_gdGdcReqCmd:
        mov     #0,r6
        mov.l   1f,r7
        mov.l   2f,r0
        mov.l   @r0,r0
        jmp     @r0
        nop
        .p2align 2,0
1:      .long   0
2:      .long   0x8c0000bc

_gdGdcGetCmdStat:
        mov     #0,r6
        mov.l   1f,r7
        mov.l   2f,r0
        mov.l   @r0,r0
        jmp     @r0
        nop
        .p2align 2,0
1:      .long   1
2:      .long   0x8c0000bc

_gdGdcExecServer:
        mov     #0,r6
        mov.l   1f,r7
        mov.l   2f,r0
        mov.l   @r0,r0
        jmp     @r0
        nop
        .p2align 2,0
1:      .long   2
2:      .long   0x8c0000bc

_gdGdcInitSystem:
        mov     #0,r6
        mov.l   1f,r7
        mov.l   2f,r0
        mov.l   @r0,r0
        jmp     @r0
        nop
        .p2align 2,0
1:      .long   3
2:      .long   0x8c0000bc

_gdGdcGetDrvStat:
        mov     #0,r6
        mov.l   1f,r7
        mov.l   2f,r0
        mov.l   @r0,r0
        jmp     @r0
        nop
        .p2align 2,0
1:      .long   4
2:      .long   0x8c0000bc

_gdGdcG1DmaEnd:
        mov     #0,r6
        mov.l   1f,r7
        mov.l   2f,r0
        mov.l   @r0,r0
        jmp     @r0
        nop
        .p2align 2,0
1:      .long   5
2:      .long   0x8c0000bc

_gdGdcReqDmaTrans:
        mov     #0,r6
        mov.l   1f,r7
        mov.l   2f,r0
        mov.l   @r0,r0
        jmp     @r0
        nop
        .p2align 2,0
1:      .long   6
2:      .long   0x8c0000bc

_gdGdcCheckDmaTrans:
        mov     #0,r6
        mov.l   1f,r7
        mov.l   2f,r0
        mov.l   @r0,r0
        jmp     @r0
        nop
        .p2align 2,0
1:      .long   7
2:      .long   0x8c0000bc

_gdGdcReadAbort:
        mov     #0,r6
        mov.l   1f,r7
        mov.l   2f,r0
        mov.l   @r0,r0
        jmp     @r0
        nop
        .p2align 2,0
1:      .long   8
2:      .long   0x8c0000bc

_gdGdcReset:
        mov     #0,r6
        mov.l   1f,r7
        mov.l   2f,r0
        mov.l   @r0,r0
        jmp     @r0
        nop
        .p2align 2,0
1:      .long   9
2:      .long   0x8c0000bc

_gdGdcChangeDataType:
        mov     #0,r6
        mov.l   1f,r7
        mov.l   2f,r0
        mov.l   @r0,r0
        jmp     @r0
        nop
        .p2align 2,0
1:      .long   10
2:      .long   0x8c0000bc

_gdBtGdcReInitEntry:
        mov     #-1,r6
        mov.l   1f,r7
        mov.l   2f,r0
        mov.l   @r0,r0
        jmp     @r0
        nop
        .p2align 2,0
1:      .long   0
2:      .long   0x8c0000bc

_gdBtGdcAddDesc:
        mov     #-1,r6
        mov.l   1f,r7
        mov.l   2f,r0
        mov.l   @r0,r0
        jmp     @r0
        nop
        .p2align 2,0
1:      .long   1
2:      .long   0x8c0000bc
