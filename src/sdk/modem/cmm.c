/* modem.lib cmm.obj: SCC_PC, the host's side of the shared serial port (C++ in the SDK). */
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
    volatile unsigned char other[60];
    volatile unsigned short mrblr;
    volatile unsigned char pad3e;
    volatile unsigned char rxIndex, txIndex;
    volatile unsigned char maskLo, maskHi;
    volatile unsigned char eventLo, eventHi;
    volatile unsigned char mdMask, mdIer;
    volatile unsigned char pad47, pad48;
    volatile unsigned char prioChar;
    volatile unsigned char cchar[6];
    volatile unsigned char prioCount;
    volatile unsigned char prio[16];
    volatile unsigned char cmdCount;
    volatile unsigned char cmd[16];
    volatile unsigned char baud, lcr, mcr, msr, mode;
    Packet rx[8];
    Packet tx[8];
    volatile unsigned char speed;
    volatile unsigned char cmdTx[128];
    volatile unsigned char cmdRx[128];
} SccMem;

/* pvalue points to the register's own value; the SDK uses it for the whole register, not for single bits */
typedef struct {
    union {
        unsigned char value;
        struct {
            unsigned char lcr : 1;
            unsigned char mcr : 1;
            unsigned char cmd : 1;
            unsigned char prio : 1;
            unsigned char cchar : 1;
            unsigned char : 1;
            unsigned char tx : 1;
            unsigned char rx : 1;
        } bits;
    } u;
    unsigned char *pvalue;
} Md;

typedef struct {
    union {
        unsigned char value;
        struct {
            unsigned char : 6;
            unsigned char rts : 1;
            unsigned char dtr : 1;
        } bits;
    } u;
    unsigned char *pvalue;
} Mcr;

typedef struct {
    union {
        unsigned char value;
        struct {
            unsigned char : 3;
            unsigned char intOff : 1;
            unsigned char keep : 1;
            unsigned char holdOut : 1;
            unsigned char command : 1;
            unsigned char holdIn : 1;
        } bits;
    } u;
    unsigned char *pvalue;
} Mode;

typedef struct {
    union {
        unsigned char value;
        struct {
            unsigned char : 1;
            unsigned char idle : 1;
            unsigned char : 6;
        } bits;
    } u;
    unsigned char *pvalue;
} SCC_Status;

typedef struct {
    union {
        unsigned short value;
        struct {
            unsigned short end : 1;
            unsigned short reject : 1;
            unsigned short : 6;
            unsigned short ch : 8;
        } bits;
    } u;
    unsigned char *pch, *pflags;
} CChar;

typedef union {
    unsigned char value;
    struct {
        unsigned char : 2;
        unsigned char parity : 3;
        unsigned char : 3;
    } bits;
} Lcr;

/* Lcr's parity */
#define LCR_PARITY_ODD 1
#define LCR_PARITY_EVEN 3
#define LCR_PARITY_MARK 5
#define LCR_PARITY_SPACE 7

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
    CChar cchar[3];
    Mode mode;
    Md mdMask;
    Lcr lcr;
    unsigned char ccharOn;
    Buffer_Descriptor_Pointer desc;
    Buffer_Descriptor_Pointer *bd;
    SCC_Status status;
    unsigned char flushOut, flushIn;
} CommonMemoryInformation;

typedef struct {
    volatile unsigned char entering; /* set while the switch to command mode drains the queue */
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
    unsigned char msr, brk, valid, idle;
} ModemStatus;

void *memcpy(void *dst, const void *src, unsigned long n);
void _MainPacingFunc__Fv(void);
Result *_dteGetTxBuffer__FP16ddalDataTransfer(Transfer *t);
Result *_dteSetRxBuffer__FP16ddalDataTransfer(Transfer *t);
void _dteSetModemStatusRegister__FP22dteModemStatusRegister(ModemStatus *s);
int _SendIntToDevice__23CommonMemoryInformationFv(CommonMemoryInformation *cmi);
void _Init_BD__25Buffer_Descriptor_PointerFv(Buffer_Descriptor_Pointer *bd);
void _Init_Tx_BD__25Buffer_Descriptor_PointerFv(Buffer_Descriptor_Pointer *bd);

