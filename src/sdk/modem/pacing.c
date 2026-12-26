/* modem.lib pacing.obj: moves host data to and from the shared buffers at the line speed (C++ in the SDK). */
#ifdef __GNUC__
/* Host build only: the layout needs char and short bit-fields. */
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
    volatile unsigned char regs[120];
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
    unsigned char buf[256];
    unsigned char queue[1024];
    unsigned short left;
    unsigned short next;
    unsigned char *rd;
    unsigned char *wr;
    unsigned long frac;
} PacingInQ;

typedef struct {
    unsigned char queue[1024];
    unsigned char *head;
    unsigned char *tail;
    unsigned long held;
} PacingOutQ;

extern SCC_PC *glbScc_Pc;

void *memcpy(void *dst, const void *src, unsigned long n);
Result *_dteGetTxBuffer__FP16ddalDataTransfer(Transfer *t);
Result *_dteSetRxBuffer__FP16ddalDataTransfer(Transfer *t);
void _RxInCMDMode__6SCC_PCFv(SCC_PC *pc);
void _TxPrioCharBuff__6SCC_PCFv(SCC_PC *pc);
void _Close_TxBuffer__6SCC_PCFUc(SCC_PC *pc, unsigned char status);
void _FillSccBuffer__6SCC_PCFPUcUlPUl(SCC_PC *pc, unsigned char *data, unsigned long len, unsigned long *done);
void _CloseBuffTimeOut__6SCC_PCFv(SCC_PC *pc);
unsigned short _SwapByte__6SCC_PCFUs(SCC_PC *pc, unsigned short v);

unsigned char _Pace__9PacingInQFv(PacingInQ *q);
unsigned char _MoveInQ__9PacingInQFv(PacingInQ *q);
unsigned char _Pace__10PacingOutQFv(PacingOutQ *q);
unsigned char _MoveOutQ__10PacingOutQFv(PacingOutQ *q);
unsigned long _GetSCCFreeCount__10PacingOutQFv(PacingOutQ *q);

PacingInQ Static_PacingInQ;
PacingOutQ Static_PacingOutQ;

/* bytes per second for each speed code */
static const unsigned long rates[60] = {
    100,  100,  144,  288,  576,  864,   1152,  1440,  1728,  2016,  1920,  2592,  2880,   3168,   3360,
    3456, 3520, 3680, 3740, 3840, 4000,  4032,  4080,  4160,  4320,  4480,  4560,  4608,   4640,   4800,
    4960, 5040, 5120, 5280, 5440, 5520,  5600,  5760,  5920,  6000,  6080,  6240,  6400,   6480,   6560,
    6720, 6912, 7680, 8640, 9216, 11520, 13824, 15360, 27648, 55296, 82944, 82944, 110592, 110592, 110592
};

unsigned char pacing_unused0 = 0;
static volatile unsigned char pacingEvent = 0;
unsigned char pacing_unused2[14] = { 0 };
static unsigned long elapsed; /* ms */
static PacingInQ *inQ;
static PacingOutQ *outQ;

void _OpenPacing__Fv(void)
{
    inQ = &Static_PacingInQ;
    outQ = &Static_PacingOutQ;
}

void _ClosePacing__Fv(void)
{
    inQ = 0;
    outQ = 0;
}

void _MainPacingFunc__Fv(void)
{
    elapsed = 9;
    if (glbScc_Pc->cmi->mode.u.bits.command == 0)
        _Pace__10PacingOutQFv(outQ);
    else
        _RxInCMDMode__6SCC_PCFv(glbScc_Pc);
}

void _SecondPacingFunc__Fv(void)
{
    if (glbScc_Pc->cmi->mode.u.bits.command == 0)
        _Pace__9PacingInQFv(inQ);
    else
        _TxPrioCharBuff__6SCC_PCFv(glbScc_Pc);
}

PacingInQ *___ct__9PacingInQFv(PacingInQ *q)
{
    q->left = 0;
    q->next = 0;
    q->frac = 0;
    q->rd = q->wr = q->queue;
    return q;
}

void ___dt__9PacingInQFv(PacingInQ *q)
{
    (void)q;
}

unsigned char _Pace__9PacingInQFv(PacingInQ *q)
{
    if (glbScc_Pc->cmi->mode.u.bits.holdIn)
        return 0;
    if (glbScc_Pc->cmi->flushIn) {
        q->rd = q->wr = q->queue;
        q->next = q->left = 0;
        q->frac = 0;
    }
    glbScc_Pc->cmi->flushIn = 0;
    _MoveInQ__9PacingInQFv(q);
    return 1;
}

unsigned char _MoveSccBuffer__9PacingInQFv(PacingInQ *q)
{
    unsigned char moved;

    if (!glbScc_Pc->mem->tx[glbScc_Pc->cmi->bd->txIndex].st.bits.empty) {
        q->left = _SwapByte__6SCC_PCFUs(glbScc_Pc, glbScc_Pc->mem->tx[glbScc_Pc->cmi->bd->txIndex].length);
        memcpy(q->buf, (unsigned char *)glbScc_Pc->mem->tx[glbScc_Pc->cmi->bd->txIndex].data, q->left);
        q->next = 0;
        _Close_TxBuffer__6SCC_PCFUc(glbScc_Pc, 1);
        moved = 1;
    } else {
        moved = 0;
    }
    return moved;
}

