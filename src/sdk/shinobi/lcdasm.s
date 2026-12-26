! Shinobi lcdasm: pack a 48x32 one-byte-per-pixel image (bit 3 set = dot on) into the
! 192-byte VMS LCD bitmap, r4 destination, r5 source; the flip variants mirror it.
        .text
        .global _pdVmsLcdBltAsmFlipV
        .global _pdVmsLcdBltAsmFlipH
        .global _pdVmsLcdBltAsmFlipHV
        .global _pdVmsLcdBltAsm

_pdVmsLcdBltAsmFlipV:
        mov.w   .Lv_end,r1
        mov     #32,r2
        add     r1,r4
.Lv_row:
        mov     #6,r3
.Lv_byte:
        mov     #0,r6
        mov.w   .Lv_msb,r1
        mov     #8,r7
.Lv_bit:
        mov.b   @r5+,r0
        tst     #8,r0
        bt      .Lv_off
        or      r1,r6
.Lv_off:
        shlr    r1
        dt      r7
        bf      .Lv_bit
        mov.b   r6,@r4
        add     #1,r4
        dt      r3
        bf      .Lv_byte
        dt      r2
        bf/s    .Lv_row
        add     #-12,r4
        rts
        nop
.Lv_end: .short 186
.Lv_msb: .short 0x80

_pdVmsLcdBltAsmFlipH:
        mov     #32,r2
        add     #5,r4
.Lh_row:
        mov     #6,r3
.Lh_byte:
        mov     #0,r6
        mov     #1,r1
        mov     #8,r7
.Lh_bit:
        mov.b   @r5+,r0
        tst     #8,r0
        bt      .Lh_off
        or      r1,r6
.Lh_off:
        shll    r1
        dt      r7
        bf      .Lh_bit
        mov.b   r6,@r4
        add     #-1,r4
        dt      r3
        bf      .Lh_byte
        dt      r2
        bf/s    .Lh_row
        add     #12,r4
        rts
        nop

_pdVmsLcdBltAsmFlipHV:
        mov.w   .Lhv_size,r1
        mov     #32,r2
        add     r1,r4
.Lhv_row:
        mov     #6,r3
.Lhv_byte:
        mov     #0,r6
        mov     #1,r1
        mov     #8,r7
.Lhv_bit:
        mov.b   @r5+,r0
        tst     #8,r0
        bt      .Lhv_off
        or      r1,r6
.Lhv_off:
        dt      r7
        bf/s    .Lhv_bit
        shll    r1
        mov.b   r6,@-r4
        dt      r3
        bf      .Lhv_byte
        dt      r2
        bf      .Lhv_row
        rts
        nop
.Lhv_size: .short 192

_pdVmsLcdBltAsm:
        mov.w   .Ln_size,r3
.Ln_byte:
        mov     #0,r6
        mov.w   .Ln_msb,r1
        mov     #8,r7
.Ln_bit:
        mov.b   @r5+,r0
        tst     #8,r0
        bt      .Ln_off
        or      r1,r6
.Ln_off:
        shlr    r1
        dt      r7
        bf      .Ln_bit
        mov.b   r6,@r4
        dt      r3
        bf/s    .Ln_byte
        add     #1,r4
        rts
        nop
.Ln_size: .short 192
.Ln_msb: .short 0x80