void _GetControlChar__6SCC_PCFv(SCC_PC *pc);
unsigned char _RxBuffRdy__6SCC_PCFv(SCC_PC *pc);
/* results of _Check_char__6SCC_PCFc */
#define CCHAR_NONE 0 /* a plain character, or pc has no cmi */
#define CCHAR_REJECT 1 /* a control character to pull out of the data */
#define CCHAR_KEEP 2 /* a control character to leave in the data */
int _Check_char__6SCC_PCFc(SCC_PC *pc, char c);
void _Close_RxBuffer__6SCC_PCFUc(SCC_PC *pc, unsigned char status);
void _Delta_MSR__6SCC_PCFv(SCC_PC *pc);
void _Delta_MRBLR__6SCC_PCFv(SCC_PC *pc);
void _Delta_CChar__6SCC_PCFv(SCC_PC *pc);
void _SetMD_IER__6SCC_PCFP2Md(SCC_PC *pc, Md *md);
unsigned char _ModemStatus__6SCC_PCFv(SCC_PC *pc);
unsigned char _GetMCR__6SCC_PCFv(SCC_PC *pc);
void _SetMCR__6SCC_PCFP3Mcr(SCC_PC *pc, Mcr *mcr);
void _ResetDevice__6SCC_PCFv(SCC_PC *pc);
void _SetSCCStatus__6SCC_PCFP10SCC_Status(SCC_PC *pc, SCC_Status *status);
void _CloseBuffTimeOut__6SCC_PCFv(SCC_PC *pc);
unsigned char _Delta_MD__6SCC_PCFv(SCC_PC *pc);
unsigned char _GetMode__6SCC_PCFv(SCC_PC *pc);
unsigned char _SendInt__6SCC_PCFP2Md(SCC_PC *pc, Md *md);
unsigned char _AddParity__6SCC_PCFPUc(SCC_PC *pc, unsigned char *c);
unsigned short _SwapByte__6SCC_PCFUs(SCC_PC *pc, unsigned short v);

#pragma inline(Md_ct, Mcr_ct, Mode_ct, Status_ct)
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

static Mode *Mode_ct(Mode *r)
{
    r->pvalue = &r->u.value;
    *r->pvalue = 0;
    return r;
}

static SCC_Status *Status_ct(SCC_Status *r)
{
    r->pvalue = &r->u.value;
    return r;
}

SCC_PC *___ct__6SCC_PCFP23CommonMemoryInformation(SCC_PC *pc, CommonMemoryInformation *cmi)
{
    pc->cmi = cmi;
    pc->mem = cmi->mem;
    pc->entering = 0;
    pc->speed = 10;
    return pc;
}

SCC_PC *___ct__6SCC_PCFv(SCC_PC *pc)
{
    pc->cmi = 0;
    pc->entering = 0;
    pc->speed = 10;
    return pc;
}

void _SetCmi__6SCC_PCFP23CommonMemoryInformation(SCC_PC *pc, CommonMemoryInformation *cmi)
{
    pc->cmi = cmi;
    pc->mem = cmi->mem;
}

