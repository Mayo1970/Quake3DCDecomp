/* modem.lib dteapi.obj, C++ in the SDK: the interface between the game and the modem driver. */
#ifdef __GNUC__
/* Host build only: -Wpedantic can warn about the char and short bit-fields the layout needs. */
#pragma GCC diagnostic ignored "-Wpedantic"
#endif
typedef struct {
    union {
        volatile unsigned short all;
        struct {
            volatile unsigned short : 15;
            volatile unsigned short empty : 1;
        } bits;
    } st;
    volatile unsigned short length;
    volatile unsigned char data[128];
    volatile unsigned short breaks[4];
} Packet;

typedef struct {
    volatile unsigned char other[65];
    volatile unsigned char maskLo, maskHi;
    volatile unsigned char more[53];
    Packet rx[8];
    Packet tx[8];
} SccMem;

typedef struct {
    union {
        unsigned char value;
        struct {
            unsigned char : 4;
            unsigned char keep : 1;
            unsigned char holdOut : 1;
            unsigned char command : 1;
            unsigned char holdIn : 1;
        } bits;
    } u;
    unsigned char *pvalue;
} Mode;

typedef struct {
    unsigned char rxIndex, txIndex;
    unsigned short rxCount, txCount;
    unsigned char pad6, pad7;
} Buffer_Descriptor_Pointer;

typedef struct {
    unsigned short state;
    unsigned char a, b;
    SccMem *mem;
    unsigned long mrblr;
    unsigned long cchar[9];
    Mode mode;
    unsigned long mdMask[2];
    unsigned char lcr, ccharOn;
    Buffer_Descriptor_Pointer desc;
    Buffer_Descriptor_Pointer *bd;
    unsigned long status[2];
    unsigned char flushOut, flushIn;
} CommonMemoryInformation;

typedef struct {
    volatile unsigned char entering;
    volatile unsigned long speed;
    CommonMemoryInformation *cmi;
    volatile SccMem *mem;
} SCC_PC;

typedef struct {
    unsigned char *data;
    unsigned long len;
} Transfer;

typedef struct {
    unsigned long len;
    unsigned long left;
} Result;

typedef struct {
    unsigned char mcr, lcr;
    unsigned short baud;
} Line;

typedef struct {
    union {
        unsigned char value;
        struct {
            unsigned char lcr : 1;
            unsigned char mcr : 1;
            unsigned char : 6;
        } bits;
    } u;
    unsigned char *pvalue;
} Md;

typedef struct {
    union {
        unsigned char value;
    } u;
    unsigned char *pvalue;
} Mcr;

typedef union {
    unsigned long all;
    struct {
        unsigned int tx : 1;
        unsigned int rx : 1;
        unsigned int line : 1;
        unsigned int bit28 : 1;
        unsigned int bit27 : 1;
        unsigned int flushOut : 1;
        unsigned int flushIn : 1;
        unsigned int ready : 1;
        unsigned int : 24;
    } bits;
} Events;

/* the game's side of the serial port */
typedef struct {
    Result *(*getTx)(Transfer *t);
    Result *(*setRx)(Transfer *t);
    void (*setStatus)(void *status);
    Line *(*getLine)(void);
    void (*setMask)(Events *mask);
} DdalApi;

typedef struct {
    void *host;
    unsigned long unused[4];
    DdalApi *ddal;
    void *opt;
} OpenArgs;

typedef struct {
    unsigned long (*open)(OpenArgs *args);
    int (*close)(void *args);
    void (*setEvent)(Events *ev);
} DteApi;

struct Sys_Time {
    unsigned short year;
    unsigned char month, day, hour, minute, second;
};

typedef struct {
    char day, hour, min, sec;
} Clock;

extern SccMem Buffer_memory;

