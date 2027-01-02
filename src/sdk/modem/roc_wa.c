/* modem.lib roc_wa.obj: watches the data pump while it trains and picks a rate from its error readings. */
#ifdef __GNUC__
/* Host build only: the layout needs char bit-fields. */
#pragma GCC diagnostic ignored "-Wpedantic"
#endif
typedef union {
    unsigned char v;
    struct {
        unsigned char b7 : 1;
        unsigned char b6 : 1;
        unsigned char b5 : 1;
        unsigned char b4 : 1;
        unsigned char b3 : 1;
        unsigned char b2 : 1;
        unsigned char b1 : 1;
        unsigned char b0 : 1;
    } bit;
    unsigned char pad[4];
} Reg;

typedef union {
    unsigned char v;
    struct {
        unsigned char busy : 1;
        unsigned char high : 1;
        unsigned char write : 1;
        unsigned char : 1;
        unsigned char page : 4;
    } bit;
    unsigned char pad[4];
} RamReg;

/* the pump's registers: one byte in each longword */
typedef struct {
    Reg r00[9];
    Reg r09; /* b4: this side called */
    Reg r0a, r0b, r0c, r0d;
    Reg r0e[6];
    Reg abcode;
    Reg r15;
    Reg rxState, txState;
    Reg ramLow, ramHigh;
    Reg r1a, r1b;
    Reg ramAddress;
    RamReg ram;
} Pump;

typedef struct {
    unsigned char f07 : 1;
    unsigned char retraining : 1;
    unsigned char renegotiating : 1;
    unsigned char ownRetrain : 1;
    unsigned char ownRenegotiation : 1;
    unsigned char becameRetrain : 1;
    unsigned char progressed : 1;
    unsigned char : 1;
    unsigned char rdl : 1;
    unsigned char tableWritten : 1;
    unsigned char v34Ready : 1;
    unsigned char savedAutoRate : 1;
    unsigned char f13 : 1;
    unsigned char f12 : 1;
    unsigned char equalizerSeen : 1;
    unsigned char f10 : 1;
    unsigned char rest[3];
} RcFlags;

typedef struct {
    unsigned char autoConf : 1;
    unsigned char keepV34Limits : 1;
    unsigned char loadV90 : 1;
    unsigned char f04 : 1;
    unsigned char loadV34 : 1;
    unsigned char fallbackLimits : 1;
    unsigned char f01 : 1;
    unsigned char startedK56 : 1;
    unsigned char startedV90 : 1;
    unsigned char k56AsV34 : 1;
    unsigned char v90AsV34 : 1;
    unsigned char v90Checked : 1;
    unsigned char k56Window : 1;
    unsigned char k56Equalizer : 1;
    unsigned char f11 : 1;
    unsigned char autoConfTaken : 1;
    unsigned char controlCleared : 1;
    unsigned char limitAdjusted : 1;
    unsigned char retrainCounted : 1;
    unsigned char measure : 1;
    unsigned char fallback : 1;
    unsigned char rateSet : 1;
    unsigned char : 2;
    unsigned char f37 : 1;
    unsigned char state72 : 1;
    unsigned char f35 : 1;
    unsigned char k56Checked : 1;
    unsigned char v8Checked : 1;
    unsigned char v8Fix : 1;
    unsigned char renegotiationTimed : 1;
    unsigned char v34Timed : 1;
    unsigned char stallRecovery : 1;
    unsigned char stallCommand : 1;
    unsigned char : 6;
} K56Flags;

extern volatile Pump *rcdpi;
#define AUTO_RATE rcdpi->r15.bit.b0
extern RcFlags rcflags;
extern K56Flags k56flags;
extern unsigned char handshake_status;
extern unsigned char Wa5State;
extern unsigned char MaxV34TransmitSpeed;
extern unsigned char MaxV34ReceiveSpeed;
extern unsigned char AgressivityLevel;
extern unsigned short rate_seq_R1;
extern unsigned short K56_training_cnt;