unsigned char _InitCom_Memory__6SCC_PCFv(SCC_PC *pc)
{
    SCC_Status unused;
    Md md;
    SCC_Status status;
    int i;
    volatile SccMem *mem;

    Status_ct(&unused);
    Md_ct(&md);
    Status_ct(&status);
    if (pc->cmi == 0)
        return 0;
    if (pc->mem->mode != 0x10) {
        pc->mem->pad47 = 0;
        pc->mem->mdIer = 0xff;
        pc->mem->maskLo = 0xff;
        pc->mem->maskHi = 0xff;
        _SendIntToDevice__23CommonMemoryInformationFv(pc->cmi);
        if (pc->mem->mdIer != 0)
            return 1;
    } else {
        pc->cmi->b = 1;
    }
    _Delta_MRBLR__6SCC_PCFv(pc);
    _Delta_CChar__6SCC_PCFv(pc);
    _Delta_MSR__6SCC_PCFv(pc);
    _Delta_MD__6SCC_PCFv(pc);
    pc->mem->pad3e = 0;
    _ResetDevice__6SCC_PCFv(pc);
    pc->mem->prioChar = 0;
    pc->mem->cmdCount = 0;
    for (i = 0; i < 16; i++)
        (mem = pc->mem)->cmd[i] = 0;
    pc->mem->baud = 10;
    pc->mem->mcr = 1;
    *status.pvalue = 0;
    _SetSCCStatus__6SCC_PCFP10SCC_Status(pc, &status);
    md.u.bits.lcr = 1;
    md.u.bits.mcr = 1;
    _SetMD_IER__6SCC_PCFP2Md(pc, &md);
    *pc->cmi->mdMask.pvalue = pc->mem->mdMask;
    if (pc->cmi->mdMask.u.bits.lcr == 0 || pc->cmi->mdMask.u.bits.mcr == 0)
        _SendIntToDevice__23CommonMemoryInformationFv(pc->cmi);
    return 0;
}

void _GetControlChar__6SCC_PCFv(SCC_PC *pc)
{
    unsigned char *p = (unsigned char *)pc->mem->cchar;
    int i;

    if (pc->cmi == 0)
        return;
    for (i = 0; i < 3; i++) {
        switch (i) {
        case 0:
            *pc->cmi->cchar[0].pflags = *p++;
            pc->cmi->cchar[0].u.bits.ch = *p++;
            pc->cmi->ccharOn = !pc->cmi->cchar[0].u.bits.end;
            break;
        case 1:
            *pc->cmi->cchar[1].pflags = *p++;
            pc->cmi->cchar[1].u.bits.ch = *p++;
            break;
        case 2:
            *pc->cmi->cchar[2].pflags = *p++;
            pc->cmi->cchar[2].u.bits.ch = *p++;
            break;
        }
    }
}

void _EnqueueDataInSccBuffer__6SCC_PCFPUcUl(SCC_PC *pc, unsigned char *data, unsigned long len)
{
    unsigned char *dst;

    if (pc->cmi == 0)
        return;
    dst = (unsigned char *)pc->mem->rx[pc->cmi->bd->rxIndex].data;
    dst += pc->cmi->bd->rxCount;
    if (pc->cmi->status.u.bits.idle == 1) {
        Md md;

        Md_ct(&md);
        pc->mem->mcr &= (unsigned char)~0x80;
        pc->cmi->status.u.bits.idle = 0;
        md.u.bits.mcr = 1;
        _SendInt__6SCC_PCFP2Md(pc, &md);
    }
    memcpy(dst, data, len);
    pc->cmi->bd->rxCount += (unsigned short)len;
    if (pc->cmi->bd->rxCount == pc->cmi->mrblr)
        _Close_RxBuffer__6SCC_PCFUc(pc, 0);
}

void _FillSccBuffer__6SCC_PCFPUcUlPUl(SCC_PC *pc, unsigned char *data, unsigned long len, unsigned long *done)
{
    unsigned long room;
    int kind;

    *done = 0;
    if (pc->cmi == 0)
        return;
    if (pc->cmi->mode.u.bits.holdOut) {
        _CloseBuffTimeOut__6SCC_PCFv(pc);
        return;
    }
    while (*done < len) {
        if (!_RxBuffRdy__6SCC_PCFv(pc))
            return;
        room = pc->cmi->mrblr - pc->cmi->bd->rxCount;
        if (room > len - *done)
            room = len - *done;
        if (pc->cmi->ccharOn) {
            unsigned long n = 0;
            Md md;

            Md_ct(&md);
            while (n < room && (kind = _Check_char__6SCC_PCFc(pc, data[n])) == CCHAR_NONE)
                n++;
            _EnqueueDataInSccBuffer__6SCC_PCFPUcUl(pc, data, n);
            *done += n;
            data += n;
            switch (kind) {
            case CCHAR_NONE:
                break;
            case CCHAR_REJECT:
                pc->mem->prioChar = *data++;
                (*done)++;
                _Close_RxBuffer__6SCC_PCFUc(pc, 0);
                md.u.bits.cchar = 1;
                _SendInt__6SCC_PCFP2Md(pc, &md);
                break;
            case CCHAR_KEEP:
                _EnqueueDataInSccBuffer__6SCC_PCFPUcUl(pc, data, 1);
                data++;
                (*done)++;
                _Close_RxBuffer__6SCC_PCFUc(pc, 4);
                break;
            }
        } else {
            _EnqueueDataInSccBuffer__6SCC_PCFPUcUl(pc, data, room);
            data += room;
            *done += room;
        }
    }
}

