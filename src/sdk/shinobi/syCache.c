/* Shinobi syCache 2.01: SH-4 cache control. The assembly helpers are #pragma inline_asm, as in the SDK source. */
typedef unsigned char Uint8;
typedef short Sint16;
typedef unsigned short Uint16;
typedef long Sint32;
typedef unsigned long Uint32;

#define get_imask _builtin_get_imask
#define set_imask _builtin_set_imask
#define CCR (*(Uint32 *)0xff00001c)
#define CCR_OCI 0x008
#define CCR_ICI 0x800
/* tag and state word of operand cache entry i; writing 0 purges the entry */
#define OC_ENTRY(i) (*(Uint32 *)(0xf4000000 | ((i) << 5)))
#define RAM_PAGES 8

const Uint8 sygCacheVer[4] = {2, 0, 1, 0};
const char *sygCacheBuild = "\nsyCache Ver 2.01 Build:Sep 29 2000 10:23:00\n";

static Uint32 ramPages;
static Uint16 ramOffset[RAM_PAGES];

void syCachePurgeAll(void);

#ifdef __GNUC__
/* The host cannot run SH-4 assembly; the helpers do nothing there. */
#define _builtin_prefetch(p) ((void)(p))
#define enter_p2() ((void)0)
#define eight_nops() ((void)0)
#define pref_lines(a, n) ((void)(a), (void)(n))
#define ocbi_lines(a, n) ((void)(a), (void)(n))
#define ocbp_lines(a, n) ((void)(a), (void)(n))
#define ocbwb_lines(a, n) ((void)(a), (void)(n))
#define ocbi_low(a, b, r) ((void)(a), (void)(b), (void)(r))
#define ocbi_high_ix(a, b, r) ((void)(a), (void)(b), (void)(r))
#define ocbi_high(a, b, r) ((void)(a), (void)(b), (void)(r))
#define ocbp_low(a, b, r) ((void)(a), (void)(b), (void)(r))
#define ocbp_high_ix(a, b, r) ((void)(a), (void)(b), (void)(r))
#define ocbp_high(a, b, r) ((void)(a), (void)(b), (void)(r))
#define ocbwb_low(a, b, r) ((void)(a), (void)(b), (void)(r))
#define ocbwb_high_ix(a, b, r) ((void)(a), (void)(b), (void)(r))
#define ocbwb_high(a, b, r) ((void)(a), (void)(b), (void)(r))
#else
#pragma inline_asm(pref_lines)
static void pref_lines(void *address, Uint32 size)
{
        ADD         #31,R5
        SHLR2       R5
        SHLR2       R5
        SHLR        R5
?line:
        PREF        @R4
        DT          R5
        BF/S        ?line
        ADD         #32,R4
}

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

/* after a write to CCR or a cache array, run at least eight instructions before branching to cached code */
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
        MOV.L       #2147483648,R7  ; 0x80000000
        AND         R4,R7
        NOT         R7,R7
        AND         R7,R4
        NOT         R7,R7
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
        OR          R7,R1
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

/* invalidate: the lines from first to last that the cache holds in entries 256 to 511 in index mode; with ram
   set, stop after entry 383 */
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
        MOV.L       #2147483648,R7  ; 0x80000000
        AND         R4,R7
        NOT         R7,R7
        AND         R7,R4
        NOT         R7,R7
        BRA         ?test
        NOP
?entry:
        MOV         R0,R1
        OR          R8,R1
        MOV.L       @R1,R1
        AND         R9,R1
        MOV         R0,R11
        AND         R10,R11
        OR          R11,R1
        CMP/HI      R1,R4
        BT          ?next
        CMP/HI      R5,R1
        BT          ?next
        OR          R7,R1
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

/* invalidate: the lines from first to last that the cache holds in entries 256 to 511 with index mode off; with
   ram set, stop after entry 383 */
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
        MOV.L       #2147483648,R7  ; 0x80000000
        AND         R4,R7
        NOT         R7,R7
        AND         R7,R4
        NOT         R7,R7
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
        OR          R7,R1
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

/* write back and invalidate: the size bytes at address, line by line; address must be 32-byte aligned and size
   must not be 0 */
#pragma inline_asm(ocbp_lines)
static void ocbp_lines(Uint32 address, Uint32 size)
{
        ADD         #31,R5
        SHLR2       R5
        SHLR2       R5
        SHLR        R5
?line:
        OCBP        @R4
        DT          R5
        BF/S        ?line
        ADD         #32,R4
}