unsigned short _read_dp_ram__FUsUc(unsigned short address, unsigned char size);
void _write_dp_ram__FUsT1Uc(unsigned short address, unsigned short value, unsigned char size);
void _setup_timer__FPUlUl(unsigned long *when, unsigned long ticks);
char _timer_expired__FUl(unsigned long when);
void _data_pump_error__Fv(unsigned long code);
void _newc__Fv(void);

#define PEEK(address, size) _read_dp_ram__FUsUc(address, size)
#define POKE(address, value, size) _write_dp_ram__FUsT1Uc(address, value, size)
/* pump RAM addresses */
#define TRAIN_PHASE 0x04d
#define ERROR_READING 0x20c
#define SYMBOL_RATE 0x2e3
#define RX_RATE 0x2e4
#define TX_RATE 0x2e5
#define RATE_CONTROL 0x3a5
#define MODULATIONS 0x401
#define MAX_RX_RATE 0x604
#define MAX_TX_RATE 0x605

/* echo training bytes for each V.34 symbol rate */
static const unsigned char trainTable[6][15] = {
    {32, 12, 7, 3, 2, 1, 0, 53, 5, 1},
    {0},
    {32, 16, 7, 4, 2, 1, 0, 160, 64, 16, 3, 1},
    {32, 22, 13, 8, 3, 2, 1, 0, 160, 80, 3, 2, 1},
    {32, 24, 16, 10, 8, 5, 3, 2, 1, 0, 48, 2, 2, 1},
    {32, 24, 16, 10, 8, 5, 3, 2, 1, 0, 74, 21, 3, 1, 1}
};

static unsigned char remoteBits;
static unsigned char remoteBitsHalf;
static unsigned char loudPeak;
static unsigned char v34Status;
unsigned long rocWaUnused1;
static unsigned long v34Error;
static unsigned long k56Error;
static unsigned long v90Error;
static unsigned long k56FallbackEnd;
static unsigned long remoteCaps;
static unsigned long peakRatio;
static unsigned char backOff;
static unsigned char lastRenegotiation;
static unsigned char lastTxState;
static unsigned char lastRxState;
static unsigned char lastAbcode;
unsigned char rocWaUnused2[5];
static unsigned short wa5Value;
static unsigned short symbolRate;
static unsigned short retrains;
unsigned long rocWaUnused3[3];
static unsigned long abcodeChanges;
unsigned long rocWaUnused4;
static unsigned long renegotiationEnd;
static unsigned long v34ProgressEnd;
unsigned char rocWaUnused5;

static void WriteTrainTable(void)
{
    unsigned char i;
    unsigned short address = 0x3b0;

    symbolRate = PEEK(SYMBOL_RATE, 1);
    for (i = 0; i < 15; i++)
        POKE(address++, trainTable[symbolRate][i], 1);
}

void _InitWaVariables__Fv(void)
{
    k56flags.startedV90 = 0;
    k56flags.startedK56 = 0;
    k56flags.keepV34Limits = 0;
    k56flags.fallbackLimits = 0;
    k56flags.v90Checked = 0;
    k56flags.k56AsV34 = 0;
    k56flags.v90AsV34 = 0;
    k56flags.k56Window = 0;
    k56flags.k56Equalizer = 0;
    k56flags.retrainCounted = 0;
    k56flags.limitAdjusted = 0;
    k56flags.controlCleared = 0;
    k56flags.state72 = 0;
    k56flags.f35 = 0;
    k56flags.k56Checked = 0;
    k56flags.v8Checked = 0;
    K56_training_cnt = 0;
    k56flags.measure = 0;
    k56flags.fallback = 0;
    k56flags.rateSet = 0;
    rcflags.tableWritten = 0;
    rcflags.v34Ready = 0;
    rcflags.progressed = 0;
    rcflags.equalizerSeen = 0;
    rcflags.becameRetrain = 0;
    retrains = 0;
    k56flags.v34Timed = 0;
    k56flags.stallRecovery = 0;
    k56flags.stallCommand = 0;
    lastAbcode = 0;
    if (rcdpi->r09.bit.b4 && (PEEK(0x304, 1) & 0x10))
        k56flags.v8Fix = 1;
    else
        k56flags.v8Fix = 0;
}