unsigned char _RxBuffRdy__6SCC_PCFv(SCC_PC *pc)
{
    if (pc->cmi == 0)
        return 0;
    return pc->mem->rx[pc->cmi->bd->rxIndex].st.bits.empty;
}

/* returns one of the CCHAR_ kinds */
int _Check_char__6SCC_PCFc(SCC_PC *pc, char c)
{
    int kind = CCHAR_NONE;
    int i;

    if (pc->cmi == 0)
        return CCHAR_NONE;
    for (i = 0; i < 3; i++) {
        if (i == 0) {
            if (pc->cmi->cchar[0].u.bits.end) {
                kind = CCHAR_NONE;
                break;
            }
            if (c == pc->cmi->cchar[0].u.bits.ch) {
                if (pc->cmi->cchar[0].u.bits.reject)
                    kind = CCHAR_REJECT;
                else
                    kind = CCHAR_KEEP;
                break;
            }
        } else if (i == 1) {
            if (pc->cmi->cchar[1].u.bits.end) {
                kind = CCHAR_NONE;
                break;
            }
            if (c == pc->cmi->cchar[1].u.bits.ch) {
                if (pc->cmi->cchar[1].u.bits.reject)
                    kind = CCHAR_REJECT;
                else
                    kind = CCHAR_KEEP;
                break;
            }
        } else if (i == 2) {
            if (pc->cmi->cchar[2].u.bits.end) {
                kind = CCHAR_NONE;
                break;
            }
            if (c == pc->cmi->cchar[2].u.bits.ch) {
                if (pc->cmi->cchar[2].u.bits.reject)
                    kind = CCHAR_REJECT;
                else
                    kind = CCHAR_KEEP;
                break;
            }
            break;
        }
    }
    return kind;
}

void _Close_RxBuffer__6SCC_PCFUc(SCC_PC *pc, unsigned char status)
{
    Md md;
    unsigned short i;
    unsigned char *data;
    Lcr *lcr;

    Md_ct(&md);
    if (pc->cmi == 0)
        return;
    if (pc->cmi->bd->rxCount == 0)
        return;
    lcr = &pc->cmi->lcr;
    if (lcr->bits.parity) {
        data = (unsigned char *)pc->mem->rx[pc->cmi->bd->rxIndex].data;
        for (i = 0; i < pc->cmi->bd->rxCount; i++)
            _AddParity__6SCC_PCFPUc(pc, &data[i]);
    }
    pc->mem->rx[pc->cmi->bd->rxIndex].st.all = status;
    pc->mem->rx[pc->cmi->bd->rxIndex].length = _SwapByte__6SCC_PCFUs(pc, pc->cmi->bd->rxCount);
    pc->cmi->bd->rxIndex++;
    if (pc->cmi->bd->rxIndex == 8)
        pc->cmi->bd->rxIndex = 0;
    pc->cmi->bd->rxCount = 0;
    pc->mem->rxIndex = pc->cmi->bd->rxIndex;
    md.u.bits.rx = 1;
    _SendInt__6SCC_PCFP2Md(pc, &md);
}

