/* modem.lib v25ter.obj: the V.250 "+" commands. Only +MS and +MA (modulation select) are supported. */
#ifdef __GNUC__
/* Host build only: -Wpedantic can reject V25terConf's unsigned short bit-fields; nothing calls PutIdentity. */
#pragma GCC diagnostic ignored "-Wpedantic"
#pragma GCC diagnostic ignored "-Wunused-function"
#endif
extern unsigned char Sregisters[80];
extern unsigned char S4_MASK;
extern unsigned long dp_mod_types;
extern unsigned char dp_max_rate;

int sprintf(char *out, const char *format, ...);
int strncmp(const char *a, const char *b, unsigned long n);
void _send_message__FPc(const char *text);
void _send_cr_lf__Fv(void);
void _set_dte_for_message__Fv(void);
unsigned long _ConvertTCISpeedToBps__FUc(unsigned char speed);
unsigned char _lestConvertDpRate__FUc(unsigned char rate);
unsigned char _read_parameter_fv__FPUlPPcc(unsigned long *value, char **cursor, char kind);
unsigned char _read_string__FPcPPcUc(char *out, char **cursor, unsigned char width);
unsigned short _vxd_dte_set_tx_data__FPPUc(unsigned char **buf);
void _vxd_dte_tx_data_done__FUs(unsigned short len);

#define SREG(n) (*(unsigned char *)(Sregisters + (n)))

/* the current +MS settings; below its highest bit, MS_MODS holds the +MA modulations */
#define MS_MODS (SREG(61) << 8 | SREG(60))
#define MS_TX_MIN SREG(62)
#define MS_TX_MAX SREG(63)
#define MS_RX_MIN SREG(64)
#define MS_RX_MAX SREG(65)

#define OK 1
#define ERROR 3

/* modulations */
#define BELL 0x001
#define V21 0x002
#define V23 0x004
#define V22 0x008
#define V22BIS 0x010
#define V32 0x020
#define V32BIS 0x040
#define V34 0x080
#define K56 0x100
#define V90 0x200

/* rate codes of the data pump */
#define R75 1
#define R300 2
#define R600 3
#define R1200 4
#define R2400 5
#define R4800 6
#define R9600 8
#define R14400 12
#define R32000 30
#define R56000 56
#define V34_MIN 5
#define V34_MAX 32
#define V90_RX_MIN 24
#define V90_RX_MAX 56
#define BAD_RATE 0xff

/* results of the parameter readers */
#define FIELD_VALUE 0
#define FIELD_EMPTY 1
#define FIELD_END 2

typedef struct {
    unsigned short reserved : 8;
    unsigned short bit7 : 1;
    unsigned short bit6 : 1;
    unsigned short bit4 : 1;
    unsigned short bit5 : 1;
    unsigned short bit3 : 1;
    unsigned short bit2 : 1;
    unsigned short bit1 : 1;
    unsigned short bit0 : 1;
} V25terConf;

typedef struct {
    unsigned char direct;
    unsigned char *write;
    unsigned short used;
    unsigned short room;
} Message;

/* the original has the v25ter_unused variables; no code here uses them */
unsigned char v25ter_unused0;
static unsigned char result;
unsigned char v25ter_unused2[106];
static Message message;
static char *cursor;
unsigned char v25ter_unused7c[8];
static char text[70];
static char crLf[3];

static char IsExtended(void);
static char IsAllowed(void);
static unsigned char Execute(void);
static char IsFclass(void);
static unsigned char Fclass(void);
static void ExecuteM(void);
static void CommandMA(void);
static void ReportMA(unsigned long mods);
static void SetMA(void);
static void CommandMS(void);
static void ReportRange(void);
static void PutSupported(void);
static void ReportMS(void);
static char PutModulation(unsigned long mods);
static void PutRate(unsigned char rate);
static void SetMS(void);
static unsigned long FindModulation(char *name);
static unsigned char RateUp(unsigned long bps);
static unsigned char RateDown(unsigned long bps);
static char StartMessage(char direct);
static char Put(char *s);
static void PutCrLf(void);
static void Flush(void);

void _send_message_to_dte__FPc(char *s)
{
    _send_message__FPc(s);
    _send_cr_lf__Fv();
}