void _MonitorV8__Fv(void)
{
    unsigned char v;

    if (k56flags.v8Fix) {
        if ((v = PEEK(0x303, 1)) & 0x02)
            POKE(0x303, v & 0xfffd, 1);
        if (!k56flags.v8Checked && rcdpi->txState.v == 2) {
            k56flags.v8Checked = 1;
            if (PEEK(0x305, 1) & 0x01)
                POKE(0x335, 126, 1);
        }
    }
}

unsigned long _V90GetRemoteCaps__Fv(void)
{
    unsigned long caps = 0;
    unsigned long part;

    part = PEEK(0x6c1, 1);
    caps |= part;
    part = PEEK(0x6c2, 1);
    caps |= part << 8;
    part = PEEK(0x6c3, 1);
    caps |= part << 16;
    return caps;
}

static void CountRemoteBits(void)
{
    unsigned char v;
    unsigned char m;

    remoteBits = 0;
    v = PEEK(0x6ea, 1);
    for (m = 1; m < 64; m = m << 1) {
        if (v & m)
            remoteBits++;
    }
}

/* sets peakRatio to the peak level over the average, rounded down; 1 when that is more than 6 */
static unsigned char MeasurePeak(void)
{
    unsigned long average = 0;

    average += PEEK(0xa62, 2);
    average += PEEK(0xa61, 2);
    average += PEEK(0xa60, 2);
    average /= 3;
    peakRatio = PEEK(0xa63, 2) / average;
    return peakRatio > 6 ? 1 : 0;
}

/* adds up count error readings and shifts the sum right by shift; setting busy starts a reading. If one takes
   over half a second, reports code and returns from the calling function. */
#define SUM_ERRORS(sum, count, shift, code) \
    sum = 0; \
    rcdpi->ram.bit.page = ERROR_READING >> 8; \
    rcdpi->ramAddress.v = ERROR_READING & 0xff; \
    for (i = 0; i < count; i++) { \
        rcdpi->ram.bit.busy = 1; \
        _setup_timer__FPUlUl(&end, 50); \
        while (rcdpi->ram.bit.busy) { \
            if (_timer_expired__FUl(end)) { \
                _data_pump_error__Fv(code); \
                return; \
            } \
        } \
        high = rcdpi->ramHigh.v << 8; \
        sum += (unsigned short)(high | rcdpi->ramLow.v); \
    } \
    sum >>= shift