void _TxPrioCharBuff__6SCC_PCFv(SCC_PC *pc)
{
    static unsigned char prio[16];
    Md md;
    Transfer t;
    Result *r;

    Md_ct(&md);
    if (pc->mem->prioCount == 0)
        return;
    memcpy(prio, (unsigned char *)pc->mem->prio, pc->mem->prioCount);
    t.data = prio;
    t.len = pc->mem->prioCount;
    r = _dteSetRxBuffer__FP16ddalDataTransfer(&t);
    if (r->len != pc->mem->prioCount) {
        if (r->len != 0) {
            memcpy((unsigned char *)pc->mem->prio, (unsigned char *)pc->mem->prio + r->len,
                pc->mem->prioCount - r->len);
            pc->mem->prioCount -= r->len;
        }
    } else {
        md.u.bits.prio = 1;
        _SendInt__6SCC_PCFP2Md(pc, &md);
    }
}

void _RxCMD_CharBuff_Done__6SCC_PCFv(SCC_PC *pc)
{
    pc->mem->cmdCount = 0;
}

/* the made flags stand for the C++ guard of a local static object */
void _Delta_MSR__6SCC_PCFv(SCC_PC *pc)
{
    static ModemStatus s;
    static unsigned long made;

    made ? (void)0 : (void)made++;
    s.msr = _ModemStatus__6SCC_PCFv(pc);
    s.brk = 0;
    s.valid = 1;
    _dteSetModemStatusRegister__FP22dteModemStatusRegister(&s);
}

void _ResetBD__6SCC_PCFv(SCC_PC *pc)
{
    int i;

    if (pc->cmi == 0)
        return;
    pc->mem->txIndex = 0;
    pc->cmi->bd->txIndex = 0;
    pc->cmi->bd->pad7 = 0;
    for (i = 0; i < 8; i++) {
        pc->mem->tx[i].length = 0;
        pc->mem->tx[i].st.bits.empty = 1;
    }
    pc->cmi->flushIn = 1;
    _Init_Tx_BD__25Buffer_Descriptor_PointerFv(pc->cmi->bd);
}

void _Delta_MRBLR__6SCC_PCFv(SCC_PC *pc)
{
    if (pc->cmi == 0)
        return;
    pc->cmi->mrblr = _SwapByte__6SCC_PCFUs(pc, pc->mem->mrblr);
}

void _Delta_CChar__6SCC_PCFv(SCC_PC *pc)
{
    _GetControlChar__6SCC_PCFv(pc);
}

void _SetMD_IER__6SCC_PCFP2Md(SCC_PC *pc, Md *md)
{
    if (pc->cmi == 0)
        return;
    if (pc->cmi->mode.u.bits.intOff) {
        pc->mem->mdIer = 0;
        return;
    }
    pc->mem->mdIer |= *md->pvalue;
}

unsigned char _ModemStatus__6SCC_PCFv(SCC_PC *pc)
{
    return pc->mem->msr;
}

void _SetDTR__6SCC_PCFUc(SCC_PC *pc, unsigned char on)
{
    Mcr mcr;
    Md md;

    Mcr_ct(&mcr);
    Md_ct(&md);
    *mcr.pvalue = _GetMCR__6SCC_PCFv(pc);
    mcr.u.bits.dtr = on;
    _SetMCR__6SCC_PCFP3Mcr(pc, &mcr);
    md.u.bits.mcr = 1;
    _SendInt__6SCC_PCFP2Md(pc, &md);
}

unsigned char _GetMCR__6SCC_PCFv(SCC_PC *pc)
{
    return pc->mem->mcr;
}

void _SetMCR__6SCC_PCFP3Mcr(SCC_PC *pc, Mcr *mcr)
{
    pc->mem->mcr = *mcr->pvalue;
}

void _SetRTS__6SCC_PCFUc(SCC_PC *pc, unsigned char on)
{
    Mcr mcr;
    Md md;

    Mcr_ct(&mcr);
    Md_ct(&md);
    *mcr.pvalue = _GetMCR__6SCC_PCFv(pc);
    mcr.u.bits.rts = on;
    _SetMCR__6SCC_PCFP3Mcr(pc, &mcr);
    md.u.bits.mcr = 1;
    _SendInt__6SCC_PCFP2Md(pc, &md);
}