void *memcpy(void *dst, const void *src, unsigned long n);
void *memset(void *dst, int c, unsigned long n);
void _dp_interrupt__Fv(void);
void _TCI_timer__Fv(void);
void _vxd_esc_seq_timr__Fv(void);
void _break_check__Fv(void);
void _MainPacingFunc__Fv(void);
void _SecondPacingFunc__Fv(void);
void _OpenPacing__Fv(void);
void _sysmainOpen__Fv(void);
void _sysmainCall__Fv(void);
void _sysmainClose__Fv(void);
void _targetOpen__Fv(void);
void _targetClose__Fv(void);
char _target_test_dp__Fv(void);
void _targetSetOptApi__FP22SegaOptionalInterface(void *api);
void _DspDbSetApi__FP22SegaOptionalInterface(void *api);
void _osifHookDataPumpIntr__FcPFPv_v(char on, void (*func)(void *));
void _osifHookTimerIntr__FcPFPv_v(char on, void (*func)(void *));
void _osifGetSystemTime__FP8Sys_Time(struct Sys_Time *t);
unsigned short _BL_GetBlackListBuffer__FPPUc(unsigned char **buf);
void _BL_GetClock__FPPUc(unsigned char **buf);
void _SetCmi__6SCC_PCFP23CommonMemoryInformation(SCC_PC *pc, CommonMemoryInformation *cmi);
unsigned char _InitCom_Memory__6SCC_PCFv(SCC_PC *pc);
void _SetMCR__6SCC_PCFP3Mcr(SCC_PC *pc, Mcr *mcr);
void _SetLCR__6SCC_PCFUc(SCC_PC *pc, unsigned char lcr);
unsigned char _SendInt__6SCC_PCFP2Md(SCC_PC *pc, Md *md);
void _Delta_BaudRate__6SCC_PCFUc(SCC_PC *pc, unsigned char baud);
CommonMemoryInformation *___ct__23CommonMemoryInformationFv(CommonMemoryInformation *cmi);
void ___dt__23CommonMemoryInformationFv(CommonMemoryInformation *cmi);
SCC_PC *___ct__6SCC_PCFv(SCC_PC *pc);

void ModemMainCall(void *arg);
unsigned long _Open__FP12_DTEDEV_OPEN(OpenArgs *args);
int _Close__FP13_DTEDEV_CLOSE(void *args);
void _SetEvent__FP16_DTEDEV_SETEVENT(Events *ev);
static char TakeTick(void);
static void UpdateLine(Line *line);
static void RestoreBlackList(void);
static void SaveBlackList(void);
static void AddElapsed(struct Sys_Time *from, struct Sys_Time *to, Clock *sum);
static void CopyClock(Clock *dst, Clock *src);

SCC_PC *glbScc_Pc;
DdalApi *ddalApi;
void *Host;
SCC_PC *Scc_Pc;
CommonMemoryInformation *Cmi;
CommonMemoryInformation CmiStatic;
SCC_PC Scc_Pc_Static;
DteApi Api;
Line McrShadow;
unsigned char ModemReady;
/* the version text; no code uses it */
const char *const modemVersion = "\nmodem Ver 1.0306 Build:Feb 01 2000 17:00:26\n";
static unsigned long elapsedMs = 0;
static unsigned char firstOpen = 1;
/* A close saves the black list and its clock here. The next successful open restores both,
 * with the time since the close added to the clock. */
static Clock savedClock;
static struct Sys_Time closeTime;
static unsigned char savedList[2000];

#pragma inline(Md_ct, Mcr_ct)
static Md *Md_ct(Md *r)
{
    r->pvalue = &r->u.value;
    *r->pvalue = 0;
    return r;
}

static Mcr *Mcr_ct(Mcr *r)
{
    r->pvalue = &r->u.value;
    *r->pvalue = 0;
    return r;
}

DteApi *dteGetApi(void)
{
    Api.open = _Open__FP12_DTEDEV_OPEN;
    Api.close = _Close__FP13_DTEDEV_CLOSE;
    Api.setEvent = _SetEvent__FP16_DTEDEV_SETEVENT;
    return &Api;
}

void ModemIntrCall(void *arg)
{
    (void)arg;
    _dp_interrupt__Fv();
}

#define VBLANK_MS 17 /* one vertical blank period, in whole milliseconds */
#define TICK_MS 10