unsigned char _v25terReadCommand__FPPUc(unsigned char **command)
{
    unsigned char ret;

    if (!StartMessage(0))
        return ERROR;
    cursor = (char *)*command;
    cursor++;
    if (IsExtended()) {
        if (IsAllowed())
            ret = Execute();
        else
            ret = ERROR;
    } else if (IsFclass()) {
        ret = Fclass();
    } else {
        ret = ERROR;
    }
    if (ret == 0)
        ret = ERROR;
    *command = (unsigned char *)cursor;
    Flush();
    return ret;
}

/* clears the modulations that are not in dp_mod_types or cannot run in the given ranges of rate codes;
   a maximum of 0 means no limit */
void _v25terRemoveModNotAuthorised__FPUlUcT2T2T2(unsigned long *mods, unsigned char txMin, unsigned char txMax,
                                                 unsigned char rxMin, unsigned char rxMax)
{
    if (txMax == 0)
        txMax = 0xff;
    if (rxMax == 0)
        rxMax = 0xff;
    *mods &= dp_mod_types;
    if (*mods & V90) {
        if (txMax < V34_MIN || rxMax < V90_RX_MIN || txMin > V34_MAX || rxMin > V90_RX_MAX)
            *mods &= ~V90;
    }
    if (*mods & K56) {
        if (txMax < V34_MIN || rxMax < R32000 || txMin > V34_MAX || rxMin > R56000)
            *mods &= ~K56;
    }
    if ((*mods & V34) && (txMax < V34_MIN || rxMax < V34_MIN || txMin > V34_MAX || rxMin > V34_MAX))
        *mods &= ~V34;
    if ((*mods & V32BIS) && (txMax < R4800 || txMin > R14400 || rxMax < R4800 || rxMin > R14400))
        *mods &= ~V32BIS;
    if ((*mods & V32) && (txMax < R4800 || txMin > R9600 || rxMax < R4800 || rxMin > R9600))
        *mods &= ~V32;
    if ((*mods & V22BIS) && (txMax < R1200 || txMin > R2400 || rxMax < R1200 || rxMin > R2400))
        *mods &= ~V22BIS;
    if ((*mods & V22) && (txMax < R1200 || txMin > R1200 || rxMax < R1200 || rxMin > R1200))
        *mods &= ~V22;
    /* V.23 is 1200 bps one way and 75 bps the other way */
    if ((*mods & V23)
        && ((txMax < R1200 && rxMax < R1200) || (txMin > R75 && rxMin > R75) || txMin > R1200 || rxMin > R1200
            || (txMin > R75 && txMax < R1200) || (rxMin > R75 && rxMax < R1200)))
        *mods &= ~V23;
    if ((*mods & V21) && (txMax < R300 || txMin > R300 || rxMax < R300 || rxMin > R300))
        *mods &= ~V21;
    if ((*mods & BELL)
        && (txMax < R300 || txMin > R1200 || rxMax < R300 || rxMin > R1200 || (txMax == R600 && txMin == R600)))
        *mods &= ~BELL;
}

void _v25terUpdateV25terPar__Fv(void)
{
}

unsigned long _v25terFindMaxBit__FUl(unsigned long mask)
{
    unsigned long bit = 0x80000000UL;
    unsigned char n = 31;

    while (!(mask & bit)) {
        if (n-- == 0)
            return 1;
        bit >>= 1;
    }
    return bit;
}

/* S36 as bit-fields */
V25terConf _v25terReportConf__Fv(void)
{
    V25terConf conf;
    V25terConf ret;
    V25terConf *dst;
    V25terConf *src;

    conf.bit0 = (SREG(36) & 0x01) ? 1 : 0;
    conf.bit1 = (SREG(36) & 0x02) ? 1 : 0;
    conf.bit2 = (SREG(36) & 0x04) ? 1 : 0;
    conf.bit3 = (SREG(36) & 0x08) ? 1 : 0;
    conf.bit4 = (SREG(36) & 0x10) ? 1 : 0;
    conf.bit5 = (SREG(36) & 0x20) ? 1 : 0;
    conf.bit6 = (SREG(36) & 0x40) ? 1 : 0;
    conf.bit7 = (SREG(36) & 0x80) ? 1 : 0;
    src = &conf;
    dst = &ret;
    dst->reserved = src->reserved;
    dst->bit7 = src->bit7;
    dst->bit6 = src->bit6;
    dst->bit4 = src->bit4;
    dst->bit5 = src->bit5;
    dst->bit3 = src->bit3;
    dst->bit2 = src->bit2;
    dst->bit1 = src->bit1;
    dst->bit0 = src->bit0;
    return ret;
}

