/* Shinobi syTmr: TMU0 free-running count, TMU1 one-shot, TMU2 general timer. */
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef unsigned short Uint16;
typedef short Sint16;
typedef unsigned long Uint32;
typedef long Sint32;
typedef Uint16 SY_TMR_CLOCK;

#define NULL ((void *)0)
#define get_vbr() _builtin_get_vbr()
#define VECTOR(code) (*(Uint32 *)((Uint32)get_vbr() + 0x200 + (((code) - 0x200) >> 3)))
#define EV_TUNI1 0x420
#define EV_TUNI2 0x440

#define TOCR (*(volatile Uint8 *)0xffd80000)
#define TSTR (*(volatile Sint8 *)0xffd80004)
#define TCOR0 (*(volatile Uint32 *)0xffd80008)
#define TCNT0 (*(volatile Uint32 *)0xffd8000c)
#define TCR0 (*(volatile Uint16 *)0xffd80010)
#define TCOR1 (*(volatile Uint32 *)0xffd80014)
#define TCNT1 (*(volatile Uint32 *)0xffd80018)
#define TCR1 (*(volatile Sint16 *)0xffd8001c)
#define TCOR2 (*(volatile Uint32 *)0xffd80020)
#define TCNT2 (*(volatile Uint32 *)0xffd80024)
#define TCR2 (*(volatile Sint16 *)0xffd80028)
#define IPRA (*(volatile Sint16 *)0xffd00004)

#define RUN0 1
#define RUN1 2
#define RUN2 4
#define UNF 0x100
#define UNIE 0x20
#define TPSC 7
#define FULL 0xffffffff
#define CK_P4 0
#define CK_P16 1
#define CK_P64 2
#define CK_P256 3
#define CK_P1024 4
/* tick lengths in 1/100 us for each prescaler of the 50 MHz peripheral clock */
#define T_P4 8
#define T_P16 32
#define T_P64 128
#define T_P256 512
#define T_P1024 2048

Sint32 syTmrInt1SetEx(Uint32 count, void (*fn)(void *), void *arg, SY_TMR_CLOCK ck);

const char *const sygTmrBuild = "\nsyTmr Ver 1.04 Build:Sep 29 2000 10:24:13\n";

static void (*oneFn)(void *);
static void *oneArg;
static void (*genFn)(void *);
static void *genArg;

static void oneShotIsr(void);
static void genIsr(void);

void syTmrInit(void)
{
    TOCR = 0;
    TSTR &= ~RUN0;
    TCR0 = CK_P64;
    TCOR0 = FULL;
    TCNT0 = FULL;
    TSTR |= RUN0;
}

Uint32 syTmrGetCount(void)
{
    return FULL - (Uint32)TCNT0;
}

Uint32 syTmrDiffCount(Uint32 from, Uint32 to)
{
    return to - from;
}

/* split so no partial product overflows before the result does */
Uint32 syTmrCountToMicro(Uint32 n)
{
    return ((n / 100) * T_P64) + ((n % 100) * T_P64 / 100);
}

Uint32 syTmrMicroToCount(Uint32 us)
{
    return ((us >> 7) * 100) + ((us & (T_P64 - 1)) * 100 >> 7);
}

Sint32 syTmrInt1Set(Uint32 count, void (*fn)(void *), void *arg)
{
    return syTmrInt1SetEx(count, fn, arg, CK_P64);
}

Sint32 syTmrInt1SetEx(Uint32 count, void (*fn)(void *), void *arg, SY_TMR_CLOCK ck)
{
    if (TSTR & RUN1)
        return -1;
    TOCR = 0;
    TSTR &= ~RUN1;
    TCR1 = ck;
    if (fn != NULL) {
        VECTOR(EV_TUNI1) = (Uint32)oneShotIsr;
        oneFn = fn;
        oneArg = arg;
        TCR1 |= UNIE;
        IPRA = (IPRA & ~0x0f00) | 0x0f00;
        TCR1 &= ~UNF;
    }
    TCOR1 = count;
    TCNT1 = count;
    TSTR |= RUN1;
    if (fn == NULL) {
        while (!(TCR1 & UNF)) {
        }
        TSTR &= ~RUN1;
        TCR1 &= ~UNF;
    }
    return 0;
}

void syTmrInt1Cancel(void)
{
    TSTR &= ~RUN1;
    TCR1 &= ~UNIE;
}

static void oneShotIsr(void)
{
    TSTR &= ~RUN1;
    TCR1 &= ~UNIE;
    TCR1 &= ~UNF;
    oneFn(oneArg);
}

static void genIsr(void)
{
    TSTR &= ~RUN2;
    TCR2 &= ~UNIE;
    TCR2 &= ~UNF;
    genFn(genArg);
}

void syTmrGenStart(void)
{
    TOCR = 0;
    TSTR |= RUN2;
}

void syTmrGenStop(void)
{
    TSTR &= ~RUN2;
}

void syTmrGenSetInt(void (*fn)(void *), void *arg)
{
    Sint8 run;

    run = TSTR;
    TSTR &= ~RUN2;
    if (fn != NULL) {
        VECTOR(EV_TUNI2) = (Uint32)genIsr;
        genFn = fn;
        genArg = arg;
        TCR2 |= UNIE;
        IPRA = (IPRA & ~0x00f0) | 0x00f0;
        TCR2 &= ~UNF;
    }
    TSTR = run;
    if (fn == NULL) {
        TOCR = 0;
        TSTR |= RUN2;
        while (!(TCR2 & UNF)) {
        }
        TSTR &= ~RUN2;
        TCR2 &= ~UNF;
    }
}

void syTmrGenCancelInt(void)
{
    Sint8 run;

    run = TSTR;
    TSTR &= ~RUN2;
    TCR2 &= ~UNIE;
    TSTR = run;
}

void syTmrGenSetClock(SY_TMR_CLOCK ck)
{
    Sint8 run;

    if (ck != CK_P4 && ck != CK_P16 && ck != CK_P64 && ck != CK_P256 && ck != CK_P1024)
        ck = CK_P64;
    run = TSTR;
    TSTR &= ~RUN2;
    TCR2 = (TCR2 & ~TPSC) | ck;
    TSTR = run;
}

void syTmrGenSetCount(Uint32 count)
{
    Sint8 run;

    run = TSTR;
    TSTR &= ~RUN2;
    TCOR2 = FULL;
    TCNT2 = -count;
    TSTR = run;
}

Uint32 syTmrGenGetCount(void)
{
    return FULL - (Uint32)TCNT2;
}

Uint32 syTmrGenCountToMicro(Uint32 n, SY_TMR_CLOCK ck)
{
    Uint32 t;

    switch (ck) {
    case CK_P4:
        t = T_P4;
        break;
    case CK_P16:
        t = T_P16;
        break;
    case CK_P256:
        t = T_P256;
        break;
    case CK_P1024:
        t = T_P1024;
        break;
    default:
        t = T_P64;
        break;
    }
    return ((n / 100) * t) + ((n % 100) * t / 100);
}

Uint32 syTmrGenMicroToCount(Uint32 us, SY_TMR_CLOCK ck)
{
    Uint32 t;

    switch (ck) {
    case CK_P4:
        t = T_P4;
        break;
    case CK_P16:
        t = T_P16;
        break;
    case CK_P256:
        t = T_P256;
        break;
    case CK_P1024:
        t = T_P1024;
        break;
    default:
        t = T_P64;
        break;
    }
    return ((us / t) * 100) + ((us % t) * 100 / t);
}

Uint32 syTmrGenDiffCount(Uint32 from, Uint32 to)
{
    return syTmrDiffCount(from, to);
}