/* runs on each vertical blank and makes ticks from it */
void ModemMainCall(void *arg)
{
    (void)arg;
    if (!ModemReady)
        return;
    elapsedMs += VBLANK_MS;
    while (TakeTick()) {
        _TCI_timer__Fv();
        _vxd_esc_seq_timr__Fv();
        _break_check__Fv();
    }
    _MainPacingFunc__Fv();
    _sysmainCall__Fv();
    _SecondPacingFunc__Fv();
}

static char TakeTick(void)
{
    char due;

    if (elapsedMs / TICK_MS) {
        due = 1;
        elapsedMs -= TICK_MS;
    } else {
        due = 0;
    }
    return due;
}

unsigned long _Open__FP12_DTEDEV_OPEN(OpenArgs *args)
{
    unsigned char spare[4];
    Events mask;

    (void)spare;
    ModemReady = 0;
    Host = args->host;
    _DspDbSetApi__FP22SegaOptionalInterface(args->opt);
    _targetSetOptApi__FP22SegaOptionalInterface(args->opt);
    ddalApi = args->ddal;
    if (ddalApi == 0)
        return 0x04;
    _targetOpen__Fv();
    Cmi = &CmiStatic;
    Cmi->mem = &Buffer_memory;
    memset(&McrShadow, 0, sizeof(McrShadow));
    Scc_Pc = &Scc_Pc_Static;
    _SetCmi__6SCC_PCFP23CommonMemoryInformation(Scc_Pc, Cmi);
    if (Scc_Pc != 0)
        glbScc_Pc = Scc_Pc;
    else
        return 0x200;
    _InitCom_Memory__6SCC_PCFv(Scc_Pc);
    if (!_target_test_dp__Fv()) {
        Cmi = 0;
        Scc_Pc = 0;
        glbScc_Pc = 0;
        return 0x40;
    }
    _OpenPacing__Fv();
    _sysmainOpen__Fv();
    RestoreBlackList();
    Scc_Pc->mem->maskLo = 0;
    Scc_Pc->mem->maskHi = 0;
    mask.all = 0xffffffff;
    ddalApi->setMask(&mask);
    _osifHookTimerIntr__FcPFPv_v(1, ModemMainCall);
    firstOpen = 0;
    return 0;
}

int _Close__FP13_DTEDEV_CLOSE(void *args)
{
    (void)args;
    _sysmainClose__Fv();
    Cmi = 0;
    Scc_Pc = 0;
    glbScc_Pc = 0;
    _osifHookTimerIntr__FcPFPv_v(0, 0);
    _osifHookDataPumpIntr__FcPFPv_v(0, 0);
    _targetClose__Fv();
    SaveBlackList();
    ModemReady = 0;
    return 1;
}

/* the empty branches are events that the modem ignores */
void _SetEvent__FP16_DTEDEV_SETEVENT(Events *ev)
{
    if (ev->bits.tx) {
    }
    if (ev->bits.rx) {
    }
    if (ev->bits.line) {
        if (ModemReady)
            UpdateLine(ddalApi->getLine());
    }
    if (ev->bits.bit28) {
    }
    if (ev->bits.bit27) {
    }
    if (ev->bits.flushOut)
        glbScc_Pc->cmi->flushOut = 1;
    if (ev->bits.flushIn)
        glbScc_Pc->cmi->flushIn = 1;
    if (ev->bits.ready)
        ModemReady = 1;
}

/* made is the C++ guard of the static result */
Result *_dteGetTxBuffer__FP16ddalDataTransfer(Transfer *t)
{
    static Result result;
    static unsigned long made;
    Result *none;

    made ? (void)0 : (void)made++;
    if (t->len == 0 || !ModemReady) {
        result.len = 0;
        result.left = 1;
        none = &result;
        return none;
    }
    return ddalApi->getTx(t);
}

Result *_dteSetRxBuffer__FP16ddalDataTransfer(Transfer *t)
{
    static Result result;
    static unsigned long made;

    made ? (void)0 : (void)made++;
    if (!ModemReady) {
        result.len = 0;
        result.left = 0;
        return &result;
    }
    return ddalApi->setRx(t);
}