static char IsExtended(void)
{
    switch (*cursor) {
    case 'A':
    case 'D':
    case 'E':
    case 'G':
    case 'I':
    case 'M':
    case 'T':
        return 1;
    }
    return 0;
}

static char IsAllowed(void)
{
    char ok = 0;

    if (!strncmp(cursor, "GCI", 3)) {
        ok = 1;
    } else if (SREG(31) & 0x40) {
        ok = 1;
    } else if ((SREG(24) & 0x08) && (SREG(24) & 0x10)) {
        if (*cursor == 'A' || !strncmp(cursor, "MS", 2) || !strncmp(cursor, "MA", 2))
            ok = 1;
    }
    return ok;
}

static unsigned char Execute(void)
{
    result = OK;
    switch (*cursor++) {
    case 'M':
        ExecuteM();
        break;
    default:
        return 0;
    }
    return result;
}

static char IsFclass(void)
{
    char found = 0;

    if (!strncmp(cursor, "FCLASS", 6))
        found = 1;
    return found;
}

/* no fax: the original returns an uninitialized value */
static unsigned char Fclass(void)
{
    unsigned char ret = ret;

    return ret;
}

static void ExecuteM(void)
{
    if (*cursor == 'S') {
        cursor++;
        CommandMS();
    } else if (*cursor == 'A') {
        cursor++;
        CommandMA();
    } else {
        result = ERROR;
    }
}

static void CommandMA(void)
{
    switch (*cursor++) {
    case '=':
        if (*cursor == '?') {
            cursor++;
            if (SREG(14) & 0x08)
                PutCrLf();
            ReportMA((unsigned short)dp_mod_types);
        } else {
            SetMA();
        }
        break;
    case '?':
        if (SREG(14) & 0x08)
            PutCrLf();
        ReportMA(MS_MODS);
        break;
    }
}

static void ReportMA(unsigned long mods)
{
    unsigned long rest;

    Put("+MA: ");
    rest = (mods - _v25terFindMaxBit__FUl(mods)) & dp_mod_types & ~BELL;
    Put("(");
    while (PutModulation(rest)) {
        rest -= _v25terFindMaxBit__FUl(rest);
        if (rest)
            Put(",");
    }
    Put(")");
    PutCrLf();
}

static void SetMA(void)
{
    unsigned long mods = 0;
    unsigned long wanted;
    unsigned long mod;
    unsigned char field;

    do {
        field = _read_string__FPcPPcUc(text, &cursor, 8);
        if (!field) {
            mod = FindModulation(text);
            if (!mod) {
                result = ERROR;
                break;
            }
            mods |= mod;
        }
    } while (field != FIELD_END);
    wanted = mods;
    _v25terRemoveModNotAuthorised__FPUlUcT2T2T2(&mods, MS_TX_MIN, MS_TX_MAX, MS_RX_MIN, MS_RX_MAX);
    if (mods >= _v25terFindMaxBit__FUl(MS_MODS) || wanted != mods) {
        result = ERROR;
    } else {
        SREG(60) = _v25terFindMaxBit__FUl(MS_MODS) | mods;
        SREG(61) = ((_v25terFindMaxBit__FUl(MS_MODS) | mods) & 0xff00) >> 8;
    }
}

static void CommandMS(void)
{
    switch (*cursor++) {
    case '=':
        if (*cursor == '?') {
            cursor++;
            if (SREG(14) & 0x08)
                PutCrLf();
            Put("+MS: ");
            ReportRange();
            PutCrLf();
        } else {
            SetMS();
        }
        break;
    case '?':
        if (SREG(14) & 0x08)
            PutCrLf();
        Put("+MS: ");
        ReportMS();
        PutCrLf();
        break;
    }
}

