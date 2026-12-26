/* modem.lib int_vect.obj: Comm_Int, the host side handler of the shared memory events (C++ in the SDK). */
#ifdef __GNUC__
/* Host build only: the layout needs unsigned short bit-fields. */
#pragma GCC diagnostic ignored "-Wpedantic"
#endif
typedef struct {
    unsigned char other[65];
    unsigned char maskLo, maskHi;
    unsigned char eventLo, eventHi;
} SccMem;

typedef struct {
    int pad[3];
    volatile SccMem *mem;
} SCC_PC;

/* bitfields are laid out from bit 15 down; the idle flag sits in the next halfword */
typedef struct {
    unsigned short : 4;
    unsigned short speed : 1;
    unsigned short resetBD : 1;
    unsigned short restart : 1;
    unsigned short rxBreak : 1;
    unsigned short cchar : 1;
    unsigned short mrblr : 1;
    unsigned short msr : 1;
    unsigned short md : 1;
    unsigned short cmdDone : 1;
    unsigned short prio : 1;
    unsigned short : 2;
    unsigned short idle : 1;
} IntBits;

/* the SDK fills each word a byte at a time through pointers into it */
typedef struct {
    IntBits bits;
    unsigned char *lo;
    unsigned char *hi;
    unsigned short *word;
} IntReg;

extern SCC_PC *glbScc_Pc;
unsigned char WinQ[4];

void _DeltaDeviceRate__6SCC_PCFv(SCC_PC *pc);
void _Delta_CChar__6SCC_PCFv(SCC_PC *pc);
unsigned char _Delta_MD__6SCC_PCFv(SCC_PC *pc);
void _Delta_MRBLR__6SCC_PCFv(SCC_PC *pc);
void _Delta_MSR__6SCC_PCFv(SCC_PC *pc);
void _PCRxBreak__6SCC_PCFv(SCC_PC *pc);
void _RestartDevice__6SCC_PCFv(SCC_PC *pc);
void _ResetBD__6SCC_PCFv(SCC_PC *pc);
void _RxCMD_CharBuff_Done__6SCC_PCFv(SCC_PC *pc);
void _SignalIdleState__6SCC_PCFv(SCC_PC *pc);

#pragma inline(IntReg_ct)
static IntReg *IntReg_ct(IntReg *r)
{
    r->word = (unsigned short *)&r->bits;
    r->hi = (unsigned char *)r->word;
    r->lo = r->hi++;
    return r;
}

void _Comm_Int__Fv(void)
{
    IntReg ev, mask;

    IntReg_ct(&ev);
    IntReg_ct(&mask);
    *ev.lo = glbScc_Pc->mem->eventLo;
    *ev.hi = glbScc_Pc->mem->eventHi;
    glbScc_Pc->mem->eventLo = 0;
    glbScc_Pc->mem->eventHi = 0;
    *mask.lo = glbScc_Pc->mem->maskLo;
    *mask.hi = glbScc_Pc->mem->maskHi;
    if (ev.bits.md && !mask.bits.md)
        _Delta_MD__6SCC_PCFv(glbScc_Pc);
    if (ev.bits.prio && !mask.bits.prio) {
    }
    if (ev.bits.cmdDone && !mask.bits.cmdDone)
        _RxCMD_CharBuff_Done__6SCC_PCFv(glbScc_Pc);
    if (ev.bits.msr && !mask.bits.msr)
        _Delta_MSR__6SCC_PCFv(glbScc_Pc);
    if (ev.bits.mrblr && !mask.bits.mrblr)
        _Delta_MRBLR__6SCC_PCFv(glbScc_Pc);
    if (ev.bits.cchar && !mask.bits.cchar)
        _Delta_CChar__6SCC_PCFv(glbScc_Pc);
    if (ev.bits.rxBreak && !mask.bits.rxBreak)
        _PCRxBreak__6SCC_PCFv(glbScc_Pc);
    if (ev.bits.resetBD && !mask.bits.resetBD)
        _ResetBD__6SCC_PCFv(glbScc_Pc);
    if (ev.bits.restart && !mask.bits.restart)
        _RestartDevice__6SCC_PCFv(glbScc_Pc);
    if (ev.bits.speed && !mask.bits.speed)
        _DeltaDeviceRate__6SCC_PCFv(glbScc_Pc);
    /* the idle bits lie past the filled bytes, so this tests whatever is on the stack */
    if (ev.bits.idle && !mask.bits.idle)
        _SignalIdleState__6SCC_PCFv(glbScc_Pc);
}