/* write back and invalidate: the lines from first to last that the cache holds in entries 0 to 255; with ram set, stop after entry 127 */
#pragma inline_asm(ocbp_low)
static void ocbp_low(Uint32 first, Uint32 last, int ram)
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
        MOV.L       #2147483648,R7  ; 0x80000000
        AND         R4,R7
        NOT         R7,R7
        AND         R7,R4
        NOT         R7,R7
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
        OR          R7,R1
        OCBP        @R1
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

/* write back and invalidate: the lines from first to last that the cache holds in entries 256 to 511 in index
   mode; with ram set, stop after entry 383 */
#pragma inline_asm(ocbp_high_ix)
static void ocbp_high_ix(Uint32 first, Uint32 last, int ram)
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
        MOV.L       #2147483648,R7  ; 0x80000000
        AND         R4,R7
        NOT         R7,R7
        AND         R7,R4
        NOT         R7,R7
        BRA         ?test
        NOP
?entry:
        MOV         R0,R1
        OR          R8,R1
        MOV.L       @R1,R1
        AND         R9,R1
        MOV         R0,R11
        AND         R10,R11
        OR          R11,R1
        CMP/HI      R1,R4
        BT          ?next
        CMP/HI      R5,R1
        BT          ?next
        OR          R7,R1
        OCBP        @R1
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

/* write back and invalidate: the lines from first to last that the cache holds in entries 256 to 511 with index
   mode off; with ram set, stop after entry 383 */
#pragma inline_asm(ocbp_high)
static void ocbp_high(Uint32 first, Uint32 last, int ram)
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
        MOV.L       #2147483648,R7  ; 0x80000000
        AND         R4,R7
        NOT         R7,R7
        AND         R7,R4
        NOT         R7,R7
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
        OR          R7,R1
        OCBP        @R1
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

/* write back: the size bytes at address, line by line; address must be 32-byte aligned and size must not be 0 */
#pragma inline_asm(ocbwb_lines)
static void ocbwb_lines(Uint32 address, Uint32 size)
{
        ADD         #31,R5
        SHLR2       R5
        SHLR2       R5
        SHLR        R5
?line:
        OCBWB       @R4
        DT          R5
        BF/S        ?line
        ADD         #32,R4
}

/* write back: the lines from first to last that the cache holds in entries 0 to 255; with ram set, stop after entry 127 */
#pragma inline_asm(ocbwb_low)
static void ocbwb_low(Uint32 first, Uint32 last, int ram)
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
        MOV.L       #2147483648,R7  ; 0x80000000
        AND         R4,R7
        NOT         R7,R7
        AND         R7,R4
        NOT         R7,R7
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
        OR          R7,R1
        OCBWB       @R1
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

/* write back: the lines from first to last that the cache holds in entries 256 to 511 in index mode; with ram
   set, stop after entry 383 */
#pragma inline_asm(ocbwb_high_ix)
static void ocbwb_high_ix(Uint32 first, Uint32 last, int ram)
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
        MOV.L       #2147483648,R7  ; 0x80000000
        AND         R4,R7
        NOT         R7,R7
        AND         R7,R4
        NOT         R7,R7
        BRA         ?test
        NOP
?entry:
        MOV         R0,R1
        OR          R8,R1
        MOV.L       @R1,R1
        AND         R9,R1
        MOV         R0,R11
        AND         R10,R11
        OR          R11,R1
        CMP/HI      R1,R4
        BT          ?next
        CMP/HI      R5,R1
        BT          ?next
        OR          R7,R1
        OCBWB       @R1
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

/* write back: the lines from first to last that the cache holds in entries 256 to 511; with ram set, stop after
   entry 383 */
#pragma inline_asm(ocbwb_high)
static void ocbwb_high(Uint32 first, Uint32 last, int ram)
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
        MOV.L       #2147483648,R7  ; 0x80000000
        AND         R4,R7
        NOT         R7,R7
        AND         R7,R4
        NOT         R7,R7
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
        OR          R7,R1
        OCBWB       @R1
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

void syCachePREF_s(void *address, Uint32 size)
{
    size += 31;
    size >>= 5;
    do {
        _builtin_prefetch(address);
        address = (char *)address + 32;
    } while (--size);
}