void _ResetDevice__6SCC_PCFv(SCC_PC *pc)
{
    int i;

    if (pc->cmi == 0)
        return;
    pc->mem->cmdCount = 0;
    pc->mem->rxIndex = 0;
    pc->cmi->bd->rxIndex = 0;
    pc->cmi->bd->pad6 = 0;
    for (i = 0; i < 8; i++) {
        pc->mem->rx[i].length = 0;
        pc->mem->rx[i].st.bits.empty = 1;
    }
    pc->mem->prioCount = 0;
    pc->mem->txIndex = 0;
    pc->cmi->bd->txIndex = 0;
    pc->cmi->bd->pad7 = 0;
    for (i = 0; i < 8; i++) {
        pc->mem->tx[i].length = 0;
        pc->mem->tx[i].st.bits.empty = 1;
    }
    _Init_BD__25Buffer_Descriptor_PointerFv(pc->cmi->bd);
}

void _SetSCCStatus__6SCC_PCFP10SCC_Status(SCC_PC *pc, SCC_Status *status)
{
    if (pc->cmi == 0)
        return;
    *pc->cmi->status.pvalue = *status->pvalue;
}

void _SetLCR__6SCC_PCFUc(SCC_PC *pc, unsigned char lcr)
{
    if (pc->cmi == 0)
        return;
    pc->mem->lcr = lcr;
    pc->cmi->lcr.value = lcr;
}

void _CloseBuffTimeOut__6SCC_PCFv(SCC_PC *pc)
{
    Md md;

    if (pc->cmi == 0)
        return;
    Md_ct(&md);
    _Close_RxBuffer__6SCC_PCFUc(pc, 0);
    pc->mem->mcr |= 0x80;
    pc->cmi->status.u.bits.idle = 1;
    md.u.bits.mcr = 1;
    _SendInt__6SCC_PCFP2Md(pc, &md);
}

void _Delta_BaudRate__6SCC_PCFUc(SCC_PC *pc, unsigned char baud)
{
    Md md;

    if (pc->cmi == 0)
        return;
    Md_ct(&md);
    pc->mem->baud = baud;
    md.u.bits.mcr = 1;
    _SetMD_IER__6SCC_PCFP2Md(pc, &md);
    _SendIntToDevice__23CommonMemoryInformationFv(pc->cmi);
}

unsigned char _Delta_MD__6SCC_PCFv(SCC_PC *pc)
{
    Mode old;

    if (pc->cmi == 0)
        return 0;
    Mode_ct(&old);
    *old.pvalue = *pc->cmi->mode.pvalue;
    *pc->cmi->mode.pvalue = _GetMode__6SCC_PCFv(pc);
    if (old.u.bits.holdOut ^ pc->cmi->mode.u.bits.holdOut) {
        if (pc->cmi->mode.u.bits.holdOut)
            _Close_RxBuffer__6SCC_PCFUc(pc, 0);
    }
    if (old.u.bits.command ^ pc->cmi->mode.u.bits.command) {
        if (pc->cmi->mode.u.bits.command) {
            pc->entering = 1;
            *pc->cmi->mode.pvalue = 0;
            if (pc->entering)
                _MainPacingFunc__Fv();
            pc->cmi->mode.u.bits.command = 1;
            pc->entering = 0;
        }
    }
    if (*old.pvalue != 0 && *pc->cmi->mode.pvalue == 0) {
        Md md;

        Md_ct(&md);
        pc->mem->mcr |= 0x80;
        pc->cmi->status.u.bits.idle = 1;
        md.u.bits.mcr = 1;
        _SendInt__6SCC_PCFP2Md(pc, &md);
    }
    return 1;
}

unsigned char _GetMode__6SCC_PCFv(SCC_PC *pc)
{
    return pc->mem->mode;
}

void _Close_TxBuffer__6SCC_PCFUc(SCC_PC *pc, unsigned char status)
{
    Md md;

    (void)status;
    Md_ct(&md);
    if (pc->cmi == 0)
        return;
    pc->mem->tx[pc->cmi->bd->txIndex].st.bits.empty = 1;
    pc->cmi->bd->txIndex++;
    if (pc->cmi->bd->txIndex == 8)
        pc->cmi->bd->txIndex = 0;
    pc->cmi->bd->txCount = 0;
    pc->mem->txIndex = pc->cmi->bd->txIndex;
    if (!pc->cmi->mode.u.bits.keep) {
        *md.pvalue = 0;
        md.u.bits.tx = 1;
        _SendInt__6SCC_PCFP2Md(pc, &md);
    }
}

