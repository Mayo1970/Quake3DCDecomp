/* CRI ADXF cache control: a copy of an older Shinobi syCache. The assembly helpers are #pragma inline_asm, as there. */
typedef short Sint16;
typedef unsigned short Uint16;
typedef unsigned long Uint32;

#define get_imask _builtin_get_imask
#define set_imask _builtin_set_imask
#define CCR (*(Uint32 *)0xff00001c)
#define CCR_OCI 0x008
#define CCR_ICI 0x800
/* tag and state word of operand cache entry i; writing 0 purges the entry */
#define OC_ENTRY(i) (*(Uint32 *)(0xf4000000 | ((i) << 5)))

#ifdef __GNUC__
/* The host cannot run SH-4 assembly; the helpers do nothing there. */
#define enter_p2() ((void)0)
#define eight_nops() ((void)0)
#define ocbi_lines(a, n) ((void)(a), (void)(n))
#define ocbi_low(a, b, r) ((void)(a), (void)(b), (void)(r))
#define ocbi_high_ix(a, b, r) ((void)(a), (void)(b), (void)(r))
#define ocbi_high(a, b, r) ((void)(a), (void)(b), (void)(r))
#else
/* go on at the uncached (P2) address of the next instruction */
#pragma inline_asm(enter_p2)
static void enter_p2(void)
{
        MOVA        ?uncached,R0
        MOV.L       ?p2,R1
        OR          R0,R1
        JMP         @R1
        NOP
        .ALIGN      4
?p2:
        .DATA.L     2684354560  ; 0xA0000000
?uncached:
}

/* after a write to a cache array, run at least eight instructions before branching to cached code */
#pragma inline_asm(eight_nops)
static void eight_nops(void)
{
        NOP
        NOP
        NOP
        NOP
        NOP
        NOP
        NOP
        NOP
}

/* invalidate: the size bytes at address, line by line */
#pragma inline_asm(ocbi_lines)
static void ocbi_lines(Uint32 address, Uint32 size)
{
        ADD         #31,R5
        SHLR2       R5
        SHLR2       R5
        SHLR        R5
?line:
        OCBI        @R4
        DT          R5
        BF/S        ?line
        ADD         #32,R4
}

/* invalidate: the lines from first to last that the cache holds in entries 0 to 255; with ram set, stop after
   entry 127, since entries 128 to 255 are RAM */
#pragma inline_asm(ocbi_low)
static void ocbi_low(Uint32 first, Uint32 last, int ram)
{
        MOV.L       R10,@-R15
        MOV.L       R9,@-R15
        MOV.L       R8,@-R15
        MOV.L       #0,R0
        MOV.L       #4093640704,R8  ; 0xF4000000
        MOV.L       #536869888,R9  ; 0x1FFFFC00
        MOV.L       #8191,R10  ; 0x00001FFF
        MOV.L       #8192,R2  ; 0x00002000
        MOV.L       #4064,R3  ; 0x00000FE0
        BRA         ?test
        NOP
?entry:
        MOV         R0,R1
        OR          R8,R1
        MOV.L       @R1,R1
        AND         R9,R1
        OR          R0,R1
        CMP/HI      R1,R4
        BT          ?next
        CMP/HI      R5,R1
        BT          ?next
        OCBI        @R1
?next:
        TST         R6,R6
        BT          ?step
        CMP/EQ      R0,R3
        BT          ?done
?step:
        ADD         #32,R0
?test:
        CMP/HI      R0,R2
        BT          ?entry
?done:
        MOV.L       @R15+,R8
        MOV.L       @R15+,R9
        MOV.L       @R15+,R10
}

/* Entries 256 to 511 in index mode; with ram set, stop after entry 383. The OR of R12 relies on the caller
   keeping last there; the later syCache does not have it. */