void _MonitorV90Train__Fv(void)
{
    unsigned short high;
    unsigned long end;
    unsigned char limit;
    unsigned char v;
    unsigned short code;
    unsigned short peak;
    unsigned short i;
    unsigned char rate;

    if (rcdpi->txState.v == 0xff)
        return;
    if (rcdpi->rxState.v == 0xff)
        return;
    if ((!k56flags.measure && AUTO_RATE == 1) || rcflags.becameRetrain) {
        k56flags.measure = 1;
        AUTO_RATE = 0;
    }
    if (rcdpi->txState.v > 0x21 && rcdpi->rxState.v > 0x22 && rcdpi->txState.v < 0x60)
        rcflags.progressed = 1;
    if (!k56flags.controlCleared && rcdpi->txState.v >= 0x21 && ((v = PEEK(RATE_CONTROL, 1)) & 0x04)) {
        k56flags.controlCleared = 1;
        POKE(RATE_CONTROL, v & 0xfffb, 1);
    }
    if (rcdpi->txState.v > 0x2f && !k56flags.v90Checked) {
        k56flags.v90Checked = 1;
        if (!(PEEK(MODULATIONS, 1) & 0x01)) {
            AUTO_RATE = rcflags.savedAutoRate;
            k56flags.v90AsV34 = 1;
            return;
        }
    }
    if (rcdpi->txState.v > 0x30 && !k56flags.limitAdjusted) {
        k56flags.limitAdjusted = 1;
        limit = PEEK(0x406, 1);
        POKE(0x406, limit & 0xff7f, 1);
    }
    if (!k56flags.state72 && rcdpi->txState.v == 0x48) {
        k56flags.state72 = 1;
        POKE(0x49, 0xd0, 1);
    }
    if (rcdpi->rxState.v != 0x62 || (PEEK(0x275, 2) & 0xff00) != 0x0e00)
        return;
    if (!k56flags.measure)
        return;
    if (k56flags.rateSet)
        return;
    SUM_ERRORS(v90Error, 400, 11, 4100);
    limit = PEEK(MAX_RX_RATE, 1);

    /* the best rate that the error allows and the far end supports; with none, rate stays unset */
#define TRY(limitError, n) (v90Error < limitError && (remoteCaps & (1 << (n - 1)))) rate = n
    if (remoteCaps = _V90GetRemoteCaps__Fv(), v90Error < 81 && (remoteCaps & (1 << 21)))
        rate = 22;
    else if TRY(113, 21);
    else if TRY(129, 20);
    else if TRY(145, 19);
    else if TRY(177, 18);
    else if TRY(189, 17);
    else if TRY(208, 16);
    else if TRY(216, 15);
    else if TRY(232, 14);
    else if TRY(246, 13);
    else if TRY(251, 12);
    else if TRY(262, 11);
    else if TRY(282, 10);
    else if TRY(288, 9);
    else if TRY(298, 8);
    else if TRY(309, 7);
    else if TRY(313, 6);
    else if TRY(317, 5);
    else if TRY(325, 4);
    else if TRY(335, 3);
    else if TRY(337, 2);
    else if TRY(341, 1);
    else
        k56flags.fallback = 1;
    CountRemoteBits();
    remoteBitsHalf = remoteBits >> 1;
    loudPeak = MeasurePeak();
    backOff = 0;
    code = PEEK(0x6c9, 2);
    peak = PEEK(0xa63, 2);

    if (code == 0x2000) {
        if (peak > 0x600 && rate > 5) {
            if (remoteBits <= 1)
                rate -= 1;
            else if (rate > 6)
                rate -= 2;
        }
    } else if ((code & 0xf000) == 0x2000) {
        if (peak > 1000 || peakRatio >= 4)
            backOff = remoteBits <= 1 ? 1 : 2;
    } else if ((code & 0xf000) == 0x3000 || (code & 0xf000) == 0x4000) {
        if (peak > 0x200 && remoteBits >= 2)
            backOff = remoteBits > 1 ? 2 : 0;
    }
#define STEP_DOWN(n) \
    if (rate > n) \
        rate -= n; \
    else \
        k56flags.fallback = 1
    STEP_DOWN(backOff);
    STEP_DOWN(remoteBitsHalf);
    STEP_DOWN(loudPeak);
    if (rate > 2 && AgressivityLevel == 0)
        rate -= 2;
    else if (rate > 1 && AgressivityLevel == 1)
        rate -= 1;
    STEP_DOWN(1);
    if (rate > limit)
        rate = limit;
    if (rate == 1)
        k56flags.fallback = 1;
    if (k56flags.fallback) {
        k56flags.v90AsV34 = 1;
        POKE(MODULATIONS, PEEK(MODULATIONS, 1) & 0xfffe, 1);
        POKE(0x6c0, PEEK(0x6c0, 1) & 0xfffe, 1);
        AUTO_RATE = 1;
    } else {
        POKE(RX_RATE, rate, 1);
    }
    k56flags.rateSet = 1;
}

