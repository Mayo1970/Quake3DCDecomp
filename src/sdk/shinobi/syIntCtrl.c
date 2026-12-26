/* Shinobi syInt 1.50: installs the exception stubs at VBR. The assembly helpers are #pragma inline_asm, as in the SDK. */
typedef unsigned char Uint8;
typedef long Sint32;
typedef unsigned long Uint32;

#define get_imask _builtin_get_imask
#define set_imask _builtin_set_imask
#define get_vbr _builtin_get_vbr
#define CCR (*(Uint32 *)0xff00001c)

extern Uint32 syIntISRRTE, syIntISRRTE_Bottom;
extern Uint32 syIntExpISRTop, syIntExpISRBottom;
extern Uint32 syIntISRTop, syIntISRBottom;
extern void (*syIntExpMastISR)(void);
extern void (*syIntMastISR)(void);
extern void syIntMasterISR(void);
extern void syIntMasterISR_2(void);
extern Sint32 syIntNestCount;
extern void *syIntIntStack;
extern void syIntBrkRteRte(void);

const char *const sygIntBuild = "\nsyInt Ver 1.50 Build:Sep 29 2000 10:23:26\n";
const Uint8 sygIntVer[4] = {1, 5, 0, 0};

/* Copy the words top..bottom to VBR + offset bytes, then purge as many lines. As in the original, the purge
   starts offset words after VBR, so it starts at the copy only when offset is 0. */
#define INSTALL(top, bottom, offset) \
    { \
        Uint32 *to = (Uint32 *)((char *)get_vbr() + (offset)); \
        Uint32 *from = &(top); \
        while (from <= &(bottom)) { \
            *to++ = *from++; \
        } \
        purge_lines((Uint32 *)get_vbr() + (offset), (Uint32)to - (Uint32)get_vbr() - (offset)); \
    }

#ifdef __GNUC__
/* The host cannot run SH-4 assembly; the helpers do nothing there. */
#define purge_lines(a, n) ((void)(a), (void)(n))
#define unblock_exceptions() ((void)0)
void syIntEnableInt(Uint32 level)
{
    (void)level;
}
#else
#pragma inline_asm(purge_lines)
static void purge_lines(void *address, Sint32 size)
{
        SHLR2       R5
        SHLR2       R5
        SHLR        R5
        ADD         #1,R5
?line:
        OCBP        @R4
        DT          R5
        BF/S        ?line
        ADD         #32,R4
}

/* clear SR.BL */
#pragma inline_asm(unblock_exceptions)
static void unblock_exceptions(void)
{
        STC         SR,R0
        MOV.L       ?mask,R1
        AND         R1,R0
        LDC         R0,SR
        BRA         ?done
        NOP
        .ALIGN      4
?mask:
        .DATA.L     4026531839  ; 0xEFFFFFFF
?done:
}

/* clear SR.BL and set the interrupt mask to level, 0 to 15 */
#pragma inline_asm(syIntEnableInt)
void syIntEnableInt(Uint32 level)
{
        SHLL        R4
        SHLL        R4
        SHLL        R4
        SHLL        R4
        STC         SR,R0
        MOV.L       ?mask,R1
        AND         R1,R0
        OR          R4,R0
        LDC         R0,SR
        RTS
        NOP
        .ALIGN      4
?mask:
        .DATA.L     4026531599  ; 0xEFFFFF0F
}
#endif

void syIntInit(Uint32 mode, void *stack)
{
    Sint32 level = get_imask();
    Sint32 code;

    set_imask(15);
    CCR |= 0x800;
    if (mode == 0x80000000) {
        syIntExpMastISR = (void (*)(void))syIntMasterISR_2;
        syIntMastISR = (void (*)(void))syIntMasterISR_2;
        syIntNestCount = 0;
        syIntIntStack = stack;
    } else {
        syIntExpMastISR = (void (*)(void))syIntMasterISR;
        syIntMastISR = (void (*)(void))syIntMasterISR;
        syIntNestCount = 0;
        syIntIntStack = (void *)0;
    }
    INSTALL(syIntISRRTE, syIntISRRTE_Bottom, 0)
    INSTALL(syIntExpISRTop, syIntExpISRBottom, 0x100)
    INSTALL(syIntExpISRTop, syIntExpISRBottom, 0x400)
    INSTALL(syIntISRTop, syIntISRBottom, 0x600)
    set_imask(level);
    for (code = -0x1c0; code < 0x620; code += 0x20) {
        *(Uint32 *)((Uint32)get_vbr() + (code >> 3) + 0x200) = (Uint32)syIntBrkRteRte;
    }
    unblock_exceptions();
}