static void ReportRange(void)
{
    unsigned long rx;
    unsigned long tx;

    PutSupported();
    Put(",(0,1),");
    rx = _ConvertTCISpeedToBps__FUc(_lestConvertDpRate__FUc(dp_max_rate));
    tx = (dp_mod_types & (K56 | V90)) ? 33600 : rx;
    if (sprintf(text, "(0,300-%d),(0,300-%d),(0,300-%d),(0,300-%d)", (int)tx, (int)tx, (int)rx, (int)rx) > 70) {
        result = ERROR;
        return;
    }
    Put(text);
}

static void PutSupported(void)
{
    Put("(");
    if (dp_mod_types & V21)
        Put("V21");
    if (dp_mod_types & V22)
        Put(",V22");
    if (dp_mod_types & V22BIS)
        Put(",V22B");
    if (dp_mod_types & V23)
        Put(",V23C");
    if (dp_mod_types & V32)
        Put(",V32");
    if (dp_mod_types & V32BIS)
        Put(",V32B");
    if (dp_mod_types & V34)
        Put(",V34");
    if (dp_mod_types & K56)
        Put(",K56");
    if (dp_mod_types & V90)
        Put(",V90");
    Put(")");
}

static void ReportMS(void)
{
    if (!PutModulation(MS_MODS))
        Put("Unknown modulation");
    Put(",");
    if (!(SREG(66) & 0x80))
        Put("1,");
    else
        Put("0,");
    PutRate(MS_TX_MIN);
    Put(",");
    PutRate(MS_TX_MAX);
    Put(",");
    PutRate(MS_RX_MIN);
    Put(",");
    PutRate(MS_RX_MAX);
}

static char PutModulation(unsigned long mods)
{
    if (mods & V90)
        Put("V90");
    else if (mods & K56)
        Put("K56");
    else if (mods & V34)
        Put("V34");
    else if (mods & V32BIS)
        Put("V32B");
    else if (mods & V32)
        Put("V32");
    else if (mods & V22BIS)
        Put("V22B");
    else if (mods & V22)
        Put("V22");
    else if (mods & V23)
        Put("V23C");
    else if (mods & V21)
        Put("V21");
    else if (mods & BELL)
        Put("BELL");
    else
        return 0;
    return 1;
}

static void PutRate(unsigned char rate)
{
    char digits[12];

    if (!rate) {
        Put("0");
    } else {
        sprintf(digits, "%d", (int)_ConvertTCISpeedToBps__FUc(_lestConvertDpRate__FUc(rate)));
        Put(digits);
    }
}