void _MonitorK56Train__Fv(void)
{
    unsigned short high;
    unsigned short limit;
    unsigned long end;
    unsigned char v;
    unsigned char i;
    unsigned char top;
    unsigned short near;
    unsigned short far;
    char slow; /* set only for the three lowest rates; an SDK bug: unset for the others */

    if (rcdpi->txState.v == 0xff)
        return;
    if (rcdpi->rxState.v == 0xff)
        return;
    if (k56flags.fallback) {
        if (_timer_expired__FUl(k56FallbackEnd)) {
            POKE(0x53, 0xff, 1);
            k56flags.k56Window = 0;
        } else {
            return;
        }
    }
    if (rcdpi->txState.v > 0x21 && rcdpi->rxState.v > 0x22 && rcdpi->txState.v < 0x60)
        rcflags.progressed = 1;
    if (!k56flags.controlCleared && rcdpi->txState.v >= 0x21 && ((v = PEEK(RATE_CONTROL, 1)) & 0x04)) {
        k56flags.controlCleared = 1;
        POKE(RATE_CONTROL, v & 0xfffb, 1);
    }
    if (!k56flags.k56Window && rcdpi->txState.v >= 0x20 && rcdpi->txState.v <= 0x2f) {
        k56flags.k56Window = 1;
        if (k56flags.fallback) {
            k56flags.fallbackLimits = 1;
            POKE(0xafb, 0x7fff, 2);
            POKE(0xbfb, 0, 2);
            k56flags.k56AsV34 = 1;
            POKE(RX_RATE, 14, 1);
            AUTO_RATE = 1;
            return;
        }
    }
    if (rcdpi->txState.v > 0x2f) {
        if (k56flags.k56Window) {
            k56flags.k56Window = 0;
            if (!(PEEK(MODULATIONS, 1) & 0x01)) {
                k56flags.k56AsV34 = 1;
                return;
            }
            if (AUTO_RATE == 1) {
                k56flags.measure = 1;
                AUTO_RATE = 0;
            }
        }
    }
    if (rcdpi->txState.v > 0x30 && !k56flags.limitAdjusted) {
        k56flags.limitAdjusted = 1;
        limit = PEEK(0x406, 1);
        POKE(0x406, limit & 0xff7f, 1);
    }
    if (!k56flags.k56Checked && rcdpi->txState.v >= 0x47) {
        k56flags.k56Checked = 1;
        if ((PEEK(0x6ea, 1) & 0x3f) && (PEEK(0x368, 1) & 0x40)) {
            POKE(MODULATIONS, PEEK(MODULATIONS, 1) & 0xfffe, 1);
            POKE(0x276, 0, 1);
            _setup_timer__FPUlUl(&k56FallbackEnd, 10);
            k56flags.fallback = 1;
            return;
        }
    }
    if (!k56flags.k56Equalizer && rcdpi->txState.v >= 0x40 && rcdpi->txState.v <= 0x4f) {
        if (AUTO_RATE == 1)
            POKE(0xa29, PEEK(0xa29, 2), 2);
        k56flags.k56Equalizer = 1;
    }
    if (rcdpi->txState.v != 0x63 || PEEK(TRAIN_PHASE, 1) != 2)
        return;
    if (!k56flags.measure)
        return;
    if (!k56flags.rateSet) {
        SUM_ERRORS(k56Error, 50, 8, 4120);
        /* inferred dead store; it keeps the disc's register choice */
        if (0) {
            k56Error = RX_RATE;
        }

        if (top = PEEK(MAX_RX_RATE, 1), k56Error < 80 && top == 13) {
            POKE(RX_RATE, 11, 1);
        } else if (k56Error < 144 && top >= 12) {
            POKE(RX_RATE, 11, 1);
        } else if (k56Error < 149 && top >= 11) {
            POKE(RX_RATE, 11, 1);
        } else if (k56Error < 166 && top >= 10) {
            POKE(RX_RATE, 10, 1);
        } else if (k56Error < 176 && top >= 9) {
            POKE(RX_RATE, 9, 1);
        } else if (k56Error < 192 && top >= 8) {
            POKE(RX_RATE, 8, 1);
        } else if (k56Error < 208 && top >= 7) {
            POKE(RX_RATE, 7, 1);
        } else if (k56Error < 224 && top >= 6) {
            POKE(RX_RATE, 6, 1);
        } else if (k56Error < 229 && top >= 5) {
            POKE(RX_RATE, 5, 1);
        } else if (k56Error < 240 && top >= 4) {
            POKE(RX_RATE, 4, 1);
        } else if (k56Error < 256 && top >= 3) {
            POKE(RX_RATE, 3, 1);
            slow = 1;
        } else if (k56Error < 261 && top >= 2) {
            POKE(RX_RATE, 2, 1);
            slow = 1;
        } else if (k56Error < 272 && top >= 1) {
            POKE(RX_RATE, 1, 1);
            slow = 1;
        } else {
            k56flags.fallback = 1;
            POKE(MODULATIONS, PEEK(MODULATIONS, 1) & 0xfffe, 1);
            POKE(0x276, 0, 1);
        }
        if (slow) {
            near = PEEK(0x6a5, 2);
            far = PEEK(0x6a7, 2);
            if (near - far <= 10)
                k56flags.fallback = 1;
        }
        if (k56flags.fallback) {
            POKE(MODULATIONS, PEEK(MODULATIONS, 1) & 0xfffe, 1);
            POKE(0x276, 0, 1);
            _setup_timer__FPUlUl(&k56FallbackEnd, 10);
        }
        k56flags.rateSet = 1;
    }
}