#pragma inline_asm(ocbi_high_ix)
static void ocbi_high_ix(Uint32 first, Uint32 last, int ram)
{
        MOV.L       R11,@-R15
        MOV.L       R10,@-R15
        MOV.L       R9,@-R15
        MOV.L       R8,@-R15
        MOV.L       #8192,R0  ; 0x00002000
        MOV.L       #4093640704,R8  ; 0xF4000000
        MOV.L       #536869888,R9  ; 0x1FFFFC00
        MOV.L       #8191,R10  ; 0x00001FFF
        MOV.L       #16384,R2  ; 0x00004000
        MOV.L       #12256,R3  ; 0x00002FE0
        BRA         ?test
        NOP
?entry:
        MOV         R0,R1
        OR          R8,R1
        MOV.L       @R1,R1
        AND         R9,R1
        OR          R0,R1
        MOV         R0,R11
        AND         R10,R11
        OR          R11,R1
        OR          R12,R1
        CMP/HI      R1,R4
        BT          ?next
        CMP/HI      R5,R1
        BT          ?next
        OCBI        @R1
?next:
        TST         R6,R6
        BT          ?step
        CMP/EQ      R0,R3
        BT          ?done
?step:
        ADD         #32,R0
?test:
        CMP/HI      R0,R2
        BT          ?entry
?done:
        MOV.L       @R15+,R8
        MOV.L       @R15+,R9
        MOV.L       @R15+,R10
        MOV.L       @R15+,R11
}

/* entries 256 to 511 with index mode off; with ram set, stop after entry 383 */
#pragma inline_asm(ocbi_high)
static void ocbi_high(Uint32 first, Uint32 last, int ram)
{
        MOV.L       R11,@-R15
        MOV.L       R10,@-R15
        MOV.L       R9,@-R15
        MOV.L       R8,@-R15
        MOV.L       #8192,R0  ; 0x00002000
        MOV.L       #4093640704,R8  ; 0xF4000000
        MOV.L       #536869888,R9  ; 0x1FFFFC00
        MOV.L       #8191,R10  ; 0x00001FFF
        MOV.L       #16384,R2  ; 0x00004000
        MOV.L       #12256,R3  ; 0x00002FE0
        BRA         ?test
        NOP
?entry:
        MOV         R0,R1
        OR          R8,R1
        MOV.L       @R1,R1
        AND         R9,R1
        OR          R0,R1
        CMP/HI      R1,R4
        BT          ?next
        CMP/HI      R5,R1
        BT          ?next
        OCBI        @R1
?next:
        TST         R6,R6
        BT          ?step
        CMP/EQ      R0,R3
        BT          ?done
?step:
        ADD         #32,R0
?test:
        CMP/HI      R0,R2
        BT          ?entry
?done:
        MOV.L       @R15+,R8
        MOV.L       @R15+,R9
        MOV.L       @R15+,R10
        MOV.L       @R15+,R11
}
#endif

void adxf_purge_all(void)
{
    Uint32 i;
    Uint16 mask;

    mask = get_imask();
    set_imask(15);
    enter_p2();
    if (((CCR >> 5) & 1) == 1) {
        for (i = 0; i < 128; i++) {
            OC_ENTRY(i) = 0;
        }
        for (i = 256; i < 384; i++) {
            OC_ENTRY(i) = 0;
        }
    } else {
        for (i = 0; i < 512; i++) {
            OC_ENTRY(i) = 0;
        }
    }
    set_imask(mask);
    eight_nops();
}

void ADXF_InitCache_P2_(Uint32 form)
{
    adxf_purge_all();
    CCR = form;
    CCR = (CCR & ~CCR_ICI) | CCR_ICI;
    CCR = (CCR & ~CCR_OCI) | CCR_OCI;
}

void ADXF_Ocbi(void *address, Uint32 size)
{
    Uint32 first, last;
    int ram, ix;
    Uint16 mask;

    if (size == 0) {
        return;
    }
    first = (Uint32)address & 0x1fffffe0;
    if (size < 0x30000) {
        ocbi_lines(first, ((Uint32)address & 31) + size);
    } else {
        mask = get_imask();
        set_imask(15);
        enter_p2();
        last = ((Uint32)address + size - 1) & 0x1fffffe0;
        ram = (CCR >> 5) & 1;
        ix = (CCR >> 7) & 1;
        ocbi_low(first, last, ram);
        if (ix) {
            ocbi_high_ix(first, last, ram);
        } else {
            ocbi_high(first, last, ram);
        }
        set_imask(mask);
    }
}