/* +MS=modulation,automode,min tx,max tx,min rx,max rx */
static void SetMS(void)
{
    unsigned long mods;
    unsigned long value;
    unsigned char automode;
    unsigned long wanted;
    unsigned char txMin;
    unsigned char txMax;
    unsigned char rxMin;
    unsigned char rxMax;
    unsigned char field;

    field = _read_string__FPcPPcUc(text, &cursor, 8);
    if (field == FIELD_VALUE) {
        mods = FindModulation(text) & dp_mod_types;
        if (mods) {
            wanted = mods;
        } else {
            result = ERROR;
            return;
        }
    } else if (field == FIELD_EMPTY) {
        mods = _v25terFindMaxBit__FUl(MS_MODS);
        wanted = 0;
    } else if (field == FIELD_END) {
        result = ERROR;
        return;
    }
    field = _read_parameter_fv__FPUlPPcc(&value, &cursor, 'd');
    if (field == FIELD_VALUE) {
        if (value > 1) {
            result = ERROR;
            return;
        } else {
            automode = value ? 1 : 0;
        }
    } else {
        automode = !(SREG(66) & 0x80) ? 1 : 0;
    }
    field = _read_parameter_fv__FPUlPPcc(&value, &cursor, 'n');
    if (field == FIELD_VALUE) {
        txMin = RateUp(value);
        if (txMin == BAD_RATE) {
            result = ERROR;
            return;
        }
    } else {
        txMin = MS_TX_MIN;
    }
    field = _read_parameter_fv__FPUlPPcc(&value, &cursor, 'n');
    if (field == FIELD_VALUE) {
        txMax = RateDown(value);
        if (txMax == BAD_RATE || (txMax != 0 && txMin > txMax) || txMax > dp_max_rate) {
            result = ERROR;
            return;
        }
    } else {
        txMax = MS_TX_MAX;
    }
    field = _read_parameter_fv__FPUlPPcc(&value, &cursor, 'n');
    if (field == FIELD_VALUE) {
        rxMin = RateUp(value);
        if (rxMin == BAD_RATE) {
            result = ERROR;
            return;
        }
    } else {
        rxMin = MS_RX_MIN;
    }
    field = _read_parameter_fv__FPUlPPcc(&value, &cursor, 'n');
    if (field == FIELD_VALUE) {
        rxMax = RateDown(value);
        if (rxMax == BAD_RATE || (rxMax != 0 && rxMin > rxMax) || rxMax > dp_max_rate) {
            result = ERROR;
            return;
        }
    } else {
        rxMax = MS_RX_MAX;
    }
    /* mods is one bit: add every supported modulation with a lower bit */
    mods = (mods + mods - 1) & dp_mod_types;
    _v25terRemoveModNotAuthorised__FPUlUcT2T2T2(&mods, txMin, txMax, rxMin, rxMax);
    if ((wanted > 0 && !(mods & wanted)) || !mods || mods == BELL || (txMax < txMin && txMax != 0)) {
        result = ERROR;
    } else {
        SREG(60) = mods;
        SREG(61) = (mods & 0xff00) >> 8;
        if (!automode)
            SREG(66) |= 0x80;
        else
            SREG(66) &= ~0x80;
        MS_TX_MIN = txMin;
        MS_TX_MAX = txMax;
        MS_RX_MIN = rxMin;
        MS_RX_MAX = rxMax;
    }
}

static unsigned long FindModulation(char *name)
{
    if (!strncmp(name, "V21     ", 8))
        return V21;
    if (!strncmp(name, "V22     ", 8))
        return V22;
    if (!strncmp(name, "V22B    ", 8))
        return V22BIS;
    if (!strncmp(name, "V23C    ", 8))
        return V23;
    if (!strncmp(name, "V32     ", 8))
        return V32;
    if (!strncmp(name, "V32B    ", 8))
        return V32BIS;
    if (!strncmp(name, "V34     ", 8))
        return V34;
    if (!strncmp(name, "K56     ", 8))
        return K56;
    if (!strncmp(name, "V90     ", 8))
        return V90;
    return 0;
}

/* the slowest rate code that is not below bps; 0 if bps is 0, BAD_RATE if it is above 56000 */
static unsigned char RateUp(unsigned long bps)
{
    if (!bps)
        return 0;
    if (bps <= 75)
        return 1;
    if (bps <= 300)
        return 2;
    if (bps <= 600)
        return 3;
    if (bps <= 1200)
        return 4;
    if (bps <= 2400)
        return 5;
    if (bps <= 4800)
        return 6;
    if (bps <= 7200)
        return 7;
    if (bps <= 9600)
        return 8;
    if (bps <= 12000)
        return 11;
    if (bps <= 14400)
        return 12;
    if (bps <= 16800)
        return 13;
    if (bps <= 19200)
        return 14;
    if (bps <= 21600)
        return 21;
    if (bps <= 24000)
        return 22;
    if (bps <= 26400)
        return 23;
    if (bps <= 28000)
        return 24;
    if (bps <= 28800)
        return 25;
    if (bps <= 29333)
        return 26;
    if (bps <= 30667)
        return 28;
    if (bps <= 31200)
        return 29;
    if (bps <= 32000)
        return 30;
    if (bps <= 33333)
        return 31;
    if (bps <= 33600)
        return 32;
    if (bps <= 34000)
        return 33;
    if (bps <= 34667)
        return 34;
    if (bps <= 36000)
        return 35;
    if (bps <= 37333)
        return 36;
    if (bps <= 38000)
        return 37;
    if (bps <= 38667)
        return 39;
    if (bps <= 40000)
        return 40;
    if (bps <= 41333)
        return 41;
    if (bps <= 42000)
        return 42;
    if (bps <= 42667)
        return 43;
    if (bps <= 44000)
        return 44;
    if (bps <= 45333)
        return 45;
    if (bps <= 46000)
        return 46;
    if (bps <= 46667)
        return 47;
    if (bps <= 48000)
        return 48;
    if (bps <= 49333)
        return 49;
    if (bps <= 50000)
        return 50;
    if (bps <= 50667)
        return 51;
    if (bps <= 52000)
        return 52;
    if (bps <= 53333)
        return 53;
    if (bps <= 54000)
        return 54;
    if (bps <= 54667)
        return 55;
    if (bps <= 56000)
        return 56;
    return BAD_RATE;
}