void _PCRxBreak__6SCC_PCFv(SCC_PC *pc)
{
    static ModemStatus s;
    static unsigned long made;

    made ? (void)0 : (void)made++;
    s.msr = _ModemStatus__6SCC_PCFv(pc);
    s.brk = 1;
    s.valid = 1;
    _dteSetModemStatusRegister__FP22dteModemStatusRegister(&s);
}

void _RxInCMDMode__6SCC_PCFv(SCC_PC *pc)
{
    Md md;
    Transfer t;
    Result *r;

    Md_ct(&md);
    if (pc->mem->cmdCount != 0)
        return;
    t.data = (unsigned char *)pc->mem->cmd;
    t.len = 16;
    r = _dteGetTxBuffer__FP16ddalDataTransfer(&t);
    if (r->len == 0)
        return;
    pc->mem->cmdCount = r->len;
    md.u.bits.cmd = 1;
    _SendInt__6SCC_PCFP2Md(pc, &md);
}

unsigned char _SendInt__6SCC_PCFP2Md(SCC_PC *pc, Md *md)
{
    if (pc->cmi == 0)
        return 0;
    if (pc->cmi->mode.u.bits.intOff) {
        return 1;
    } else {
        _SetMD_IER__6SCC_PCFP2Md(pc, md);
        _SendIntToDevice__23CommonMemoryInformationFv(pc->cmi);
    }
    return 1;
}

unsigned char _AddParity__6SCC_PCFPUc(SCC_PC *pc, unsigned char *c)
{
    unsigned char odd = 0;
    Lcr *lcr;

    if (pc->cmi == 0)
        return 0;
    if (*c & 0x01)
        odd++;
    if (*c & 0x02)
        odd++;
    if (*c & 0x04)
        odd++;
    if (*c & 0x08)
        odd++;
    if (*c & 0x10)
        odd++;
    if (*c & 0x20)
        odd++;
    if (*c & 0x40)
        odd++;
    odd &= 1;
    lcr = &pc->cmi->lcr;
    switch (lcr->bits.parity) {
    case LCR_PARITY_ODD:
        if (odd == 0)
            *c |= 0x80;
        break;
    case LCR_PARITY_EVEN:
        if (odd != 0)
            *c |= 0x80;
        break;
    case LCR_PARITY_MARK:
        *c |= 0x80;
        break;
    case LCR_PARITY_SPACE:
        *c &= ~0x80;
        break;
    }
    return *c;
}

/* the shared words are already in host order on this build */
unsigned short _SwapByte__6SCC_PCFUs(SCC_PC *pc, unsigned short v)
{
    (void)pc;
    return v;
}

void _Close_Device__6SCC_PCFv(SCC_PC *pc)
{
    Md md;

    Md_ct(&md);
    *md.pvalue = 0xfe;
    _SendInt__6SCC_PCFP2Md(pc, &md);
}

void _DeltaDeviceRate__6SCC_PCFv(SCC_PC *pc)
{
    pc->speed = pc->mem->speed;
}

void _RestartDevice__6SCC_PCFv(SCC_PC *pc)
{
    static ModemStatus s;
    static unsigned long made;

    (void)pc;
    made ? (void)0 : (void)made++;
    s.valid = 0;
    _dteSetModemStatusRegister__FP22dteModemStatusRegister(&s);
}

void _SignalIdleState__6SCC_PCFv(SCC_PC *pc)
{
    static ModemStatus s;
    static unsigned long made;

    made ? (void)0 : (void)made++;
    s.msr = _ModemStatus__6SCC_PCFv(pc);
    s.brk = 0;
    s.idle = 1;
    s.valid = 1;
    _dteSetModemStatusRegister__FP22dteModemStatusRegister(&s);
}