/* modem to host */
unsigned char _MoveInQ__9PacingInQFv(PacingInQ *q)
{
    Transfer t;
    Result *res;
    unsigned long queued = 0;
    unsigned long budget;
    unsigned long scaled;
    unsigned long i;
    unsigned char *dst;
    unsigned short at;

    if (q->rd != q->wr)
        queued = q->wr - q->rd;
    scaled = elapsed * rates[glbScc_Pc->speed];
    budget = scaled / 1000;
    q->frac += scaled % 1000;
    if (q->frac >= 1000) {
        budget++;
        q->frac -= 1000;
    }
    if (glbScc_Pc->entering)
        budget = 128;
    while (queued != budget) {
        if (q->left == 0) {
            if (glbScc_Pc->entering)
                break;
            if (!_MoveSccBuffer__9PacingInQFv(q))
                break;
        }
        at = q->next;
        while (q->left != 0) {
            if (q->wr - q->queue == 1023)
                break;
            if (glbScc_Pc->cmi->mode.u.bits.holdIn)
                return 1;
            *q->wr++ = q->buf[at];
            queued++;
            q->next++;
            q->left--;
            if (queued == budget)
                break;
            at++;
        }
        if (q->wr - q->queue == 1023)
            break;
    }
    if (queued > 0) {
        t.data = q->rd;
        t.len = queued;
        res = _dteSetRxBuffer__FP16ddalDataTransfer(&t);
        if (res->len != queued) {
            dst = q->queue;
            q->rd += res->len;
            i = res->len;
            while (i < queued) {
                *dst++ = *q->rd++;
                i++;
            }
            q->rd = q->queue;
            q->wr = q->queue + queued - res->len;
        } else {
            q->rd = q->wr = q->queue;
        }
    }
    return 0;
}

PacingOutQ *___ct__10PacingOutQFv(PacingOutQ *q)
{
    q->head = q->tail = q->queue;
    q->held = 0;
    return q;
}

void ___dt__10PacingOutQFv(PacingOutQ *q)
{
    (void)q;
}

unsigned char _Pace__10PacingOutQFv(PacingOutQ *q)
{
    if (glbScc_Pc->cmi->mode.u.bits.holdOut)
        return 0;
    if (glbScc_Pc->cmi->flushOut) {
        q->head = q->tail = q->queue;
        q->held = 0;
    }
    _MoveOutQ__10PacingOutQFv(q);
    glbScc_Pc->cmi->flushOut = 0;
    return 1;
}

/* host to modem */
unsigned char _MoveOutQ__10PacingOutQFv(PacingOutQ *q)
{
    Result none;
    Transfer t;
    Result *res;
    unsigned long done;
    unsigned long budget;
    unsigned long room;
    unsigned long total;
    unsigned long scaled;
    SCC_PC *pc;

    done = 0, pc = glbScc_Pc;
    if (*pc->cmi->mode.pvalue && !pc->cmi->mode.u.bits.keep)
        return 1;
    scaled = elapsed * rates[pc->speed];
    budget = scaled / 1000;
    room = _GetSCCFreeCount__10PacingOutQFv(q);
    if (q->held + budget > room) {
        if (q->held > room)
            budget = 0;
        else
            budget = room - q->held;
    }
    if (budget != 0) {
        t.data = q->tail;
        if (q->held + budget >= 1024)
            budget = 1024 - q->held;
        t.len = budget;
        res = _dteGetTxBuffer__FP16ddalDataTransfer(&t);
    } else {
        res = &none;
        res->left = 1;
        res->len = 0;
    }
    total = res->len + q->held;
    q->held = 0;
    _FillSccBuffer__6SCC_PCFPUcUlPUl(glbScc_Pc, q->head, total, &done);
    q->head += done;
    if (done != total) {
        q->held = total - done;
        q->tail = q->queue + q->held;
        memcpy(q->queue, q->head, q->held);
        q->head = q->queue;
        return 4;
    }
    q->head = q->tail = q->queue;
    _CloseBuffTimeOut__6SCC_PCFv(glbScc_Pc);
    return 0;
}

unsigned long _GetSCCFreeCount__10PacingOutQFv(PacingOutQ *q)
{
    unsigned char i;
    unsigned long total = 0;

    (void)q;
    i = glbScc_Pc->cmi->bd->rxIndex;
    while (glbScc_Pc->mem->rx[i].st.bits.empty) {
        if (i == glbScc_Pc->cmi->bd->rxIndex)
            total += glbScc_Pc->cmi->mrblr - glbScc_Pc->cmi->bd->rxCount - 1;
        else
            total += glbScc_Pc->cmi->mrblr;
        i++;
        if (i == 8)
            i = 0;
        if (i == glbScc_Pc->cmi->bd->rxIndex)
            break;
    }
    return total;
}

void _SetPacingEvent__FUc(unsigned char event)
{
    pacingEvent = event;
}

unsigned char _GetPacingEvent__Fv(void)
{
    return pacingEvent;
}

void _StartMainPacingEvent__Fv(void)
{
    if (pacingEvent == 1) {
    }
}

/* C++ static constructors and destructors; syStart runs them through the pointers at the end of this file. */
void _init_pacing_cc_f__Fv(void)
{
    ___ct__9PacingInQFv(&Static_PacingInQ);
    ___ct__10PacingOutQFv(&Static_PacingOutQ);
}

void _end_pacing_cc_f__Fv(void)
{
    ___dt__10PacingOutQFv(&Static_PacingOutQ);
    ___dt__9PacingInQFv(&Static_PacingInQ);
}

#pragma section SG_INIT_
void (*__init_pacingcc)(void) = _init_pacing_cc_f__Fv;
#pragma section SG_END_
void (*__end_pacingcc)(void) = _end_pacing_cc_f__Fv;
#pragma section
