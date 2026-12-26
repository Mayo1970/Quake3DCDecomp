! Shinobi sybtfl: flash ROM calls through the boot ROM vector at 0x8c0000b8; r7 picks the call.
        .text
        .global _syBtFlGetInfo
        .global _syBtFlRead
        .global _syBtFlWrite
        .global _syBtFlDeleteSct

_syBtFlGetInfo:
        mov.l   1f,r7
        mov.l   2f,r0
        mov.l   @r0,r0
        jmp     @r0
        nop
        .p2align 2,0
1:      .long   0
2:      .long   0x8c0000b8

_syBtFlRead:
        mov.l   1f,r7
        mov.l   2f,r0
        mov.l   @r0,r0
        jmp     @r0
        nop
        .p2align 2,0
1:      .long   1
2:      .long   0x8c0000b8

_syBtFlWrite:
        mov.l   1f,r7
        mov.l   2f,r0
        mov.l   @r0,r0
        jmp     @r0
        nop
        .p2align 2,0
1:      .long   2
2:      .long   0x8c0000b8

_syBtFlDeleteSct:
        mov.l   1f,r7
        mov.l   2f,r0
        mov.l   @r0,r0
        jmp     @r0
        nop
        .p2align 2,0
1:      .long   3
2:      .long   0x8c0000b8