/* sets wa5Value, the word for pump RAM 0x840, and returns 1; returns 0 and leaves it alone when
   the pair of rates has none */
static char PickWa5(unsigned char txRate, unsigned char symbols)
{
    char found;

    switch (txRate) {
    case 11:
        switch (symbols) {
        case 5:
            wa5Value = 0x5f2;
            found = 1;
            break;
        case 4:
            wa5Value = 0x2c8;
            found = 1;
            break;
        case 3:
            wa5Value = 0x4f5;
            found = 1;
            break;
        default:
            found = 0;
            break;
        }
        break;
    case 12:
        switch (symbols) {
        case 5:
            wa5Value = 0x54d;
            found = 1;
            break;
        case 4:
            wa5Value = 0x3ff;
            found = 1;
            break;
        default:
            found = 0;
            break;
        }
        break;
    default:
        found = 0;
        break;
    }
    return found;
}

/* Wa5State */
#define WA5_PICK 0
#define WA5_WRITE 1
#define WA5_WAIT 2
#define WA5_OFF 3

/* picks a value when txState is select and writes it when txState is write; if there is none, waits for txState
   to leave select before it picks again */
#define RUN_WA5(select, write) \
    switch (Wa5State) { \
    case WA5_PICK: \
        if (rcdpi->txState.v == select) { \
            if (PickWa5(PEEK(TX_RATE, 1), PEEK(SYMBOL_RATE, 1)) == 1) \
                Wa5State = WA5_WRITE; \
            else \
                Wa5State = WA5_WAIT; \
        } \
        break; \
    case WA5_WRITE: \
        if (rcdpi->txState.v == write) { \
            POKE(0x840, wa5Value, 2); \
            Wa5State = WA5_WAIT; \
        } \
        break; \
    case WA5_WAIT: \
        if (rcdpi->txState.v != select) \
            Wa5State = WA5_PICK; \
        break; \
    case WA5_OFF: \
        break; \
    }