/* the fastest rate code that is not above bps; an SDK bug: above 56000 it is 55 and not 56 */
static unsigned char RateDown(unsigned long bps)
{
    if (!bps)
        return 0;
    if (bps == 56000)
        return 56;
    if (bps >= 54666)
        return 55;
    if (bps >= 54000)
        return 54;
    if (bps >= 53333)
        return 53;
    if (bps >= 52000)
        return 52;
    if (bps >= 50666)
        return 51;
    if (bps >= 50000)
        return 50;
    if (bps >= 49333)
        return 49;
    if (bps >= 48000)
        return 48;
    if (bps >= 46666)
        return 47;
    if (bps >= 46000)
        return 46;
    if (bps >= 45333)
        return 45;
    if (bps >= 44000)
        return 44;
    if (bps >= 42666)
        return 43;
    if (bps >= 42000)
        return 42;
    if (bps >= 41333)
        return 41;
    if (bps >= 40000)
        return 40;
    if (bps >= 38666)
        return 39;
    if (bps >= 38000)
        return 37;
    if (bps >= 37333)
        return 36;
    if (bps >= 36000)
        return 35;
    if (bps >= 34666)
        return 34;
    if (bps >= 34000)
        return 33;
    if (bps >= 33600)
        return 32;
    if (bps >= 33333)
        return 31;
    if (bps >= 32000)
        return 30;
    if (bps >= 31200)
        return 29;
    if (bps >= 30666)
        return 28;
    if (bps >= 29333)
        return 26;
    if (bps >= 28800)
        return 25;
    if (bps >= 28000)
        return 24;
    if (bps >= 26400)
        return 23;
    if (bps >= 24000)
        return 22;
    if (bps >= 21600)
        return 21;
    if (bps >= 19200)
        return 14;
    if (bps >= 16800)
        return 13;
    if (bps >= 14400)
        return 12;
    if (bps >= 12000)
        return 11;
    if (bps >= 9600)
        return 8;
    if (bps >= 7200)
        return 7;
    if (bps >= 4800)
        return 6;
    if (bps >= 2400)
        return 5;
    if (bps >= 1200)
        return 4;
    if (bps >= 600)
        return 3;
    if (bps >= 300)
        return 2;
    if (bps >= 75)
        return 1;
    return BAD_RATE;
}

static char StartMessage(char direct)
{
    message.direct = direct;
    if (direct) {
        message.used = 0;
        message.room = _vxd_dte_set_tx_data__FPPUc(&message.write);
        if (!message.room)
            return 0;
        return 1;
    } else {
        _set_dte_for_message__Fv();
        return 1;
    }
}

static char Put(char *s)
{
    if (message.direct) {
        while (*s) {
            if (message.used < message.room) {
                *message.write++ = *s++;
                message.used++;
            } else {
                Flush();
                if (!StartMessage(1))
                    return 0;
            }
        }
        return 1;
    } else {
        _send_message__FPc(s);
        return 1;
    }
}

static void PutCrLf(void)
{
    crLf[0] = SREG(3);
    crLf[1] = S4_MASK;
    crLf[2] = 0;
    Put(crLf);
}

static void Flush(void)
{
    if (message.direct)
        _vxd_dte_tx_data_done__FUs(message.used);
}

/* Nothing calls this: SHC drops the code but keeps the strings, which end section C on the disc and in the SDK.
 * The name and the body are a guess. */
static void PutIdentity(void)
{
    Put("+GCAP : +FCLASS, +MS, +ES, +DS");
    Put("Sega");
    Put("BuiltIn Modem");
    Put("REV 1.000");
}