void syCacheInit_P2_(Uint32 form)
{
    Sint16 mask;

    mask = get_imask();
    set_imask(15);
    syCachePurgeAll();
    CCR = form;
    CCR = (CCR & ~CCR_ICI) | CCR_ICI;
    CCR = (CCR & ~CCR_OCI) | CCR_OCI;
    set_imask(mask);
}

void syCacheFinish_P2_(void)
{
    Uint32 form = 0;
    Sint16 mask;

    mask = get_imask();
    set_imask(15);
    syCachePurgeAll();
    CCR = form;
    set_imask(mask);
}

Uint32 syCacheGetForm_P2_(void)
{
    return CCR;
}

void syCacheSetForm_P2_(Uint32 form)
{
    Sint16 mask;

    mask = get_imask();
    set_imask(15);
    syCachePurgeAll();
    CCR = form;
    CCR = (CCR & ~CCR_ICI) | CCR_ICI;
    CCR = (CCR & ~CCR_OCI) | CCR_OCI;
    set_imask(mask);
}

void syCacheICI_P2_(void)
{
    CCR |= CCR_ICI;
}

void syCacheOCI_P2_(void)
{
    CCR |= CCR_OCI;
}

void syCacheOCBI(void *address, Uint32 size)
{
    Uint32 first, last;
    int ram, ix;
    Uint16 mask;

    if (size == 0) {
        return;
    }
    first = (Uint32)address & 0x9fffffe0;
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

void syCacheOCBP(void *address, Uint32 size)
{
    Uint32 first, last;
    int ram, ix;
    Uint16 mask;

    if (size == 0) {
        return;
    }
    first = (Uint32)address & 0x9fffffe0;
    if (size < 0x10000) {
        ocbp_lines(first, ((Uint32)address & 31) + size);
    } else {
        mask = get_imask();
        set_imask(15);
        enter_p2();
        last = ((Uint32)address + size - 1) & 0x1fffffe0;
        ram = (CCR >> 5) & 1;
        ix = (CCR >> 7) & 1;
        ocbp_low(first, last, ram);
        if (ix) {
            ocbp_high_ix(first, last, ram);
        } else {
            ocbp_high(first, last, ram);
        }
        set_imask(mask);
    }
}

void syCacheOCWB(void *address, Uint32 size)
{
    Uint32 first, last;
    int ram, ix;
    Uint16 mask;

    if (size == 0) {
        return;
    }
    first = (Uint32)address & 0x9fffffe0;
    if (size < 0x10000) {
        ocbwb_lines(first, ((Uint32)address & 31) + size);
    } else {
        mask = get_imask();
        set_imask(15);
        enter_p2();
        last = ((Uint32)address + size - 1) & 0x1fffffe0;
        ram = (CCR >> 5) & 1;
        ix = (CCR >> 7) & 1;
        ocbwb_low(first, last, ram);
        if (ix) {
            ocbwb_high_ix(first, last, ram);
        } else {
            ocbwb_high(first, last, ram);
        }
        set_imask(mask);
    }
}

void syCachePREF(void *address, Uint32 size)
{
    pref_lines((void *)((Uint32)address & 0x9fffffe0), ((Uint32)address & 31) + size);
}

#ifdef __GNUC__
void syCacheMOVCAL(void *address, Uint32 data)
{
    *(Uint32 *)address = data;
}
#else
#pragma inline_asm(syCacheMOVCAL)
void syCacheMOVCAL(void *address, Uint32 data)
{
        MOV         R5,R0
        MOVCA.L     R0,@R4
        RTS
        NOP
}
#endif

void syCachePurgeAll(void)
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
    eight_nops();
    set_imask(mask);
}

/* The last page is never given out, as in the original: a request that reaches it is refused and leaves
   *address unchanged. */
void syCacheAllocCacheRAM(void **address, Uint32 pages)
{
    Uint32 page;

    for (page = ramPages; page < ramPages + pages && page < RAM_PAGES; page++) {
        ramOffset[page] = page << 10;
    }
    if (page == RAM_PAGES) {
        goto full;
    }
    *address = (void *)((ramPages << 10) | 0x7c000000);
    ramPages += pages;
full:;
}

/* The original compares byte offsets with a page number, so an address outside page 0 frees nothing. One in
   page 0 frees only the last allocated page, if the next page's ramOffset was never set. */
void syCacheFreeCacheRAM(void *address)
{
    Uint32 page;

    for (page = ramPages; page > 0; page--) {
        if (ramOffset[page] == (((Uint32)address & 0x1fff) >> 10)) {
            ramPages--;
        }
    }
}