void _dteSetModemStatusRegister__FP22dteModemStatusRegister(void *status)
{
    if (!ModemReady)
        return;
    ddalApi->setStatus(status);
}

static void UpdateLine(Line *line)
{
    Md md;
    Mcr mcr;

    Md_ct(&md);
    if (line->mcr != McrShadow.mcr) {
        Mcr_ct(&mcr);
        McrShadow.mcr = line->mcr;
        *mcr.pvalue = line->mcr;
        _SetMCR__6SCC_PCFP3Mcr(glbScc_Pc, &mcr);
        md.u.bits.mcr = 1;
        _SendInt__6SCC_PCFP2Md(glbScc_Pc, &md);
    }
    if (line->lcr != McrShadow.lcr) {
        McrShadow.lcr = line->lcr;
        _SetLCR__6SCC_PCFUc(glbScc_Pc, line->lcr);
        md.u.bits.lcr = 1;
        _SendInt__6SCC_PCFP2Md(glbScc_Pc, &md);
    }
    if (line->baud != McrShadow.baud) {
        McrShadow.baud = line->baud;
        _Delta_BaudRate__6SCC_PCFUc(glbScc_Pc, line->baud);
    }
}

static void RestoreBlackList(void)
{
    unsigned char *clock;
    unsigned char *list;
    unsigned short size;
    struct Sys_Time t;

    if (firstOpen)
        return;
    size = _BL_GetBlackListBuffer__FPPUc(&list);
    memcpy(list, savedList, size);
    _osifGetSystemTime__FP8Sys_Time(&t);
    AddElapsed(&closeTime, &t, &savedClock);
    _BL_GetClock__FPPUc(&clock);
    CopyClock((Clock *)clock, &savedClock);
}

static void SaveBlackList(void)
{
    unsigned char *clock;
    unsigned char *list;
    unsigned short size;

    size = _BL_GetBlackListBuffer__FPPUc(&list);
    memcpy(savedList, list, size);
    _osifGetSystemTime__FP8Sys_Time(&closeTime);
    _BL_GetClock__FPPUc(&clock);
    memcpy(&savedClock, clock, 4);
}

/* the month is not used, so a change of month gives a wrong number of days */
static void AddElapsed(struct Sys_Time *from, struct Sys_Time *to, Clock *sum)
{
    volatile Clock d; /* the original keeps this in memory */

    if ((d.sec = to->second - from->second) < 0) {
        d.sec += 60;
        d.min = -1;
    } else {
        d.min = 0;
    }
    if ((d.min = d.min + to->minute - from->minute) < 0) {
        d.min += 60;
        d.hour = -1;
    } else {
        d.hour = 0;
    }
    if ((d.hour = d.hour + to->hour - from->hour) < 0) {
        d.hour += 24;
        d.day = -1;
    } else {
        d.day = 0;
    }
    d.day = d.day + to->day - from->day;
    sum->sec += d.sec;
    sum->min += d.min;
    sum->hour += d.hour;
    sum->day += d.day;
}

static void CopyClock(Clock *dst, Clock *src)
{
    dst->day = src->day;
    dst->hour = src->hour;
    dst->min = src->min;
    dst->sec = src->sec;
}

/* C++ static constructors and destructors; syStart runs them through the pointers at the end of this file. */
void _init_dteapi_cc_f__Fv(void)
{
    ___ct__23CommonMemoryInformationFv(&CmiStatic);
    ___ct__6SCC_PCFv(&Scc_Pc_Static);
}

void _end_dteapi_cc_f__Fv(void)
{
    ___dt__23CommonMemoryInformationFv(&CmiStatic);
}

#pragma section SG_INIT_
void (*__init_dteapicc)(void) = _init_dteapi_cc_f__Fv;
#pragma section SG_END_
void (*__end_dteapicc)(void) = _end_dteapi_cc_f__Fv;
#pragma section