void _MonitorV34Train__Fv(void)
{
    unsigned short high;
    unsigned char v;
    unsigned long end;
    unsigned char control;
    unsigned char i;
    unsigned char top;
    unsigned char rate;

    if ((rcdpi->txState.v & 0xf0) == 0x20) {
        if (!k56flags.v34Timed) {
            _setup_timer__FPUlUl(&v34ProgressEnd, 800);
            k56flags.v34Timed = 1;
            lastTxState = rcdpi->txState.v;
            lastRxState = rcdpi->rxState.v;
        } else if (lastTxState != rcdpi->txState.v || lastRxState != rcdpi->rxState.v) {
            _setup_timer__FPUlUl(&v34ProgressEnd, 800);
            lastTxState = rcdpi->txState.v;
            lastRxState = rcdpi->rxState.v;
        } else if (lastTxState == rcdpi->txState.v || lastTxState == rcdpi->rxState.v) {
            /* no progress for 8 s: poke the pump; none for 4 s more: call _newc, once */
            if (_timer_expired__FUl(v34ProgressEnd)) {
                if (!k56flags.stallRecovery) {
                    v = PEEK(0x52, 1);
                    POKE(0x52, v & 0xffdf, 1);
                    POKE(0x2ad, 0, 1);
                    k56flags.stallRecovery = 1;
                    _setup_timer__FPUlUl(&v34ProgressEnd, 400);
                } else if (!k56flags.stallCommand) {
                    _newc__Fv();
                    k56flags.stallCommand = 1;
                }
            }
        }
    } else {
        k56flags.v34Timed = 0;
        k56flags.stallRecovery = 0;
        k56flags.stallCommand = 0;
    }
    if (!k56flags.fallbackLimits && (k56flags.startedV90 || k56flags.startedK56)) {
        k56flags.fallbackLimits = 1;
        POKE(0xafb, 0x7fff, 2);
        POKE(0xbfb, 0, 2);
        AUTO_RATE = 1;
    }
    if (rcdpi->txState.v > 0x21 && rcdpi->rxState.v > 0x22 && rcdpi->txState.v < 0x60)
        rcflags.progressed = 1;
    if (!k56flags.controlCleared && !k56flags.startedV90 && !k56flags.startedK56 && rcdpi->txState.v >= 0x21 &&
        ((control = PEEK(RATE_CONTROL, 1)) & 0x04)) {
        k56flags.controlCleared = 1;
        POKE(RATE_CONTROL, control & 0xfffb, 1);
    }
    if (!k56flags.retrainCounted && rcdpi->txState.v > 0x22 && rcdpi->txState.v < 0x2a) {
        k56flags.retrainCounted = 1;
        retrains++;
        if (retrains <= 1) {
            rcflags.v34Ready = 0;
        } else {
            AUTO_RATE = rcflags.savedAutoRate;
            rcflags.v34Ready = 0;
        }
        k56flags.rateSet = 0;
        if (!(PEEK(0x11b, 1) & 0x20) && !(PEEK(0x11a, 1) & 0x01)) {
            Wa5State = WA5_PICK;
            if (!rcdpi->r09.bit.b4)
                POKE(0x101, 31, 1);
        } else {
            Wa5State = WA5_OFF;
        }
    }
    if (!k56flags.keepV34Limits && rcdpi->txState.v >= 0x30) {
        POKE(MAX_RX_RATE, MaxV34ReceiveSpeed, 1);
        POKE(MAX_TX_RATE, MaxV34TransmitSpeed, 1);
    }
    if (rcflags.tableWritten == 0 && AUTO_RATE == 1 && rcdpi->txState.v == 0x40) {
        v = PEEK(RATE_CONTROL, 1);
        POKE(RATE_CONTROL, v | 0x10, 1);
        WriteTrainTable();
        rcflags.tableWritten = 1;
    }
    if (rcdpi->txState.v == 0x63) {
        k56flags.retrainCounted = 0;
        if (!rcflags.v34Ready) {
            if ((v34Status = PEEK(0x39a, 1)) <= 4 || symbolRate < 3 || !(PEEK(0x382, 2) & 0x3ff0) ||
                !AUTO_RATE) {
                k56flags.measure = 0;
            } else {
                POKE(0xa29, 0x7800, 2);
                POKE(0xb29, 0x7f00, 2);
                AUTO_RATE = 0;
                k56flags.measure = 1;
            }
            rcflags.v34Ready = 1;
        }
        if (PEEK(TRAIN_PHASE, 1) == 2 && k56flags.measure && !k56flags.rateSet) {
            SUM_ERRORS(v34Error, 50, 8, 4140);
            top = PEEK(MAX_RX_RATE, 1);
            if (symbolRate == 5) {
                if (v34Error <= 42 && top == 14)
                    rate = 14;
                else if (v34Error <= 64 && top >= 13)
                    rate = 13;
                else if (v34Error <= 106 && top >= 12)
                    rate = 12;
                else if (v34Error <= 175 && top >= 11)
                    rate = 11;
                else if (v34Error <= 293 && top >= 10)
                    rate = 10;
                else if (v34Error <= 500 && top >= 9)
                    rate = 9;
                else if (v34Error <= 731 && top >= 8)
                    rate = 8;
                else if (v34Error <= 1150 && top >= 7)
                    rate = 7;
                else if (v34Error <= 1800 && top >= 6)
                    rate = 6;
                else
                    rate = 5;
            } else if (symbolRate == 4 || symbolRate == 3) {
                if (v34Error <= 46 && top >= 13 && symbolRate == 4)
                    rate = 13;
                else if (v34Error <= 64 && top >= 12)
                    rate = 12;
                else if (v34Error <= 146 && top >= 11)
                    rate = 11;
                else if (v34Error <= 265 && top >= 10)
                    rate = 10;
                else if (v34Error <= 450 && top >= 9)
                    rate = 9;
                else if (v34Error <= 750 && top >= 8)
                    rate = 8;
                else if (v34Error <= 1200 && top >= 7)
                    rate = 7;
                else if (v34Error <= 1850 && top >= 6)
                    rate = 6;
                else
                    rate = 5;
            }
            POKE(RX_RATE, rate, 1);
            k56flags.rateSet = 1;
        }
    }
    RUN_WA5(0x65, 0x67)
}

