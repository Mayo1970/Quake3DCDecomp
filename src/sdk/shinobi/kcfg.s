! Shinobi kcfg: system configuration calls through the boot ROM vector at 0x8c0000b0; r7 picks the call.
        .text
        .global _kbCfgIni
        .global _kbCfgGetIcon
        .global _kbCfgGetId

_kbCfgIni:
        mov.l   1f,r7
        mov.l   2f,r0
        mov.l   @r0,r0
        jmp     @r0
        nop
        .p2align 2,0
1:      .long   0
2:      .long   0x8c0000b0

_kbCfgGetIcon:
        mov.l   1f,r7
        mov.l   2f,r0
        mov.l   @r0,r0
        jmp     @r0
        nop
        .p2align 2,0
1:      .long   2
2:      .long   0x8c0000b0

_kbCfgGetId:
        mov.l   1f,r7
        mov.l   2f,r0
        mov.l   @r0,r0
        jmp     @r0
        nop
        .p2align 2,0
1:      .long   3
2:      .long   0x8c0000b0