void _MonitorV32Train__Fv(void)
{
    if (rcdpi->r0c.bit.b3 || rcdpi->r0c.bit.b2) {
        rcflags.progressed = 1;
        handshake_status = 1;
        if (rcdpi->r09.bit.b4 == 1)
            rate_seq_R1 = PEEK(0x208, 2);
        else
            rate_seq_R1 = PEEK(0x204, 2);
    } else if (rcdpi->r0c.bit.b0) {
        handshake_status = 3;
        if (PEEK(0x208, 2) == 0x111)
            handshake_status = 7;
        rcdpi->r0c.bit.b0 = 0;
    } else if (rcdpi->r0d.bit.b5) {
        handshake_status = 8;
    } else if (rcdpi->r0d.bit.b4) {
        handshake_status = 9;
    } else if (rcdpi->r0d.bit.b3) {
        handshake_status = 10;
    } else if (rcdpi->r0c.bit.b7 || rcdpi->r0c.bit.b6 || rcdpi->r0c.bit.b5 || rcdpi->r0c.bit.b4) {
        handshake_status = 11;
    } else if (rcdpi->r0a.bit.b7) {
        handshake_status = 12;
    }
}

/* a renegotiation that hangs in one state for the given ticks turns into a retrain */
#define WATCH_RENEGOTIATION(ticks) \
    if (!k56flags.renegotiationTimed) { \
        _setup_timer__FPUlUl(&renegotiationEnd, ticks); \
        k56flags.renegotiationTimed = 1; \
        lastRenegotiation = rcdpi->txState.v; \
    } else if (lastRenegotiation == rcdpi->txState.v && _timer_expired__FUl(renegotiationEnd)) { \
        v = PEEK(0x45, 1); \
        POKE(0x45, v | 0x20, 1); \
        restarted = 1; \
    } else if (lastRenegotiation != rcdpi->txState.v) { \
        _setup_timer__FPUlUl(&renegotiationEnd, ticks); \
        lastRenegotiation = rcdpi->txState.v; \
    }

void _MonitorV34RR__Fv(void)
{
    char restarted = 0;
    unsigned char v;

    RUN_WA5(0x85, 0x87)
    if ((rcdpi->txState.v & 0xf0) == 0x80) {
        WATCH_RENEGOTIATION(500)
    }
    if (restarted == 1 || (rcdpi->txState.v & 0xf0) == 0x20) {
        _InitWaVariables__Fv();
        rcflags.becameRetrain = 1;
        rcflags.retraining = 1;
        rcflags.renegotiating = 0;
        if (rcflags.ownRenegotiation)
            rcflags.ownRetrain = 1;
    }
}

void _MonitorV90RR__Fv(void)
{
    char restarted = 0;
    unsigned char v;

    if (rcdpi->txState.v == 0x84 || rcdpi->txState.v == 0x85) {
        WATCH_RENEGOTIATION(200)
    }
    if (restarted == 1 || (rcdpi->txState.v & 0xf0) == 0x20) {
        _InitWaVariables__Fv();
        rcflags.becameRetrain = 1;
        rcflags.retraining = 1;
        rcflags.renegotiating = 0;
        k56flags.renegotiationTimed = 0;
        if (rcflags.ownRenegotiation)
            rcflags.ownRetrain = 1;
    }
}

void _WaV34Disc__Fv(void)
{
}

void _MonitorABcode__Fv(void)
{
    if (rcdpi->abcode.v != lastAbcode) {
        lastAbcode = rcdpi->abcode.v;
        abcodeChanges++;
    }
}
