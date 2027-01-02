/* modem.lib roc_k56.obj: driver of the Rockwell data pump. Other modem objects reach the pump through these
   functions. */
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
    struct {
        unsigned char hi : 4;
        unsigned char lo : 4;
    } half;
    struct {
        unsigned char top : 2;
        unsigned char : 4;
        unsigned char low : 2;
    } ends;
    struct {
        unsigned char : 3;
        unsigned char low : 5;
    } five;
    unsigned char pad[4];
} Reg;

/* the pump's registers: one byte in each longword */
typedef struct {
    Reg rx;
    Reg volume; /* ends.top: speaker level */
    Reg r02, r03, r04, r05;
    Reg format;
    Reg r07, r08, r09, r0a;
    Reg tones;
    Reg r0c, r0d;
    Reg speed; /* five.low: rate */
    Reg status;
    Reg tx;
    Reg r11;
    Reg conf;  /* modulation and rate */
    Reg level; /* half.hi: attenuation, ends.low: clock source */
    Reg abcode;
    Reg r15, r16, r17;
    Reg ramLow, ramHigh;
    Reg r1a;
    Reg dtmf; /* half.lo: digit heard */
    Reg ramAddress;
    Reg ram; /* half.lo: page */
    Reg irq;
    Reg control;
} Pump;

#define TONE_C_ON rcdpi->r02.bit.b6
#define SELF_TEST_ON rcdpi->r02.bit.b5
#define FAR_LOOPED rcdpi->r02.bit.b2
#define FAR_ASKED rcdpi->r02.bit.b1
#define V54_ON rcdpi->r02.bit.b0
#define GUARD_ON rcdpi->r03.bit.b1
#define GUARD_FIRST rcdpi->r03.bit.b0
#define FIFO_ON rcdpi->r04.bit.b4
#define SHORT_TRAIN rcdpi->r04.bit.b0
#define EQUALIZER rcdpi->r05.bit.b3
#define RDL_ENABLE rcdpi->r07.bit.b7
#define RDL_ON rcdpi->r07.bit.b6
#define DIGITAL_LOOP rcdpi->r07.bit.b5
#define ANALOG_LOOP rcdpi->r07.bit.b3
#define OFF_HOOK rcdpi->r07.bit.b1
#define ASYNC_ON rcdpi->r08.bit.b7
#define RDL_RELEASE rcdpi->r08.bit.b4
#define RDL_GRANT rcdpi->r08.bit.b3
#define RDL_REQUEST rcdpi->r08.bit.b2
#define RETRAIN rcdpi->r08.bit.b1
#define RTS rcdpi->r08.bit.b0
#define NO_ANSWER_TONE rcdpi->r09.bit.b7
#define DTMF_DIAL rcdpi->r09.bit.b5
#define ORIGINATE rcdpi->r09.bit.b4
#define FLAG_HEARD rcdpi->r0a.bit.b6
#define TONE_A_HEARD rcdpi->tones.bit.b7
#define TONE_B_HEARD rcdpi->tones.bit.b6
#define TONE_C_HEARD rcdpi->tones.bit.b5
#define HEARD_2100 rcdpi->tones.bit.b4
#define HEARD_2225 rcdpi->tones.bit.b3
#define RX_WAITING rcdpi->r0c.bit.b1
#define TX_ROOM rcdpi->r0d.bit.b1
#define FAR_RETRAIN rcdpi->speed.bit.b7
#define FAR_RENEGOTIATION rcdpi->speed.bit.b5
#define DCD rcdpi->status.bit.b7
#define CTS rcdpi->status.bit.b5
#define DSR rcdpi->status.bit.b4
#define RING rcdpi->status.bit.b3
#define LOOPING rcdpi->status.bit.b2
#define RDL_SIGNAL rcdpi->status.bit.b0
#define AUTO_MODE rcdpi->r15.bit.b3
#define RENEGOTIATE rcdpi->r15.bit.b2
#define RATE_RANGE rcdpi->r15.bit.b0
#define DTMF_HEARD rcdpi->dtmf.bit.b6
#define DIGIT_READY rcdpi->dtmf.bit.b4
#define RAM_BUSY rcdpi->ram.bit.b7
#define RAM_HIGH rcdpi->ram.bit.b6
#define RAM_WRITE rcdpi->ram.bit.b5
#define TX_IRQ rcdpi->irq.bit.b5
#define TX_EMPTY rcdpi->irq.bit.b3
#define RX_IRQ rcdpi->irq.bit.b2
#define RX_FULL rcdpi->irq.bit.b0
#define STATUS_IRQ rcdpi->control.bit.b4
#define NEW_STATUS rcdpi->control.bit.b3
#define NEW_CONF rcdpi->control.bit.b0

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
    unsigned char savedRateRange : 1;
    unsigned char f13 : 1;
    unsigned char fallbackSeen : 1;
    unsigned char equalizerSeen : 1;
    unsigned char f10 : 1;
    unsigned char f27 : 1;
    unsigned char f26 : 1;
    unsigned char f25 : 1;
    unsigned char f24 : 1;
    unsigned char txIrqLater : 1;
    unsigned char savedTxIrq : 1;
    unsigned char savedRxIrq : 1;
    unsigned char savedStatusIrq : 1;
    unsigned char : 1;
    unsigned char f36 : 1;
    unsigned char savedFifo : 1;
    unsigned char inInterrupt : 1;
    unsigned char rxOnly : 1;
    unsigned char txOnly : 1;
    unsigned char irqOnLoss : 1;
    unsigned char carrierSeen : 1;
    unsigned char : 8;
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
    unsigned char loadPending : 1;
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
    unsigned char b11Timed : 1;
    unsigned char k56Checked : 1;
    unsigned char v8Checked : 1;
    unsigned char v8Fix : 1;
    unsigned char renegotiationTimed : 1;
    unsigned char v34Timed : 1;
    unsigned char stallRecovery : 1;
    unsigned char stallCommand : 1;
    unsigned char : 6;
} K56Flags;

typedef struct {
    unsigned short maker;
    unsigned char b2, b3, b4;
} k56flexinfotag;

typedef struct {
    unsigned char key, value;
} BytePair;

typedef struct {
    unsigned short key, value;
} WordPair;

typedef struct {
    unsigned char good, fair, poor;
} ByteLimits;

typedef struct {
    unsigned short good, fair, poor;
} WordLimits;

/* what the pump shows after a reset; only the ready words are tested */
typedef struct {
    unsigned short ready1c, ready1a;
    unsigned short w18, w16;
    unsigned char b15, pad;
    unsigned short conf, data;
    unsigned short w1a, w18b, w16b, w14, w12;
    unsigned short data2;
} ResetInfo;

/* conf values; the high nibble is the modulation, and V.90 has two: 0xe and 0xf */
#define CONF_CLASS 0xf0
#define CONF_V32 0x70
#define CONF_V32BIS_14400 0x76
#define CONF_TONE 0x80
#define CONF_DIAL 0x81
#define CONF_SILENCE 0x83
#define CONF_K56 0x90
#define CONF_V21 0xa0
#define CONF_AUTO 0xaa
#define CONF_V34 0xc0
#define CONF_V34_FIRST 0xc1
#define CONF_V34_LAST 0xce
#define CONF_V90 0xe0
#define IS_CLASS(c) ((rcdpi->conf.v & CONF_CLASS) == (c))
#define IS_V90 ((rcdpi->conf.v & CONF_V90) == CONF_V90)

/* modulation mask */
#define M_BELL 0x0001
#define M_V21 0x0002
#define M_V23 0x0004
#define M_V22 0x0008
#define M_V22BIS 0x0010
#define M_V32 0x0020
#define M_V32BIS 0x0040
#define M_V34 0x0080
#define M_K56 0x0100
#define M_V90 0x0200
#define M_NONE 0x8000
#define M_V21_CHANNEL2 0x00020000
#define M_V27TER 0x00040000
#define M_V29 0x00080000
#define M_V17 0x00100000
#define M_FAX 0x00ff0000
#define M_TRELLIS 0x800000UL

/* pump RAM addresses; SECOND is the offset from a filter's first set of coefficients to its second */
#define RAM_ROUND_TRIP 0x239
#define RAM_ERROR 0x20c
#define RAM_ERROR10 0x26f
#define RAM_TONE1 0x280
#define RAM_TONE2 0x282
#define RAM_V32_RATES 0x2c0
#define RAM_SYMBOL_RATE 0x2e3
#define RAM_RX_RATE 0x2e4
#define RAM_TX_RATE 0x2e5
#define RAM_V8_STATUS 0x302
#define RAM_V34_CONF 0x309
#define RAM_V34_RATES 0x382
#define RAM_RATE_CONTROL 0x3a5
#define RAM_TX_GAIN 0x3da
#define RAM_MAX_RX_RATE 0x604
#define RAM_MAX_TX_RATE 0x605
#define RAM_V90_CONF 0x6a2
#define RAM_K56_ERROR 0x810
#define RAM_RX_POWER 0xa00
#define RAM_FAR_ECHO 0xb52
#define FILTER_A 0x0aa1
#define FILTER_B 0x0aa7
#define FILTER_C 0x0aad
#define FILTER_C_PASS 0x0ab2
#define SECOND 0x0100

#define MS_PER_TICK 10
#define TICKS(ms) ((ms) / MS_PER_TICK)
#define UNITY_GAIN 0x4000
#define V32BIS_RATES 0x0880
#define OPT_AUTO 1
#define OPT_RANGE 2

/* dp_rdl_phase */
#define RDL_IDLE 0
#define RDL_LOOPED 2
#define RDL_ASKED 4
#define RDL_FAR_ASKED 5
#define RDL_FAR_LOOPED 6
#define RDL_PUMP_LOOPED 7
#define RDL_ENDING 8

/* results of _PostV8DownloadRamModule__Fv */
#define LOAD_WAITING 0
#define LOAD_DONE 1
#define LOAD_FAILED 2

/* results of the handshake and retrain monitors */
#define TRAIN_PENDING 1
#define TRAIN_RUNNING 2
#define TRAIN_CONNECTED 3
#define TRAIN_RENEGOTIATED 4
#define TRAIN_FAILED 5

#define PEEK(address, size) _read_dp_ram__FUsUc(address, size)
#define POKE(address, value, size) _write_dp_ram__FUsT1Uc(address, value, size)
#define START(timer, ms) _setup_timer__FPUlUl(&(timer), TICKS(ms))
#define ENDED(timer) _timer_expired__FUl(timer)

extern const unsigned char invert_byte_table[256];
extern unsigned short RamFlexPcmVersion;

unsigned char _dp_filter_test__Fv(void);
void _data_pump_error__Fv(unsigned long code);
void _target_dp_reset__Fc(char hold);
volatile unsigned char *_targetGetComMemInterfaceAddr__Fv(void);
unsigned char _target_HwFault__Fv(void);
void _target_dpNeedsHookControl__FUc(unsigned char on);
void _target_InstallDpIrq__FPFv_v(void (*handler)(void));
unsigned long _v25terFindMaxBit__FUl(unsigned long mask);
void _InitWaVariables__Fv(void);
void _MonitorV8__Fv(void);
void _MonitorV90Train__Fv(void);
void _MonitorK56Train__Fv(void);
void _MonitorV34Train__Fv(void);
void _MonitorV34RR__Fv(void);
void _MonitorV90RR__Fv(void);
unsigned long _ConvertTCISpeedToBps__FUc(unsigned char speed);
unsigned short _DspDbGetRamFlexPcmVersion__Fv(void);
void _MonitorV32Train__Fv(void);
void _WaV34Disc__Fv(void);
void _MonitorABcode__Fv(void);
char _InitialDownloadRamModule__Fv(void);
int _PostV8DownloadRamModule__Fv(void);
char _RamDownload__FUcT1cT1T3(unsigned char bank, unsigned char id, char wait, unsigned char custom, char request);
unsigned long _V90GetRemoteCaps__Fv(void);
void _setup_timer__FPUlUl(unsigned long *when, unsigned long ticks);
char _timer_expired__FUl(unsigned long when);
void _dce_interrupt__Fv(void);

/* error limits for each aggressivity level */
static const ByteLimits errorLimits[3] = {{0x14, 0x2c, 0x34}, {0x18, 0x30, 0x38}, {0x1c, 0x2c, 0x40}};
static const WordLimits k56Limits1[3] = {{0x1c00, 0x2000, 0x2500}, {0x1c00, 0x2000, 0x2500}, {0x1c00, 0x2000, 0x2500}};
static const WordLimits k56Limits0[3] = {{0x1c00, 0x2000, 0x2500}, {0x1c00, 0x2000, 0x2500}, {0x1c00, 0x2000, 0x2500}};

/* 0-9, A-D, *, # as the pump codes them */
static const unsigned char dtmfCodes[16] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 12, 13, 14, 15, 10, 11};

/* transmit gains past the 15 dB of the level register, in 1 dB steps */
static const unsigned short txGains[25] = {14602, 13014, 11598, 10337, 9213, 8211, 7318, 6522, 5813,
                                           5181,  4617,  4115,  3667,  3269, 2913, 2596, 2314, 2062,
                                           1838,  1638,  1460,  1301,  1159, 1033, 921};

/* DTMF low and high tone levels for each attenuation, by country table */
static const unsigned short dtmfLow1[17] = {8534, 8534, 7606, 6779, 6041, 5384, 4799, 4277, 3812,
                                            3397, 3028, 2698, 2405, 2143, 1910, 1702, 1517};
static const unsigned short dtmfHigh1[17] = {9575, 9575, 8534, 7606, 6779, 6041, 5384, 4799, 4277,
                                             3812, 3397, 3028, 2698, 2405, 2143, 1910, 1702};
static const unsigned short dtmfLow2[17] = {8056, 8056, 7180, 6400, 5704, 5083, 4530, 4038, 3598,
                                            3207, 2858, 2547, 2270, 2023, 1803, 1607, 1432};
static const unsigned short dtmfHigh2[17] = {10143, 10143, 9040, 8056, 7180, 6400, 5704, 5083, 4530,
                                             4038,  3598,  3207, 2858, 2547, 2270, 2023, 1803};
static const unsigned short dtmfLow3[17] = {6779, 6779, 6779, 6041, 5384, 4799, 4277, 3812, 3397,
                                            3028, 2698, 2405, 2143, 1910, 1702, 1517, 1352};
static const unsigned short dtmfHigh3[17] = {9575, 9575, 9575, 8534, 7606, 6779, 6041, 5384, 4799,
                                             4277, 3812, 3397, 3028, 2698, 2405, 2143, 1910};

/* V.32 rate signals by rate code (6: 4800 to 12: 14400 bit/s). v32UpTo allows that rate and
 * lower, v32From that rate and higher. */
static const WordPair v32UpTo[5] = {{6, 0x0d91}, {7, 0x0dd1}, {8, 0x0fd1}, {11, 0x0ff1}, {12, 0x0ff9}};
static const WordPair v32From[5] = {{6, 0x0ff9}, {7, 0x0bf9}, {8, 0x0bb9}, {11, 0x09b9}, {12, 0x0999}};
static const WordPair v34UpTo[15] = {{5, 0x0001},  {6, 0x0003},  {7, 0x0007},  {8, 0x000f},  {11, 0x001f},
                                     {12, 0x003f}, {13, 0x007f}, {14, 0x00ff}, {21, 0x01ff}, {22, 0x03ff},
                                     {23, 0x07ff}, {25, 0x0fff}, {29, 0x1fff}, {30, 0x1fff}, {32, 0x3fff}};
static const WordPair v34From[15] = {{5, 0x3fff},  {6, 0x3ffe},  {7, 0x3ffc},  {8, 0x3ff8},  {11, 0x3ff0},
                                     {12, 0x3fe0}, {13, 0x3fc0}, {14, 0x3f80}, {21, 0x3f00}, {22, 0x3e00},
                                     {23, 0x3c00}, {25, 0x3800}, {29, 0x3000}, {30, 0x2000}, {32, 0x2000}};

/* rate code to the pump's rate index */
static const BytePair v34Index[15] = {{5, 1},  {6, 2},   {7, 3},   {8, 4},   {11, 5},  {12, 6},  {13, 7}, {14, 8},
                                      {21, 9}, {22, 10}, {23, 11}, {25, 12}, {29, 13}, {30, 13}, {32, 14}};
static const BytePair k56Index[14] = {{30, 1}, {32, 1}, {33, 2}, {35, 3},  {37, 4},  {40, 5},  {42, 6},
                                      {44, 7}, {46, 8}, {48, 9}, {50, 10}, {52, 11}, {54, 12}, {56, 13}};
static const BytePair v90Index[22] = {{24, 1},  {26, 2},  {28, 3},  {30, 4},  {31, 5},  {34, 6},  {35, 7},  {36, 8},
                                      {39, 9},  {40, 10}, {41, 11}, {43, 12}, {44, 13}, {45, 14}, {47, 15}, {48, 16},
                                      {49, 17}, {51, 18}, {52, 19}, {53, 20}, {55, 21}, {56, 22}};

static const unsigned long symbolRates[6] = {2400, 1000, 2800, 3000, 3200, 3429};

#define NO_RATE 255

/* rate index to rate code */
static unsigned char v34Rates[15] = {NO_RATE, 5, 6, 7, 8, 11, 12, 13, 14, 21, 22, 23, 25, 29, 32};
static unsigned char k56Rates[15] = {NO_RATE, 30, 33, 35, 37, 40, 42, 44, 46, 48, 50, 52, 54, 56, NO_RATE};
static unsigned char v90Rates[24] = {NO_RATE, 24, 26, 28, 30, 31, 34, 35, 36, 39, 40, 41,
                                     43,  44, 45, 47, 48, 49, 51, 52, 53, 55, 56, NO_RATE};

volatile Pump *rcdpi;
RcFlags rcflags;
K56Flags k56flags;
unsigned char handshake_status;
unsigned char Wa5State;
unsigned char volume_state;
unsigned char MaxV34TransmitSpeed;
unsigned char MaxK56TransmitSpeed;
unsigned char MaxV34ReceiveSpeed;
unsigned char MaxK56ReceiveSpeed;
unsigned char MaxV90ReceiveSpeed;
unsigned char AgressivityLevel;
unsigned char K56options;
unsigned short TxLevelGain;
unsigned short rate_seq_R1;
unsigned short rate_seq_R2;
unsigned short rate_seq_R3;
unsigned short e_seq;
unsigned short K56_training_cnt;
unsigned long v34options;
k56flexinfotag K56flexRemoteInfo;
unsigned short rate_mask;
unsigned char handshake_flag;
unsigned char dp_rdl_phase;
char dtmf_tone_detected;
unsigned char v8bis_dual_detected;
unsigned char v8bis_signal_detected;
unsigned char tst_initial_ASYN;
unsigned char tst_initial_V54PE;
unsigned char tst_initial_TXCLK;
unsigned long detect_v21_timer;
unsigned short filter_freq[3];
char tonec_at_1650;
char tonec_at_2100;

static ResetInfo resetInfo;
static char hookHeld; /* only ever set to 0 */
static unsigned char unused1;
static unsigned char ringOn, ringOff;
static unsigned char unused2[6];
static unsigned long pulseEnd;
static char txQueued; /* never set */
static unsigned char dataMode, dataOption, dataSpeed;
static unsigned long txIrqAt;
static char clearDownStarted;
static unsigned char toneDetectors;
static unsigned char echoScale; /* never set */
static unsigned char txLevel;
static unsigned char trainOptions;
static unsigned long rateSequence;
static unsigned long hookTimer;
static unsigned long retrainTimer;
static unsigned long retrainsStarted, renegotiationsStarted;
static unsigned long retrainsSeen, renegotiationsSeen;
static unsigned long handshakeEnd;
static unsigned long clearDownEnd;
static unsigned long b11Timer;
static unsigned long v8Status;
static unsigned long limit;

void _dp_init_data_pump__FUcT1(unsigned char opt1, unsigned char opt2);
void _dp_set_modulation_type__FUlUcT2T2T2(unsigned long mask, unsigned char minRate, unsigned char maxRate,
                                          unsigned char minRx, unsigned char maxRx);
void _dp_init_handshake__Fv(void);
void _dp_reset_tone_detectors__Fv(void);
char _dp_set_tone_detector__FUs(unsigned short hz);
unsigned short _dp_read_rec_level__Fv(void);
char _dp_carrier_detect__Fv(void);
unsigned short _read_dp_ram__FUsUc(unsigned short address, unsigned char size);
void _write_dp_ram__FUsT1Uc(unsigned short address, unsigned short value, unsigned char size);
void _newc__Fv(void);
void _dp_interrupt__Fv(void);
void _dp_enter_local_analog_loop__Fv(void);
void _dp_stop_local_analog_loop__Fv(void);
void _dp_set_async_mode__Fv(void);
void _dp_enable_data_mode__FUcT1T1(unsigned char mode, unsigned char option, unsigned char speed);
void _dp_disable_data_mode__Fv(void);
unsigned char _dp_get_tx_bit_rate__Fv(void);
unsigned char _dp_get_rx_bit_rate__Fv(void);
char _dp_test_irq_pending__Fv(void);
static void readRateSequence(char trained);
static char isFaxConf(void);
static unsigned long readV8Status(void);
static void writeFilter(unsigned short base, unsigned short b0, unsigned short b1, unsigned short b2,
                        unsigned short a1, unsigned short a2);
static void writeDetector(unsigned short detector, unsigned short gain, unsigned short threshold, unsigned short up,
                          unsigned short down);
static void setToneC1650(void);

/* read resetInfo.field from the register at reg and the next one, low byte first; leaves reg at the second */
#define READ_WORD(field)       \
    resetInfo.field = *reg;    \
    reg += 4;                  \
    resetInfo.field |= *reg << 8

char _dp_hardware_reset__Fv(void)
{
    unsigned char tries = 3;
    unsigned char failed = 0;
    const volatile unsigned char *reg;

    _target_InstallDpIrq__FPFv_v(0);
    while (tries) {
        _target_dp_reset__Fc(1);
        START(limit, 40);
        while (!ENDED(limit))
            ;
        _target_dp_reset__Fc(0);
        START(limit, 150);
        for (;;) {
            if (ENDED(limit)) {
                failed = 1;
                break;
            }
            reg = &rcdpi->r1a.v;
            READ_WORD(ready1a);
            reg += 4;
            READ_WORD(ready1c);
            if (resetInfo.ready1c == 0xea3c || resetInfo.ready1a == 0x5536)
                break;
        }
        tries--;
        if (failed) {
            if (tries)
                failed = 0;
        } else {
            tries = 0;
        }
    }
    if (failed) {
        _data_pump_error__Fv(1100);
        return 0;
    }

    reg = &rcdpi->r16.v;
    READ_WORD(w16);
    reg += 4;
    READ_WORD(w18);
    reg = &rcdpi->abcode.v;
    resetInfo.b15 = reg[4];
    reg = &rcdpi->conf.v;
    READ_WORD(conf);
    resetInfo.data = rcdpi->rx.v;
    reg = &rcdpi->r11.v;
    resetInfo.data |= *reg << 8;
    (void)rcdpi->tx.v;
    while (!TX_EMPTY) {
        if (ENDED(limit)) {
            _data_pump_error__Fv(1120);
            return 0;
        }
    }

    reg = &rcdpi->conf.v;
    READ_WORD(w12);
    reg += 4;
    READ_WORD(w14);
    reg += 4;
    READ_WORD(w16b);
    reg += 4;
    READ_WORD(w18b);
    reg += 4;
    READ_WORD(w1a);
    resetInfo.data2 = rcdpi->rx.v;
    reg = &rcdpi->r11.v;
    resetInfo.data2 |= *reg << 8;
    (void)rcdpi->tx.v;
    while (!ENDED(limit))
        ;
    return 1;
}

void _dp_go_to_stop_mode__Fv(void)
{
    rcdpi->r15.bit.b5 = 0;
    rcdpi->r15.bit.b4 = 0;
    rcdpi->r15.bit.b7 = 1;
    rcdpi->r15.bit.b6 = 1;
    NEW_CONF = 1;
}

void _dp_reset_data_pump__Fv(void)
{
    _dp_init_data_pump__FUcT1(43, 48);
}

void _dp_init_data_pump__FUcT1(unsigned char opt1, unsigned char opt2)
{
    (void)opt1;
    (void)opt2;
    (void)unused1;
    (void)unused2;
    (void)k56Index;
    if (_dp_hardware_reset__Fv()) {
        _InitialDownloadRamModule__Fv();
        rcdpi->control.bit.b2 = 0;
        STATUS_IRQ = 0;
        RX_IRQ = 0;
        TX_IRQ = 0;
        rcflags.inInterrupt = 0;
        rcflags.f07 = 0;
        k56flags.autoConf = 0;
        k56flags.f04 = 0;
        k56flags.loadV90 = 0;
        k56flags.loadV34 = 0;
        k56flags.loadPending = 0;
        k56flags.autoConfTaken = 0;
        k56flags.f01 = 0;
        v8Status = 0;
        dp_rdl_phase = RDL_IDLE;
        tonec_at_1650 = 0;
        tonec_at_2100 = 0;
        _dp_reset_tone_detectors__Fv();
        rcdpi->r09.bit.b2 = 0;
        rcdpi->r05.bit.b4 = 0;
        POKE(0x6a9, 7, 1);
        START(hookTimer, 5000);
        hookHeld = 0;
        ORIGINATE = 1;
        _newc__Fv();
    }
}

void _dp_set_originate__Fv(void)
{
    ORIGINATE = 1;
    _target_dpNeedsHookControl__FUc(0);
}

void _dp_set_answer__Fv(void)
{
    ORIGINATE = 0;
    _target_dpNeedsHookControl__FUc(0);
}

/* attenuates by level - 3 dB, or not at all up to level 3; the register covers 15 dB, the gain word the rest */
void _dp_set_tx_level__FUc(unsigned char level)
{
    unsigned short extra;

    txLevel = level;
    if (level > 3)
        level -= 3;
    else
        level = 0;
    if (level > 15) {
        extra = level - 15;
        if (extra > 50U)
            extra = 50;
        TxLevelGain = txGains[extra - 1];
        POKE(RAM_TX_GAIN, TxLevelGain, 2);
        rcdpi->level.half.hi = 15;
    } else {
        TxLevelGain = UNITY_GAIN;
        POKE(RAM_TX_GAIN, UNITY_GAIN, 2);
        rcdpi->level.half.hi = level;
    }
    _newc__Fv();
}

void _dp_set_ceq__FUc(unsigned char on)
{
    if (on)
        EQUALIZER = 1;
    else
        EQUALIZER = 0;
}

void _dp_set_guard_tone__FUc(unsigned char tone)
{
    if (tone == 0) {
        GUARD_ON = 0;
    } else {
        GUARD_ON = 1;
        if (tone == 1)
            GUARD_FIRST = 1;
        else if (tone == 2)
            GUARD_FIRST = 0;
    }
}

void _dp_set_v13__Fv(void)
{
}

void _dp_disable_v25_answer_tone__Fv(void)
{
    NO_ANSWER_TONE = 1;
}

void _dp_enable_v25_answer_tone__Fv(void)
{
    NO_ANSWER_TONE = 0;
}

void _dp_set_short_train__FUc(unsigned char on)
{
    if (on)
        SHORT_TRAIN = 1;
    else
        SHORT_TRAIN = 0;
}

/* the caller number arrives as V.23 data between the first two rings */
void _dpSetCallerId__Fc(char on)
{
    if (on == 1) {
        _dp_set_originate__Fv();
        _dp_set_modulation_type__FUlUcT2T2T2(M_V23, 1, 1, 4, 4);
        EQUALIZER = 0;
        _dp_init_handshake__Fv();
        rcdpi->r05.bit.b4 = 1;
    } else {
        rcdpi->r09.bit.b2 = 0;
    }
}

void _dp_reset_tone_detectors__Fv(void)
{
    toneDetectors = 0;
    filter_freq[0] = 0;
    filter_freq[1] = 0;
    filter_freq[2] = 0;
    TONE_C_ON = 0;
}

void _dp_set_call_progress_tone_detector__Fv(void)
{
    _dp_set_tone_detector__FUs(245);
}

char _dp_set_tone_detector__FUs(unsigned short hz)
{
    unsigned short first, second;

    if (toneDetectors < 3) {
        filter_freq[toneDetectors] = hz;
        switch (toneDetectors++) {
        case 0:
            first = FILTER_A;
            second = FILTER_A + SECOND;
            writeDetector(0, 0x7f30, 0x00cf, 0x0880, 0x0580);
            break;
        case 1:
            first = FILTER_B;
            second = FILTER_B + SECOND;
            writeDetector(1, 0x7e67, 0x02df, 0x2a00, 0x1c00);
            break;
        case 2:
            TONE_C_ON = 1;
            first = FILTER_C;
            second = FILTER_C + SECOND;
            writeFilter(FILTER_C_PASS, 0, 0, 0x7fff, 0, 0);
            writeFilter(FILTER_C_PASS + SECOND, 0, 0, 0x7fff, 0, 0);
            writeDetector(2, 0x7e67, 0x02df, 0x2a00, 0x1c00);
            break;
        }
        switch (hz) {
        case 245:
            writeFilter(first, 0x08c2, 0xee7c, 0x08c2, 0xc774, 0x74fe);
            writeFilter(second, 0x08c2, 0x1184, 0x08c2, 0xcd4f, 0x6495);
            break;
        case 1100:
            writeFilter(first, 0x01b3, 0xfc9c, 0x01b4, 0xc147, 0x48c6);
            writeFilter(second, 0x01b3, 0x0097, 0x01b4, 0xc147, 0x4897);
            break;
        case 1300:
            writeFilter(first, 0x0244, 0xfb7b, 0x0245, 0xc147, 0x35a7);
            writeFilter(second, 0x0244, 0x00ca, 0x0245, 0xc147, 0x3574);
            break;
        case 2100:
            writeFilter(first, 0x01e8, 0xfc32, 0x01e9, 0xc147, 0xdf4f);
            writeFilter(second, 0x01e8, 0x034e, 0x01e9, 0xc147, 0xdf19);
            break;
        case 2225:
            writeFilter(first, 0x0205, 0xfbf9, 0x0206, 0xc147, 0xd22d);
            writeFilter(second, 0x0205, 0x0380, 0x0206, 0xc147, 0xd1f8);
            break;
        }
        return 1;
    }
    return 0;
}

char _dp_test_tone_detector__FUs(unsigned short hz)
{
    if (rcdpi->dtmf.bit.b7 != 0 || DTMF_HEARD != 0) {
        return 0;
    } else if (rcdpi->conf.v == CONF_TONE || rcdpi->conf.v == CONF_SILENCE || rcdpi->conf.v == CONF_DIAL) {
        /* the pump has its own answer tone detectors in these states */
        if (hz == 2100 && filter_freq[1] == 2100) {
            if (HEARD_2100)
                return 1;
            return 0;
        }
        if (hz == 2225 && filter_freq[2] == 2225) {
            if (HEARD_2225)
                return 1;
            return 0;
        }
    }
    if (hz == filter_freq[0] && TONE_A_HEARD)
        return 1;
    if (hz == filter_freq[1] && TONE_B_HEARD)
        return 1;
    if (hz == filter_freq[2] && TONE_C_HEARD)
        return 1;
    return 0;
}

/* returns 1 for 2100 Hz, 2 for 2225 Hz, 3 for 1300 Hz, 0 for none of them */
unsigned char _dp_answer_tone_filter_test__Fv(void)
{
    if (!tonec_at_2100) {
        if (HEARD_2100)
            return 1;
    } else {
        if (TONE_C_HEARD)
            return 1;
    }
    if (TONE_B_HEARD)
        return 2;
    else if (!tonec_at_2100 && !tonec_at_1650 && TONE_C_HEARD)
        return 3;
    return 0;
}

void _dp_set_dtmf_detector__Fv(void)
{
    dtmf_tone_detected = 0;
}

char _dp_detect_dtmf__FPUc(unsigned char *digit)
{
    if (DTMF_HEARD) {
        if (dtmf_tone_detected == 0)
            dtmf_tone_detected = 1;
    } else if (DIGIT_READY && dtmf_tone_detected == 1) {
        if (rcdpi->dtmf.half.lo <= 9)
            *digit = rcdpi->dtmf.half.lo + '0';
        else if (rcdpi->dtmf.half.lo == 10)
            *digit = '*';
        else if (rcdpi->dtmf.half.lo == 11)
            *digit = '#';
        else
            *digit = rcdpi->dtmf.half.lo + 'A' - 12;
        dtmf_tone_detected = 0;
        DIGIT_READY = 0;
        return 1;
    } else {
        dtmf_tone_detected = 0;
    }
    return 0;
}

void _dp_start_tone_generator__FUs(unsigned short hz)
{
    switch (hz) {
    case 1100:
        POKE(RAM_TONE1 + 1, 39, 1);
        POKE(RAM_TONE1, 28, 1);
        break;
    case 2100:
        POKE(RAM_TONE1 + 1, 74, 1);
        POKE(RAM_TONE1, 171, 1);
        break;
    case 1300:
        POKE(RAM_TONE1 + 1, 46, 1);
        POKE(RAM_TONE1, 56, 1);
        break;
    }
    rcdpi->conf.v = CONF_TONE;
    RTS = 1;
    _newc__Fv();
}

void _dp_stop_tone_generator__Fv(void)
{
    RTS = 0;
    POKE(RAM_TONE1 + 1, 0, 1);
    POKE(RAM_TONE1, 0, 1);
    POKE(RAM_TONE2 + 1, 0, 1);
    POKE(RAM_TONE2, 0, 1);
    rcdpi->conf.v = CONF_SILENCE;
    _newc__Fv();
}

#define DTMF_LEVELS(low, high)          \
    POKE(0x29b, low[level], 2);         \
    POKE(0x29c, low[level] >> 8, 2);    \
    POKE(0x29d, high[level], 2);        \
    POKE(0x29e, high[level] >> 8, 2)

void _dp_set_dtmf__FUcT1(unsigned char level, unsigned char table)
{
    DTMF_DIAL = 1;
    _newc__Fv();
    if (level > 3)
        level -= 3;
    else
        level = 0;
    if (level > 15)
        level = 15;
    switch (table) {
    case 1:
        DTMF_LEVELS(dtmfLow1, dtmfHigh1);
        break;
    case 2:
        DTMF_LEVELS(dtmfLow2, dtmfHigh2);
        break;
    case 3:
        DTMF_LEVELS(dtmfLow3, dtmfHigh3);
        break;
    default:
        DTMF_LEVELS(dtmfLow2, dtmfHigh2);
        break;
    }
}

void _dp_set_pulse__Fv(void)
{
    DTMF_DIAL = 0;
    _newc__Fv();
    _target_dpNeedsHookControl__FUc(1);
}

/* times in ms; the pump counts at 2500 Hz */
void _dp_set_dtmf_duration__FUsT1(unsigned short onTime, unsigned short offTime)
{
    unsigned short count;

    count = (short)onTime * 5 >> 1;
    POKE(0x218, count, 1);
    POKE(0x2db, count >> 8, 1);
    count = (short)offTime * 5 >> 1;
    POKE(0x219, count, 1);
    POKE(0x2dc, count >> 8, 1);
}

void _dp_set_make_break_ratio__FUsT1T1(unsigned short make, unsigned short brk, unsigned short pause)
{
    unsigned short count;

    count = (short)make * 24 / 10;
    POKE(0x22c, count, 1);
    count = (short)brk * 24 / 10;
    POKE(0x21c, count, 1);
    count = (short)pause * 24 / 10;
    POKE(0x21a, count, 1);
    POKE(0x21b, count >> 8, 1);
}

void _dp_set_dial_mode__Fv(void)
{
    rcdpi->conf.v = CONF_DIAL;
    _newc__Fv();
    START(limit, 20);
    while (!ENDED(limit))
        ;
}

char _dp_ready_to_dial__Fv(void)
{
    return TX_EMPTY;
}

void _dp_dial_number__FUc(unsigned char digit)
{
    if (!DTMF_DIAL) {
        _target_dpNeedsHookControl__FUc(1);
        START(pulseEnd, 100);
    }
    rcdpi->tx.v = dtmfCodes[digit];
}

void _dp_stop_dial_number__Fv(void)
{
    rcdpi->tx.v = 0xff;
}

static void writeConnectRam(void)
{
    POKE(0x26b, 32, 1);
    POKE(0x26c, 100, 1);
    POKE(0x26d, 96, 1);
}

/* a function body; returns the value for the highest key not above rate, or 0 if all are above; keys must ascend */
#define FIND_BELOW                         \
    unsigned short i;                      \
                                           \
    if (rate < table[0].key)               \
        return 0;                          \
    for (i = 0; i < count; i++) {          \
        if (rate == table[i].key)          \
            return table[i].value;         \
        else if (rate < table[i].key)      \
            return table[i - 1].value;     \
    }                                      \
    return table[count - 1].value

static unsigned char byteBelow(const BytePair *table, unsigned short rate, unsigned short count)
{
    FIND_BELOW;
}

static unsigned short wordAbove(const WordPair *table, unsigned short rate, unsigned short count)
{
    unsigned short i;

    if (rate > table[count - 1].key)
        return 0;
    for (i = count - 1; i > 0; i--) {
        if (rate == table[i].key)
            return table[i].value;
        else if (rate > table[i].key)
            return table[i + 1].value;
    }
    return table[0].value;
}

static unsigned short wordBelow(const WordPair *table, unsigned short rate, unsigned short count)
{
    FIND_BELOW;
}

/* sets *conf for a modulation in mask that the rates allow, else leaves it alone; V.32, V.32bis, V.34 and V.90
   also write the allowed rates to the pump. Bits 16-23 are fax and count only when alone. */
static void selectConf(unsigned long mask, unsigned char minRate, unsigned char maxRate, unsigned char minRx,
                       unsigned char maxRx, unsigned char *conf)
{
    char v32, v32bis;
    unsigned short bits;
    unsigned char index;
    unsigned short rates;
    unsigned char keep;

    v32bis = v32 = 0;
    if (minRate == 0 || minRate > maxRate)
        minRate = 1;
    if (minRx == 0 || minRx > maxRx)
        minRx = 1;
    rcdpi->r03.bit.b7 = 0;
    if (mask & M_FAX) {
        if (mask == M_V27TER) {
            if (maxRate >= 6)
                *conf = 0x02;
            else
                *conf = 0x01;
            rcdpi->r03.bit.b7 = 1;
        } else if (mask == M_V29) {
            if (maxRate >= 8)
                *conf = 0x14;
            else if (maxRate >= 7)
                *conf = 0x12;
            else
                *conf = 0x11;
        } else if (mask == M_V17) {
            if (maxRate >= 12)
                *conf = 0xb1;
            else if (maxRate >= 11)
                *conf = 0xb2;
            else if (maxRate >= 8)
                *conf = 0xb4;
            else if (maxRate >= 7)
                *conf = 0xb8;
            rcdpi->r03.bit.b7 = 1;
        } else if (mask == M_V21_CHANNEL2) {
            if (maxRate >= 2)
                *conf = 0xa8;
        } else if (mask == 0x00400000) {
        } else {
            return;
        }
    } else {
        if ((mask & ~M_V21) == M_V23) {
            if (maxRate == 4)
                *conf = 0xa4;
            else
                *conf = 0xa1;
            return;
        }
        if (mask & M_BELL) {
            if (maxRate >= 4)
                *conf = 0x62;
            else
                *conf = 0x60;
        }
        if ((mask & M_V21) && maxRate >= 2 && minRate <= 2)
            *conf = CONF_V21;
        if ((mask & M_V22) && maxRate >= 3 && minRate <= 4) {
            if (maxRate > 3)
                *conf = 0x52;
            else
                *conf = 0x51;
        }
        if ((mask & M_V22BIS) && maxRate >= 4 && minRate <= 5) {
            if (maxRate > 4)
                *conf = 0x84;
            else
                *conf = 0x82;
        }
        if ((mask & M_V32) && maxRate >= 6 && minRate <= 8) {
            v32 = 1;
            bits = 0x111;
            if (minRate <= 6) {
                bits = 0x511;
                *conf = 0x71;
            }
            if (maxRate >= 8) {
                bits |= 0x200;
                *conf = 0x75;
            }
            if (maxRate >= 8 && (mask & M_TRELLIS)) {
                bits &= 0x80;
                *conf = 0x74;
            }
        }
        if ((mask & M_V32BIS) && maxRate >= 6 && minRate <= 12) {
            v32 = 1;
            v32bis = 1;
            bits = wordAbove(v32From, minRate, 5);
            bits &= wordBelow(v32UpTo, maxRate, 5);
            if (bits & 0x0008)
                *conf = CONF_V32BIS_14400;
            else if (bits & 0x0020)
                *conf = 0x72;
            else if (bits & 0x0200)
                *conf = 0x74;
            else if (bits & 0x0040)
                *conf = 0x78;
            else if (bits & 0x0400)
                *conf = 0x71;
        }
        if (v32) {
            if (v32bis) {
                POKE(RAM_V32_RATES + 4, bits, 1);
                POKE(RAM_V32_RATES + 5, bits >> 8, 1);
                POKE(RAM_V32_RATES + 6, bits, 1);
                POKE(RAM_V32_RATES + 7, bits >> 8, 1);
            } else {
                bits &= (unsigned short)~V32BIS_RATES;
            }
            POKE(RAM_V32_RATES, bits, 1);
            POKE(RAM_V32_RATES + 1, bits >> 8, 1);
            POKE(RAM_V32_RATES + 2, bits, 1);
            POKE(RAM_V32_RATES + 3, bits >> 8, 1);
        }
        if ((mask & M_V34) && maxRate >= 5 && minRate <= 32 && maxRx >= 5 && minRx <= 32) {
            index = byteBelow(v34Index, maxRx, 15);
            MaxV34ReceiveSpeed = index;
            POKE(RAM_V34_CONF, index | CONF_V34, 1);
            *conf = index | CONF_V34;
            index = byteBelow(v34Index, maxRate, 15);
            MaxV34TransmitSpeed = index;
            rates = wordAbove(v34From, minRx, 15);
            POKE(RAM_V34_RATES, rates, 1);
            POKE(RAM_V34_RATES + 1, rates >> 8, 1);
            POKE(0x304, 0xc8, 1);
            POKE(0x6a3, 0, 1);
            if (!_dp_carrier_detect__Fv() && !NO_ANSWER_TONE)
                *conf = CONF_AUTO;
            else
                POKE(RAM_MAX_RX_RATE, MaxV34ReceiveSpeed, 1);
        }
        if ((mask & M_V90) && maxRate >= 5 && minRate <= 32 && maxRx >= 24 && minRx <= 56) {
            keep = PEEK(0x6a3, 1) & 0x40;
            POKE(0x6a3, keep | 5, 1);
            POKE(0x304, 0xd8, 1);
            index = byteBelow(v90Index, maxRx, 22);
            POKE(RAM_V90_CONF, index | CONF_V90, 1);
            *conf = index | CONF_V90;
            MaxV90ReceiveSpeed = index;
            rates = wordAbove(v34From, minRate, 15);
            rates &= wordBelow(v34UpTo, maxRate, 15);
            POKE(RAM_V34_RATES, rates, 1);
            POKE(RAM_V34_RATES + 1, rates >> 8, 1);
            if (!_dp_carrier_detect__Fv() && !NO_ANSWER_TONE)
                *conf = CONF_AUTO;
            else
                POKE(RAM_MAX_RX_RATE, MaxV90ReceiveSpeed, 1);
        }
    }
}

void _dp_set_modulation_type__FUlUcT2T2T2(unsigned long mask, unsigned char minRate, unsigned char maxRate,
                                          unsigned char minRx, unsigned char maxRx)
{
    unsigned char conf = 0;

    if (maxRate == 0)
        maxRate = 32;
    if (maxRx == 0)
        maxRx = 56;
    if ((mask & (M_K56 | M_V90)) && !(v34options & 1)) {
        mask &= ~M_V90;
        mask &= ~M_K56;
        mask |= M_V34;
    }
    selectConf(mask, minRate, maxRate, minRx, maxRx, &conf);
    if (!conf)
        conf = CONF_V21;
    if (!_dp_carrier_detect__Fv() || RATE_RANGE != 1)
        rcdpi->conf.v = conf;
    if (conf == CONF_AUTO)
        k56flags.autoConf = 1;
    if (!isFaxConf()) {
        trainOptions = 0;
        if (_v25terFindMaxBit__FUl(mask) != mask) {
            if (conf == CONF_AUTO || (rcdpi->conf.v >= 0x71 && rcdpi->conf.v <= 0x76))
                trainOptions |= OPT_AUTO;
        }
        if (minRate != maxRate || minRx != maxRx)
            trainOptions |= OPT_RANGE;
        if (!_dp_carrier_detect__Fv())
            _newc__Fv();
    } else {
        rcdpi->r09.bit.b0 = 0;
        RTS = 0;
    }
}

void _dp_init_handshake__Fv(void)
{
    unsigned char value;

    rcflags.irqOnLoss = 0;
    rcflags.carrierSeen = 0;
    if (!isFaxConf()) {
        v8Status = 0;
        handshake_status = 0;
        handshake_flag = 1;
        rcflags.retraining = 0;
        rcflags.renegotiating = 0;
        rcflags.ownRetrain = 0;
        rcflags.ownRenegotiation = 0;
        rcflags.f13 = 0;
        rcflags.fallbackSeen = 0;
        _InitWaVariables__Fv();
        rcdpi->r05.bit.b4 = 0;
        if (trainOptions & OPT_AUTO) {
            AUTO_MODE = 1;
            rcdpi->r09.bit.b2 = 0;
        } else {
            AUTO_MODE = 0;
            rcdpi->r09.bit.b2 = 1;
        }
        if (trainOptions & OPT_RANGE) {
            rcdpi->r03.bit.b3 = 1;
            RATE_RANGE = 1;
            value = PEEK(RAM_RATE_CONTROL, 1);
            POKE(RAM_RATE_CONTROL, value | 0x10, 1);
        } else {
            rcdpi->r03.bit.b3 = 0;
            RATE_RANGE = 0;
        }
        rcdpi->r09.bit.b0 = 1;
        RTS = 1;
        if (IS_CLASS(CONF_V21) && !ORIGINATE)
            POKE(0xa04, 0, 2);
        rcflags.savedRateRange = RATE_RANGE;
        value = PEEK(0x10d, 1);
        POKE(0x10d, value | 8, 1);
        if (ORIGINATE)
            START(handshakeEnd, 2000);
    } else {
        EQUALIZER = 0;
        rcdpi->r09.bit.b2 = 1;
        rcdpi->r05.bit.b4 = ORIGINATE ? 0 : 1;
        _newc__Fv();
        rcdpi->r08.bit.b6 = 1;
        if (!ORIGINATE && (rcdpi->conf.v == 0x02 || rcdpi->conf.v == 0x01))
            rcflags.irqOnLoss = 1;
        if (ORIGINATE) {
            /* inferred from the original machine code: this empty loop, and the unused read of irqOnLoss below */
            do {
                break;
            } while (1);
            RTS = 1;
            START(limit, 10);
            while (!ENDED(limit))
                ;
            (void)rcflags.irqOnLoss;
        }
    }
}

unsigned char _dp_monitor_handshake__Fv(void)
{
    unsigned char value;
    char force;
    int load;

    _MonitorABcode__Fv();
    if (!rcflags.equalizerSeen && !AUTO_MODE && rcdpi->conf.v != CONF_AUTO) {
        if (rcdpi->conf.v == 0xa1 || rcdpi->conf.v == 0xa4 || rcdpi->conf.v == 0x60 || rcdpi->conf.v == CONF_V21
            || rcdpi->conf.v == 0xa8)
            EQUALIZER = 0;
        rcflags.equalizerSeen = 1;
    }
    /* a modulation without a rate: the pump gave up */
    if (rcdpi->conf.v == CONF_K56 || rcdpi->conf.v == CONF_V32 || rcdpi->conf.v == 0xaf || rcdpi->conf.v == CONF_V34
        || rcdpi->conf.v == 0x40) {
        handshake_status = 7;
        return TRAIN_FAILED;
    }
    if (_dp_carrier_detect__Fv() && CTS && !FAR_RETRAIN) {
        handshake_status = 32;
        handshake_flag = 0;
        RATE_RANGE = rcflags.savedRateRange;
        if (IS_V90 || IS_CLASS(CONF_K56) || IS_CLASS(CONF_V34)) {
            value = PEEK(0x600, 1);
            POKE(0x459, value, 1);
            value = PEEK(0x601, 1);
            POKE(0x45b, value, 1);
        }
        if (IS_V90 && !k56flags.v90AsV34) {
            START(b11Timer, 3000);
            k56flags.b11Timed = 1;
        }
        readRateSequence(1);
        writeConnectRam();
        _WaV34Disc__Fv();
        v8Status = readV8Status();
        return TRAIN_CONNECTED;
    }
    if (k56flags.autoConf && !IS_CLASS(CONF_V21)) {
        k56flags.autoConf = 0;
        k56flags.autoConfTaken = 1;
        if (IS_V90) {
            rcdpi->level.half.hi = 12;
            k56flags.startedV90 = 1;
            k56flags.loadPending = 1;
            k56flags.loadV90 = 1;
        } else if (IS_CLASS(CONF_V34)) {
            k56flags.loadPending = 1;
            k56flags.loadV34 = 1;
        }
    }
    if (k56flags.loadPending) {
        load = _PostV8DownloadRamModule__Fv();
        if (load == LOAD_WAITING)
            return TRAIN_RUNNING;
        if (load == LOAD_DONE) {
            k56flags.loadPending = 0;
            return TRAIN_RUNNING;
        }
        if (load == LOAD_FAILED) {
            k56flags.loadPending = 0;
            return TRAIN_FAILED;
        }
    }
    if (!k56flags.loadPending && k56flags.autoConfTaken)
        k56flags.autoConfTaken = 0;
    if (IS_CLASS(CONF_V21)) {
        _MonitorV8__Fv();
    } else if (IS_V90 && !k56flags.v90AsV34 && !k56flags.loadPending) {
        _MonitorV90Train__Fv();
    } else if (IS_CLASS(CONF_K56) && !k56flags.k56AsV34 && !k56flags.loadPending) {
        _MonitorK56Train__Fv();
    } else if ((IS_CLASS(CONF_V34) && !k56flags.loadPending) || k56flags.k56AsV34 || k56flags.v90AsV34) {
        _MonitorV34Train__Fv();
    } else if (IS_CLASS(CONF_V32)) {
        _MonitorV32Train__Fv();
        if (handshake_status == 7)
            return TRAIN_FAILED;
    }
    if (ORIGINATE && !rcflags.fallbackSeen) {
        force = 0;
        if (!ENDED(handshakeEnd)) {
            if (rcdpi->conf.v == 0x4c)
                force = 1;
        } else if (AUTO_MODE == 1 && rcdpi->r09.bit.b2 == 1 && rcdpi->conf.v == CONF_AUTO
                   && !(PEEK(RAM_V8_STATUS, 1) & 8)) {
            force = 1;
        } else {
            rcflags.fallbackSeen = 1;
        }
        if (force == 1) {
            AUTO_MODE = 1;
            rcdpi->r09.bit.b2 = 0;
            rcdpi->conf.v = CONF_V32BIS_14400;
            _newc__Fv();
            POKE(0x2ec, 1, 1);
            rcflags.fallbackSeen = 1;
        }
    }
    if (handshake_status)
        return TRAIN_RUNNING;
    return TRAIN_PENDING;
}

void _dp_get_modulation_type__FPUlPUcT2(unsigned long *mask, unsigned char *tx, unsigned char *rx)
{
    if (IS_V90 && !k56flags.v90AsV34) {
        *mask = M_V90;
        *tx = v34Rates[PEEK(RAM_TX_RATE, 1)];
        *rx = v90Rates[PEEK(RAM_RX_RATE, 1)];
    } else if (IS_CLASS(CONF_K56) && !k56flags.k56AsV34) {
        *mask = M_K56;
        *tx = v34Rates[PEEK(RAM_TX_RATE, 1)];
        *rx = k56Rates[PEEK(RAM_RX_RATE, 1)];
    } else if (IS_CLASS(CONF_V34) || k56flags.k56AsV34 || k56flags.v90AsV34) {
        *mask = M_V34;
        *tx = v34Rates[PEEK(RAM_TX_RATE, 1)];
        *rx = v34Rates[PEEK(RAM_RX_RATE, 1)];
    } else {
        switch (rcdpi->conf.v) {
        case CONF_V32BIS_14400:
            *mask = M_V32BIS;
            *tx = *rx = 12;
            break;
        case 0x72:
            *mask = M_V32BIS;
            *tx = *rx = 11;
            break;
        case 0x74:
            *mask = rate_seq_R3 & V32BIS_RATES ? M_V32BIS : M_V32;
            *tx = *rx = 8;
            break;
        case 0x75:
            *mask = M_V32;
            *tx = *rx = 8;
            break;
        case 0x78:
            *mask = M_V32BIS;
            *tx = *rx = 7;
            break;
        case 0x71:
            *mask = rate_seq_R3 & V32BIS_RATES ? M_V32BIS : M_V32;
            *tx = *rx = 6;
            break;
        case 0x84:
            *mask = M_V22BIS;
            *tx = *rx = 5;
            break;
        case 0x82:
            *mask = M_V22BIS;
            *tx = *rx = 4;
            break;
        case 0x52:
            *mask = M_V22;
            *tx = *rx = 4;
            break;
        case 0xa4:
            *mask = M_V23;
            *tx = 4;
            *rx = 1;
            break;
        case 0xa1:
            *mask = M_V23;
            *tx = 1;
            *rx = 4;
            break;
        case CONF_V21:
            *mask = M_V21;
            *tx = *rx = 2;
            break;
        case 0x62:
            *mask = M_BELL;
            *tx = *rx = 4;
            break;
        case 0x60:
            *mask = M_BELL;
            *tx = *rx = 2;
            break;
        default:
            *mask = M_NONE;
            *tx = *rx = 0xff;
            break;
        }
    }
}

static void readRateSequence(char trained)
{
    char yes = 1;
    char valid;
    unsigned char low, high;

    if (IS_CLASS(CONF_V32)) {
        valid = yes;
        if (trained == 1) {
            if (ORIGINATE == 1) {
                rate_seq_R2 = PEEK(0x204, 2);
                rate_seq_R3 = PEEK(0x208, 2);
                rateSequence = rate_seq_R1;
            } else {
                rate_seq_R2 = PEEK(0x208, 2);
                rate_seq_R3 = PEEK(0x204, 2);
                rateSequence = rate_seq_R2;
            }
        } else if (!rcflags.ownRenegotiation) {
            rateSequence = PEEK(0x208, 2);
        } else {
            valid = 0;
        }
        if (valid) {
            /* reverse the bit order of the word */
            rateSequence &= 0xf66e;
            low = rateSequence;
            low = invert_byte_table[low];
            high = rateSequence >> 8;
            high = invert_byte_table[high];
            rateSequence = (low << 8) | high;
        }
    } else if (IS_CLASS(CONF_V34) || IS_CLASS(CONF_K56)) {
        low = PEEK(0x208, 1);
        high = PEEK(0x209, 1);
        high &= 0x7f;
        rateSequence = (high << 8) | low;
    } else if (IS_V90) {
        if (0) /* inferred dead code */
            rateSequence = (high << 8) | low;
        rateSequence = _V90GetRemoteCaps__Fv();
    }
}

unsigned long _dp_get_rate_sequence__Fv(void)
{
    return rateSequence;
}

void _dp_set_idle__Fv(void)
{
    unsigned long end;

    if (rcflags.txOnly) {
        TX_IRQ = 0;
        START(end, 100);
        while (!TX_EMPTY) {
            if (ENDED(end))
                break;
        }
    }
    rcdpi->r09.bit.b0 = 0;
    RTS = 0;
    START(end, 500);
    while (CTS) {
        if (ENDED(end)) {
            _data_pump_error__Fv(1160);
            break;
        }
    }
}

static char isFaxConf(void)
{
    unsigned char type;

    if (rcdpi->conf.v == 0xa8)
        return 1;
    type = rcdpi->conf.v & CONF_CLASS;
    if (type == 0xb0 || type == 0x10 || type == 0)
        return 1;
    return 0;
}

unsigned long _dp_get_v8_status__Fv(void)
{
    return v8Status;
}

static unsigned long readV8Status(void)
{
    unsigned char first, second;

    first = PEEK(RAM_V8_STATUS, 1);
    second = PEEK(RAM_V8_STATUS + 1, 1);
    if ((first & 0x10) && (second >> 5) == 1)
        return 1;
    return 0;
}

void _dp_set_v8_ci__Fc(char ci)
{
    (void)ci;
}

void _dp_set_v8_parameters__FUc(unsigned char parameters)
{
    unsigned char options, modes;

    options = PEEK(0x305, 1);
    modes = PEEK(0x304, 1);
    POKE(0x306, 0x40, 1);
    POKE(0x307, 3, 1);
    POKE(0x308, 0x84, 1);
    rcflags.f07 = (parameters & 0x01) ? 1 : 0;
    if (parameters & 0x02) {
        options |= 0x01;
        options &= 0x1f;
        if (parameters & 0x08)
            options |= 0x20;
    } else {
        options &= 0xfe;
    }
    if (parameters & 0x04)
        modes |= 0x10;
    else
        modes &= 0xef;
    if (parameters & 0x10)
        options |= 0x04;
    else
        options &= 0xfb;
    POKE(0x304, modes, 1);
    POKE(0x305, options, 1);
}

void _dp_set_v34_parameters__FUl(unsigned long parameters)
{
    unsigned char value, control;

    v34options = parameters;
    value = PEEK(0x13f, 1);
    if (parameters & 0x01)
        value |= 0x40;
    else
        value &= 0xbf;
    POKE(0x13f, value, 1);
    value = PEEK(0x100, 1);
    if (parameters & 0x02)
        value &= 0xf7;
    else
        value |= 0x08;
    if (parameters & 0x08)
        value &= 0xfd;
    else
        value |= 0x02;
    POKE(0x100, value, 1);
    if (!(parameters & 0x20)) {
        value = PEEK(0x10d, 1);
        value &= 0x7f;
        POKE(0x10d, value, 1);
    }
    AgressivityLevel = (parameters & 0xc0) >> 6;

    /* value holds two pairs of options; control has a bit for each pair, set if either option is on */
    value = PEEK(0x105, 1);
    control = PEEK(0x101, 1);
    if (parameters & 0x4000)
        value |= 0x20;
    else
        value &= 0xdf;
    if (parameters & 0x8000)
        value |= 0x10;
    else
        value &= 0xef;
    if (!(value & 0x30))
        control &= 0xf7;
    else
        control |= 0x08;
    if (parameters & 0x10000)
        value |= 0x80;
    else
        value &= 0x7f;
    if (parameters & 0x20000)
        value |= 0x40;
    else
        value &= 0xbf;
    if (!(value & 0xc0))
        control &= 0xef;
    else
        control |= 0x10;
    if (parameters & 0x40000)
        control |= 0x20;
    else
        control &= 0xdf;
    POKE(0x105, value, 1);
    POKE(0x101, control, 1);
}

void _dp_set_K56_parameters__FUcP14k56flexinfotag(unsigned char options, k56flexinfotag *info)
{
    unsigned short value;
    k56flexinfotag *saved;

    K56options = options;
    saved = &K56flexRemoteInfo;
    saved->maker = info->maker;
    saved->b2 = info->b2;
    saved->b3 = info->b3;
    saved->b4 = info->b4;
    goto read; /* inferred: the compiled code has a block boundary here */
read:
    value = PEEK(0x39b, 1);
    if (options & 1)
        POKE(0x39b, value | 0x80, 1);
    else
        POKE(0x39b, value & 0xff7f, 1);
    if (K56flexRemoteInfo.maker == 0x9400 || K56flexRemoteInfo.maker == 0x4a00) {
        if ((K56flexRemoteInfo.b3 & 2) || ((K56flexRemoteInfo.b3 & 1) && K56flexRemoteInfo.b2))
            POKE(0x67d, 1, 1);
        else
            POKE(0x67d, 0, 1);
    }
}

/* returns the received level in dB below 1 mW */
unsigned short _dp_read_rec_level__Fv(void)
{
    unsigned short power, level;
    unsigned char pad, offset;

    power = PEEK(RAM_RX_POWER, 2);
    level = power / 683;
    if (IS_V90 || IS_CLASS(CONF_K56) || IS_CLASS(CONF_V34) || IS_CLASS(0x40) || IS_CLASS(0x30) || IS_CLASS(0xb0)
        || IS_CLASS(0x10) || rcdpi->conf.v == 0x02 || rcdpi->conf.v == 0x01) {
        level = 52 - level;
        if (IS_V90 || IS_CLASS(CONF_K56)) {
            pad = (unsigned char)PEEK(0x3cb, 2) >> 1 & 3;
            switch (pad) {
            case 1:
                offset = 10;
                break;
            case 2:
                offset = 15;
                break;
            case 3:
                offset = 20;
                break;
            case 0:
                offset = 0;
                break;
            default:
                offset = 0;
                break;
            }
            level += offset;
            PEEK(0x3cd, 2);
            if (pad && level > 3)
                level -= 4;
        }
    } else if (IS_CLASS(CONF_V32)) {
        level = 53 - level;
    } else if (rcdpi->conf.v == 0x84 || rcdpi->conf.v == 0x82 || rcdpi->conf.v == 0x52 || rcdpi->conf.v == 0x51
               || rcdpi->conf.v == 0x62 || rcdpi->conf.v == 0xa4) {
        level = 48 - level;
    } else if (rcdpi->conf.v == 0xa0 || rcdpi->conf.v == 0xa8 || rcdpi->conf.v == 0x86 || rcdpi->conf.v == 0xa1) {
        level = 54 - level;
    } else if (rcdpi->conf.v == 0x60) {
        level = 51 - level;
    }
    return level;
}

/* V.27 ter reception: the end of the carrier must also wake the receiver */
static void carrierLost(void)
{
    unsigned char enabled;

    if (rcflags.irqOnLoss && rcflags.carrierSeen) {
        enabled = RX_IRQ;
        RX_IRQ = 0;
        _dp_interrupt__Fv();
        RX_IRQ = enabled;
        rcflags.carrierSeen = 0;
    }
}

char _dp_carrier_detect__Fv(void)
{
    if (DIGITAL_LOOP) {
        if (rcdpi->status.bit.b6)
            return 1;
        return 0;
    }
    if (DCD) {
        if (rcdpi->conf.v == CONF_V32)
            return 0;
        if (rcdpi->conf.v != 0xaf) {
            if (rcdpi->conf.v == CONF_V34)
                return 0;
        } else {
            return 0;
        }
        if (rcdpi->conf.v == 0x40)
            return 0;
        if (rcdpi->status.bit.b6) {
            if (rcflags.irqOnLoss)
                rcflags.carrierSeen = 1;
            return 1;
        }
    }
    carrierLost();
    return 0;
}

unsigned char _dp_energy_on_line__FUc(unsigned char level)
{
    if (DCD) {
        if (_dp_read_rec_level__Fv() < level)
            return 1;
        return 0;
    } else {
        return _dp_filter_test__Fv();
    }
}

unsigned short _dp_read_eqm__Fv(void)
{
    return PEEK(RAM_ERROR, 2);
}

/* returns the line quality: 0 is the best, 3 is the worst. A set tones.b1 can give 3, and is then cleared;
 * otherwise V.21, V.23 and conf 0x60 give 0 without a measurement. */
unsigned char _dp_snr_ratio__Fv(void)
{
    unsigned short value;
    unsigned char reading;
    const WordLimits *table;
    const WordLimits *row;

    if (rcdpi->tones.bit.b1 && !ANALOG_LOOP && (rcdpi->conf.v < CONF_V34_FIRST || rcdpi->conf.v > CONF_V34_LAST)) {
        rcdpi->tones.bit.b1 = 0;
        return 3;
    }
    switch (rcdpi->conf.v) {
    case 0x60:
    case CONF_V21:
    case 0xa1:
    case 0xa4:
        return 0;
    }
    if ((IS_CLASS(CONF_K56) && !k56flags.k56AsV34) || (IS_V90 && !k56flags.v90AsV34)) {
        if (K56options & 1)
            table = k56Limits1;
        else
            table = k56Limits0;
        value = PEEK(RAM_K56_ERROR, 2);
        if (row = &table[AgressivityLevel], value < row->good)
            return 0;
        if (value < row->fair)
            return 1;
        if (value < row->poor)
            return 2;
        return 3;
    } else {
        reading = PEEK(RAM_ERROR10, 1);
        if (reading < errorLimits[AgressivityLevel].good)
            return 0;
        if (reading < errorLimits[AgressivityLevel].fair)
            return 1;
        if (reading < errorLimits[AgressivityLevel].poor)
            return 2;
        return 3;
    }
}

/* the pump counts symbols; returns ms less a fixed delay for the modems, or 0 for a configuration not handled here */
unsigned short _dp_read_round_trip_delay__Fv(void)
{
    unsigned long delay, rate;
    long ms;

    delay = PEEK(RAM_ROUND_TRIP, 2);
    rate = symbolRates[PEEK(RAM_SYMBOL_RATE, 1)];
    if (rcdpi->conf.v >= CONF_V34_FIRST && rcdpi->conf.v <= CONF_V34_LAST)
        ms = (delay * 1000 / rate) - 10;
    else if (rcdpi->conf.v >= 0x46 && rcdpi->conf.v <= 0x4c)
        ms = ((delay * 10000 / rate) - 35) / 10;
    else if (IS_CLASS(CONF_V32))
        ms = (delay * 1000 / 2400) - 29;
    else
        return 0;
    if (ms < 0)
        ms = 0;
    return ms;
}

unsigned short _dp_read_near_echo_level__Fv(void)
{
    return 0;
}

unsigned short _dp_read_far_echo_level__Fv(void)
{
    unsigned short value;

    value = PEEK(RAM_FAR_ECHO, 2);
    if (echoScale == 0x80) {
        if (value >= 0x1100)
            return 8;
        if (value >= 0xf00)
            return 9;
        if (value >= 0xd00)
            return 10;
        if (value >= 0xc00)
            return 11;
        if (value >= 0xa00)
            return 12;
        if (value >= 0x900)
            return 13;
        if (value >= 0x700)
            return 15;
        if (value >= 0x400)
            return 20;
        if (value >= 0x250)
            return 25;
        if (value >= 0x150)
            return 30;
        if (value >= 0xc0)
            return 35;
        if (value >= 0x70)
            return 40;
        if (value >= 0x45)
            return 45;
    }
    if (echoScale == 0x40) {
        if (value >= 0x1300)
            return 8;
        if (value >= 0x1100)
            return 9;
        if (value >= 0xf00)
            return 10;
        if (value >= 0xd00)
            return 11;
        if (value >= 0xc00)
            return 12;
        if (value >= 0xa00)
            return 13;
        if (value >= 0x800)
            return 15;
        if (value >= 0x500)
            return 20;
        if (value >= 0x300)
            return 25;
        if (value >= 0x180)
            return 30;
        if (value >= 0xd0)
            return 35;
        if (value >= 0x80)
            return 40;
        if (value >= 0x40)
            return 45;
    }
    return 50;
}

void _dp_set_ring_periods__FUcT1(unsigned char on, unsigned char off)
{
    ringOn = on;
    ringOff = off;
    POKE(0x10f, 0, 1);
    POKE(0x21e, 1, 1);
    POKE(0x21f, 0xd2, 1);
}

char _dp_test_ring__Fv(void)
{
    if (rcdpi->r09.bit.b2) {
        rcdpi->r09.bit.b2 = 0;
        START(hookTimer, 5000);
    }
    if (RING) {
        START(hookTimer, 5000);
        return 1;
    }
    return 0;
}

void _dp_off_hook__Fv(void)
{
    OFF_HOOK = 1;
}

void _dp_on_hook__Fv(void)
{
    OFF_HOOK = 0;
    START(hookTimer, 5000);
}

void _dp_set_sync_mode__FUc(unsigned char kind)
{
    (void)kind;
}

void _dp_set_async_mode__Fv(void)
{
    unsigned char rts;

    rcdpi->format.bit.b6 = 0;
    rcdpi->format.bit.b3 = 0;
    rcdpi->format.bit.b2 = 0;
    START(limit, 500);
    while (rcdpi->format.ends.low != 3) {
        rcdpi->format.ends.low = 3;
        if (ENDED(limit)) {
            _data_pump_error__Fv(1220);
            return;
        }
    }
    /* the pump takes the new mode only while RTS is off */
    rts = RTS;
    RTS = 0;
    ASYNC_ON = 1;
    RTS = rts;
}

void _dp_set_rts_cts_delay__FUc(unsigned char delay)
{
    (void)delay;
}

void _dp_set_rts_off__Fv(void)
{
    RTS = 0;
}

void _dp_set_rts_on__Fv(void)
{
    RTS = 1;
}

char _dp_get_cts__Fv(void)
{
    return CTS;
}

char _dp_get_dsr__Fv(void)
{
    return DSR;
}

char _dp_get_dcd__Fv(void)
{
    return DCD;
}

/* use the V.34 configuration that the pump chose; the first and last also need the symbol rate index set */
#define USE_V34_CONF() \
    do { \
        rcdpi->conf.v = PEEK(RAM_V34_CONF, 1); \
        if (rcdpi->conf.v == CONF_V34_FIRST) \
            POKE(RAM_SYMBOL_RATE, 0, 1); \
        if (rcdpi->conf.v == CONF_V34_LAST) \
            POKE(RAM_SYMBOL_RATE, 5, 1); \
    } while (0)

#define OVERLAY_V34 67

/* starts V.34 without _newc__Fv: the pump asks for OVERLAY_V34 and waits for it. On failure, reports a pump
   error and returns from the calling function. */
#define START_V34() \
    NEW_CONF = 1; \
    START(limit, 100); \
    while (rcdpi->abcode.v != OVERLAY_V34) { \
        if (ENDED(limit)) { \
            _data_pump_error__Fv(1240); \
            return; \
        } \
    } \
    if (!_RamDownload__FUcT1cT1T3(1, OVERLAY_V34, 1, 0, 0)) { \
        _data_pump_error__Fv(1250); \
        return; \
    } \
    START(limit, 100); \
    while (NEW_CONF) { \
        if (ENDED(limit)) { \
            _data_pump_error__Fv(1260); \
            return; \
        } \
    }

void _dp_enter_local_analog_loop__Fv(void)
{
    unsigned long end;

    if (rcdpi->conf.v == CONF_AUTO)
        USE_V34_CONF();
    START(end, 2000);
    do {
        EQUALIZER = 0;
        rcdpi->r03.bit.b3 = 0;
        rcdpi->r09.bit.b0 = 0;
        rcdpi->r09.bit.b2 = 0;
        rcdpi->r15.bit.b1 = 0;
        ANALOG_LOOP = 1;
        if (IS_CLASS(CONF_V34)) {
            START_V34()
        } else {
            _newc__Fv();
        }
        rcdpi->r09.bit.b2 = 1;
        RTS = 1;
        rcdpi->r09.bit.b0 = 1;
        START(limit, 60);
        while (!ENDED(limit)) {
        }
        if (ENDED(end)) {
            _data_pump_error__Fv(1270);
            return;
        }
    } while (!DSR);
}

/* pump RAM: test pattern switch and its error count */
#define RAM_TEST_PATTERN 0x0a5
#define RAM_TEST_ERRORS 0x0a7

char _dp_monitor_local_analog_loop__FPUs(unsigned short *errors)
{
    *errors = PEEK(RAM_TEST_ERRORS, 2);
    if (CTS && _dp_carrier_detect__Fv())
        return 1;
    return 0;
}

void _dp_stop_local_analog_loop__Fv(void)
{
    ANALOG_LOOP = 0;
    _newc__Fv();
}

void _dp_enable_rdl__Fv(void)
{
    RDL_ENABLE = 1;
    V54_ON = 1;
    rcflags.rdl = 1;
}

void _dp_disable_rdl__Fv(void)
{
    RDL_ENABLE = 0;
    V54_ON = 0;
    rcflags.rdl = 0;
}

void _dp_enter_remote_digital_loop__Fv(void)
{
    tst_initial_V54PE = V54_ON;
    V54_ON = 0;
    if (rcdpi->conf.v == 0x84 || rcdpi->conf.v == 0x82 || rcdpi->conf.v == 0x52) {
        RDL_ON = 1;
    } else if (!IS_CLASS(CONF_V34) || _dp_get_tx_bit_rate__Fv() == _dp_get_rx_bit_rate__Fv()) {
        POKE(0xa0f, 16, 2);
        POKE(0xb0f, 256, 2);
        dp_rdl_phase = RDL_ASKED;
        RDL_REQUEST = 1;
        FAR_ASKED = 1;
    }
}

unsigned char _dp_monitor_rdl_response__FPUs(unsigned short *errors)
{
    *errors = 0;
    if (dp_rdl_phase == RDL_IDLE) {
        if (LOOPING && CTS)
            return 2;
    } else {
        switch (dp_rdl_phase) {
        case RDL_ASKED:
            if (RDL_REQUEST || !RDL_SIGNAL)
                break;
            dp_rdl_phase = RDL_LOOPED;
            FAR_ASKED = 0;
            RDL_SIGNAL = 0;
            break;
        case RDL_LOOPED:
            if (SELF_TEST_ON)
                *errors = PEEK(RAM_TEST_ERRORS, 2);
            return 2;
        case RDL_ENDING:
            if (!RDL_RELEASE) {
                dp_rdl_phase = RDL_IDLE;
                break;
            }
            return 1;
        }
    }
    return 0;
}

void _dp_stop_remote_digital_loop__Fv(void)
{
    SELF_TEST_ON = 0;
    V54_ON = tst_initial_V54PE;
    POKE(0xa0f, 2, 2);
    POKE(0xb0f, 16, 2);
    POKE(RAM_TEST_PATTERN, 0, 1);
    if (dp_rdl_phase) {
        dp_rdl_phase = RDL_ENDING;
        RDL_RELEASE = 1;
    } else {
        RDL_ON = 0;
    }
}

void _dp_enter_self_test__Fv(void)
{
    SELF_TEST_ON = 1;
    START(limit, 100);
    while (!ENDED(limit)) {
    }
    POKE(RAM_TEST_PATTERN, 255, 1);
}

void _dp_enter_local_digital_loop__Fv(void)
{
    unsigned char rts;

    tst_initial_TXCLK = rcdpi->level.ends.low;
    rts = RTS;
    RTS = 0;
    rcdpi->level.ends.low = 3;
    RTS = rts;
    DIGITAL_LOOP = 1;
}

void _dp_stop_local_digital_loop__Fv(void)
{
    unsigned char rts;

    DIGITAL_LOOP = 0;
    START(limit, 500);
    while (LOOPING) {
        if (ENDED(limit)) {
            _data_pump_error__Fv(1290);
            return;
        }
    }
    rts = RTS;
    RTS = 0;
    rcdpi->level.ends.low = tst_initial_TXCLK;
    RTS = rts;
}

/* answers the far end's request for a digital loop, one step per call;
 * returns 0 for no loop or RDL disabled, 1 starting, 2 running */
unsigned char _dp_monitor_remote_rdl__Fv(void)
{
    if (!rcflags.rdl)
        return 0;
    switch (dp_rdl_phase) {
    case RDL_IDLE:
        if (RDL_SIGNAL) {
            tst_initial_V54PE = V54_ON;
            V54_ON = 0;
            RDL_GRANT = 1;
            dp_rdl_phase = RDL_FAR_ASKED;
            return 1;
        }
        if (LOOPING) {
            dp_rdl_phase = RDL_PUMP_LOOPED;
            return 2;
        }
        break;
    case RDL_FAR_ASKED:
        if (!RDL_GRANT) {
            RDL_SIGNAL = 0;
            FAR_LOOPED = 1;
            dp_rdl_phase = RDL_FAR_LOOPED;
            return 2;
        }
        return 1;
    case RDL_FAR_LOOPED:
        if (RDL_SIGNAL) {
            FAR_LOOPED = 0;
            RDL_SIGNAL = 0;
            dp_rdl_phase = RDL_IDLE;
            V54_ON = tst_initial_V54PE;
            break;
        }
        return 2;
    case RDL_PUMP_LOOPED:
        if (LOOPING == 1)
            return 2;
        else
            dp_rdl_phase = RDL_IDLE;
        break;
    }
    return 0;
}

/* pump RAM: bit 5 asks for the V.90 fast retrain */
#define RAM_TRAIN_KIND 0x680

void dp_init_V90_fast_retrain(void)
{
    unsigned char v;

    _dp_disable_data_mode__Fv();
    RATE_RANGE = 0;
    v = PEEK(RAM_TRAIN_KIND, 1);
    POKE(RAM_TRAIN_KIND, v | 0x20, 1);
    RETRAIN = 1;
    rcflags.retraining = 0;
    rcflags.renegotiating = 1;
}

void _dp_init_retrain__FUcT1T1T1(unsigned char minRate, unsigned char maxRate, unsigned char minRx, unsigned char maxRx)
{
    unsigned char conf;
    unsigned long mod;
    unsigned char rate;
    unsigned char v;

    v = PEEK(RAM_TRAIN_KIND, 1);
    POKE(RAM_TRAIN_KIND, v & 0xffdf, 1);
    _dp_disable_data_mode__Fv();
    _dp_get_modulation_type__FPUlPUcT2(&mod, &rate, &rate);
    selectConf(mod, minRate, maxRate, minRx, maxRx, &conf);
    handshake_status = 0;
    retrainsStarted++;
    if (!RATE_RANGE)
        rcdpi->conf.v = conf;
    RETRAIN = 1;
    rcflags.retraining = 1;
    rcflags.renegotiating = 0;
    rcflags.ownRetrain = 1;
    rcdpi->r05.bit.b7 = 0;
    _InitWaVariables__Fv();
    if (IS_V90)
        k56flags.startedV90 = 1;
    else if (IS_CLASS(CONF_K56))
        k56flags.startedK56 = 1;
}

void _dp_init_rate_renegotiation__FUcT1(unsigned char minRate, unsigned char maxRate)
{
    unsigned long mod;
    unsigned char conf;
    unsigned char rate;
    unsigned char v;

    v = PEEK(RAM_TRAIN_KIND, 1);
    POKE(RAM_TRAIN_KIND, v & 0xffdf, 1);
    _dp_disable_data_mode__Fv();
    _dp_get_modulation_type__FPUlPUcT2(&mod, &rate, &rate);
    if (mod == M_V32BIS)
        selectConf(mod, minRate, maxRate, minRate, maxRate, &conf);
    else
        selectConf(mod, 0, 32, minRate, maxRate, &conf);
    handshake_status = 0;
    renegotiationsStarted++;
    if (mod == M_K56 || mod == M_V90 || mod == M_V34 || mod == M_V32BIS || k56flags.startedK56 || k56flags.startedV90)
        RATE_RANGE = 0;
    if (!RATE_RANGE)
        rcdpi->conf.v = conf;
    RENEGOTIATE = 1;
    rcflags.retraining = 0;
    rcflags.renegotiating = 1;
    rcflags.becameRetrain = 0;
    rcflags.ownRenegotiation = 1;
    k56flags.b11Timed = 0;
    k56flags.renegotiationTimed = 0;
}

/* the far end's request: 0 none, 1 retrain, 2 rate renegotiation; a request also turns data mode off */
unsigned char _dp_detect_retrain__Fv(void)
{
    unsigned char kind;

    if (FAR_RETRAIN) {
        retrainsSeen++;
        rcflags.retraining = 1;
        rcflags.renegotiating = 0;
        rcflags.ownRetrain = 0;
        rcdpi->r05.bit.b7 = 0;
        _InitWaVariables__Fv();
        if (IS_V90)
            k56flags.startedV90 = 1;
        else if (IS_CLASS(CONF_K56))
            k56flags.startedK56 = 1;
        kind = 1;
    } else if (FAR_RENEGOTIATION) {
        kind = 2;
        renegotiationsSeen++;
        rcflags.retraining = 0;
        rcflags.renegotiating = 1;
        rcflags.becameRetrain = 0;
        rcflags.ownRenegotiation = 0;
        k56flags.b11Timed = 0;
        k56flags.renegotiationTimed = 0;
    } else {
        return 0;
    }
    _dp_disable_data_mode__Fv();
    handshake_status = 0;
    return kind;
}

/* return to data mode after a retrain or renegotiation, with the last mode, option and speed; overwrites the
   caller's v */
#define RESUME_DATA() \
    writeConnectRam(); \
    _WaV34Disc__Fv(); \
    _dp_enable_data_mode__FUcT1T1(dataMode, dataOption, dataSpeed); \
    if (IS_V90 || IS_CLASS(CONF_K56) || IS_CLASS(CONF_V34)) { \
        v = PEEK(0x600, 1); \
        POKE(0x459, v, 1); \
        v = PEEK(0x601, 1); \
        POKE(0x45b, v, 1); \
    } \
    if (IS_V90 && !k56flags.v90AsV34) { \
        START(b11Timer, 3000); \
        k56flags.b11Timed = 1; \
    }

unsigned char _dp_monitor_retrain__Fv(void)
{
    unsigned char v;

    _MonitorABcode__Fv();
    /* the rate 0 configurations are clear downs */
    if (rcdpi->conf.v == CONF_V90 || rcdpi->conf.v == CONF_K56 || rcdpi->conf.v == CONF_V32 || rcdpi->conf.v == 0xaf ||
        rcdpi->conf.v == CONF_V34 || rcdpi->conf.v == 0x40)
        return TRAIN_FAILED;
    if (rcflags.retraining) {
        if (IS_V90 && !k56flags.v90AsV34) {
            _MonitorV90Train__Fv();
        } else if (IS_CLASS(CONF_K56) && !k56flags.k56AsV34) {
            _MonitorK56Train__Fv();
        } else if (IS_CLASS(CONF_V34) || k56flags.k56AsV34 || k56flags.v90AsV34) {
            _MonitorV34Train__Fv();
        } else if (IS_CLASS(CONF_V32)) {
            _MonitorV32Train__Fv();
            if (handshake_status == 7)
                return TRAIN_FAILED;
        }
        if (_dp_carrier_detect__Fv() && CTS && !FAR_RETRAIN) {
            RATE_RANGE = rcflags.savedRateRange;
            readRateSequence(1);
            RESUME_DATA()
            return TRAIN_CONNECTED;
        } else if (rcflags.ownRetrain && (RETRAIN || !rcflags.progressed)) {
            return TRAIN_PENDING;
        }
        return TRAIN_RUNNING;
    }
    if (!_dp_carrier_detect__Fv() || !CTS) {
        if (IS_CLASS(CONF_V34) || k56flags.k56AsV34 || k56flags.v90AsV34)
            _MonitorV34RR__Fv();
        else if (IS_V90 && !k56flags.v90AsV34)
            _MonitorV90RR__Fv();
        START(retrainTimer, 20);
        if ((rcflags.ownRenegotiation && RENEGOTIATE) || rcflags.becameRetrain)
            return TRAIN_PENDING;
        return TRAIN_RUNNING;
    }
    if (!ENDED(retrainTimer))
        return TRAIN_RUNNING;
    RATE_RANGE = rcflags.savedRateRange;
    readRateSequence(0);
    FAR_RENEGOTIATION = 0;
    if (!rateSequence)
        return TRAIN_FAILED;
    RESUME_DATA()
    return TRAIN_RENEGOTIATED;
}

void _dp_abort_retrain__Fv(void)
{
}

/* size is 1 or 2 bytes; address bit 14 selects the high bank; returns 0 on a hardware fault or timeout */
unsigned short _read_dp_ram__FUsUc(unsigned short address, unsigned char size)
{
    if (_target_HwFault__Fv())
        return 0;
    if ((address >> 8) & 0x40)
        RAM_HIGH = 1;
    else
        RAM_HIGH = 0;
    rcdpi->ram.half.lo = (address >> 8) & 0x0f;
    rcdpi->ramAddress.v = address;
    RAM_BUSY = 1;
    START(limit, 500);
    while (RAM_BUSY) {
        if (ENDED(limit)) {
            _data_pump_error__Fv(1300);
            return 0;
        }
    }
    RAM_HIGH = 0;
    if (size == 1)
        return rcdpi->ramLow.v;
    return (rcdpi->ramHigh.v << 8) | rcdpi->ramLow.v;
}

void _write_dp_ram__FUsT1Uc(unsigned short address, unsigned short value, unsigned char size)
{
    if (_target_HwFault__Fv())
        return;
    rcdpi->ram.half.lo = (address >> 8) & 0x0f;
    if ((address >> 8) & 0x40)
        RAM_HIGH = 1;
    else
        RAM_HIGH = 0;
    RAM_WRITE = 1;
    rcdpi->ramAddress.v = address;
    rcdpi->ramLow.v = value;
    if (size == 2)
        rcdpi->ramHigh.v = value >> 8;
    RAM_BUSY = 1;
    START(limit, 500);
    while (RAM_BUSY) {
        if (ENDED(limit)) {
            _data_pump_error__Fv(1310);
            return;
        }
    }
    RAM_WRITE = 0;
    RAM_HIGH = 0;
}

void _init_biquad_cc__FUsT1T1T1T1T1(unsigned short base, unsigned short b0, unsigned short b1, unsigned short b2, unsigned short a1,
                    unsigned short a2)
{
    writeFilter(base, b0, b1, b2, a1, a2);
}

void _init_biquad_parameter_cc__FUsT1T1T1T1(unsigned short detector, unsigned short gain, unsigned short threshold,
                              unsigned short up, unsigned short down)
{
    writeDetector(detector, gain, threshold, up, down);
}

void _init_tonec_cc__Fv(void)
{
    tonec_at_1650 = 0;
    tonec_at_2100 = 0;
}

static void writeFilter(unsigned short base, unsigned short b0, unsigned short b1, unsigned short b2,
                        unsigned short a1, unsigned short a2)
{
    POKE(base++, b0, 2);
    POKE(base++, b1, 2);
    POKE(base++, b2, 2);
    POKE(base++, a1, 2);
    POKE(base, a2, 2);
}

/* words per detector in each filter bank; each level bank has one */
#define DETECTOR_FILTER_WORDS 6

static void writeDetector(unsigned short detector, unsigned short gain, unsigned short threshold, unsigned short up,
                          unsigned short down)
{
    unsigned short row;
    unsigned short at;

    at = (row = detector * DETECTOR_FILTER_WORDS) + 0x0ba0;
    POKE(at, gain, 2);
    at = row + 0x0aa0;
    POKE(at, threshold, 2);
    at = detector + 0x0ab8;
    POKE(at, up, 2);
    at = detector + 0x0bb8;
    POKE(at, down, 2);
}

/* pump RAM: bit 0 of each word is inferred to select a FIFO size; _dp_enable_data_mode
   sets both only for HDLC at speed code 5 or above */
#define RAM_FIFO_1 0x701
#define RAM_FIFO_2 0x702

static void setFifo2(void)
{
    unsigned short v;

    v = PEEK(RAM_FIFO_2, 1);
    v |= 1;
    POKE(RAM_FIFO_2, v, 1);
}

static void clearFifo2(void)
{
    unsigned short v;

    v = PEEK(RAM_FIFO_2, 1);
    v &= 0xfffe;
    POKE(RAM_FIFO_2, v, 1);
}

static void setFifo1(void)
{
    unsigned short v;

    v = PEEK(RAM_FIFO_1, 1);
    v |= 1;
    POKE(RAM_FIFO_1, v, 1);
}

static void clearFifo1(void)
{
    unsigned short v;

    v = PEEK(RAM_FIFO_1, 1);
    v &= 0xfffe;
    POKE(RAM_FIFO_1, v, 1);
}

void _newc__Fv(void)
{
    unsigned long end;

    NEW_CONF = 1;
    START(end, 200);
    while (NEW_CONF) {
        if (ENDED(end)) {
            _data_pump_error__Fv(1330);
            break;
        }
    }
}

void _dp_analyzer__Fv(void)
{
    if (!hookHeld) {
        if (rcdpi->conf.v == CONF_DIAL && DTMF_DIAL == 0) {
            if (TX_EMPTY) {
                if (ENDED(pulseEnd))
                    _target_dpNeedsHookControl__FUc(0);
            } else {
                START(pulseEnd, 100);
            }
        } else {
            _target_dpNeedsHookControl__FUc(0);
        }
    }
    if (rcflags.txIrqLater && ENDED(txIrqAt)) {
        rcdpi->r07.bit.b0 = 0;
        rcflags.txIrqLater = 0;
        TX_IRQ = 1;
    }
    if (k56flags.b11Timed && ENDED(b11Timer)) {
        POKE(0xb11, 0, 2);
        k56flags.b11Timed = 0;
    }
}

void _dp_set_v21_detector_fax__Fv(void)
{
    setToneC1650();
    START(detect_v21_timer, 100);
}

static void setToneC1650(void)
{
    TONE_C_ON = 1;
    writeFilter(FILTER_C_PASS, 0, 0, 0x7fff, 0, 0);
    writeFilter(FILTER_C_PASS + SECOND, 0, 0, 0x7fff, 0, 0);
    writeFilter(FILTER_C, 0x0306, 0xf9f9, 0x0307, 0xc147, 0x10a6);
    writeFilter(FILTER_C + SECOND, 0x0306, 0x010d, 0x0307, 0xc147, 0x106e);
    writeDetector(2, 0x7e67, 0x02df, 0x2a00, 0x1c00);
    tonec_at_1650 = 1;
    tonec_at_2100 = 0;
}

/* true if tone C is heard at least 100 ms after the detector was set and after the last poll
   that missed the tone; a gap between polls goes unseen */
char _dp_detect_v21_fax__Fv(void)
{
    if (TONE_C_HEARD) {
        if (ENDED(detect_v21_timer))
            return 1;
    } else {
        START(detect_v21_timer, 100);
    }
    return 0;
}

char _dp_detect_v21_in_high_speed_fax__Fv(void)
{
    return FLAG_HEARD;
}

char _dp_facsimile_data_mode__Fv(void)
{
    if (ORIGINATE == 1) {
        if (DSR && CTS) {
            if (!txQueued)
                clearFifo2();
            return 1;
        }
    } else if (rcdpi->r0a.bit.b7 && DCD) {
        if (rcdpi->conf.v == 0x01)
            POKE(0x4803, PEEK(0x4803, 2) & 0xffef, 2);
        else if (IS_CLASS(0xb0))
            POKE(0x270, 20, 1);
        return 1;
    }
    return 0;
}

/* pump RAM: FIFO trigger levels (inferred), and a word whose bit 0 selects HDLC idle flags or marks */
#define RAM_FIFO_LEVEL 0x32c
#define RAM_FLAGS 0x0b3

/* waits while busy, a test of CTS, is true; on timeout, reports code and returns from the enclosing function */
#define WAIT_CTS(busy, code) \
    START(limit, 500); \
    while (busy) { \
        if (ENDED(limit)) { \
            _data_pump_error__Fv(code); \
            return; \
        } \
    }

/* mode 2 is HDLC: option 1 idles with flags, any other with marks. speed is a TCI speed code.
   A timeout reports a pump error and returns before _dp_interrupt is installed; RTS may be left off. */
void _dp_enable_data_mode__FUcT1T1(unsigned char mode, unsigned char option, unsigned char speed)
{
    unsigned char v;
    unsigned char rts;

    dataMode = mode;
    dataOption = option;
    dataSpeed = speed;
    rcflags.f10 = 0;
    rcflags.txIrqLater = 0;
    rcflags.f36 = 0;
    rcflags.rxOnly = 0;
    rcflags.txOnly = 0;
    POKE(0x247, 0, 1);
    POKE(0x246, 0, 1);
    v = PEEK(0x089, 1);
    POKE(0x089, v | 0x40, 1);
    FIFO_ON = 1;
    rcdpi->r08.bit.b6 = 1;
    txQueued = 0;
    if (mode == 0) {
        v = PEEK(RAM_FIFO_LEVEL, 1);
        v &= 0x3d;
        if (speed < 5) {
            clearFifo2();
            clearFifo1();
            v |= 0x80;
            if (speed == 1) {
                FIFO_ON = 0;
                if (!RTS) {
                    rcflags.rxOnly = 1;
                    v &= 0x3f;
                } else {
                    rcflags.txOnly = 1;
                }
            }
        } else {
            setFifo1();
            clearFifo2();
            if (_ConvertTCISpeedToBps__FUc(_dp_get_rx_bit_rate__Fv()) <= _ConvertTCISpeedToBps__FUc(_dp_get_tx_bit_rate__Fv()) >> 1)
                v |= 0x40;
            else
                v |= 0x80;
        }
        POKE(RAM_FIFO_LEVEL, v, 1);
        if (rcflags.txOnly)
            TX_IRQ = 1;
        else
            RX_IRQ = 1;
    } else if (mode == 1) {
        clearFifo2();
        clearFifo1();
        v = PEEK(RAM_FIFO_LEVEL, 1);
        v &= 0x3f;
        v |= 0x82;
        POKE(RAM_FIFO_LEVEL, v, 1);
        (void)rcdpi->rx.v;
        RX_IRQ = 1;
    } else if (mode == 2) {
        v = PEEK(RAM_FIFO_LEVEL, 1);
        v &= 0x3f;
        if (speed < 5) {
            clearFifo2();
            clearFifo1();
            v |= 0x82;
            if (speed == 1)
                FIFO_ON = 0;
        } else {
            setFifo2();
            setFifo1();
            v |= 0xc2;
        }
        POKE(RAM_FIFO_LEVEL, v, 1);
        v = PEEK(RAM_FLAGS, 1);
        v = option == 1 ? v | 1 : v & ~1;
        POKE(RAM_FLAGS, v, 1);
        if (mode == 2 && !isFaxConf() && !k56flags.f37) {
            unsigned long n;

            rts = RTS;
            RTS = 0;
            WAIT_CTS(CTS, 1340)
            rcdpi->format.bit.b4 = 1;
            for (n = 1000; n; n--) {
            }
            RTS = rts;
            if (rts) {
                WAIT_CTS(!CTS, 1350)
            }
        } else {
            rcdpi->format.bit.b4 = 1;
        }
        START(limit, 500);
        while (RX_WAITING) {
            (void)rcdpi->rx.v;
            if (ENDED(limit)) {
                _data_pump_error__Fv(1360);
                return;
            }
        }
        if (FIFO_ON) {
            POKE(0x247, 4, 1);
            rcflags.savedFifo = 1;
        } else {
            rcflags.savedFifo = 0;
            POKE(0x246, 4, 1);
        }
        v = PEEK(RAM_RATE_CONTROL, 1);
        POKE(RAM_RATE_CONTROL, v | 0x40, 1);
        NEW_STATUS = 0;
        rcflags.f27 = rcdpi->r0a.bit.b5;
        rcflags.f26 = rcdpi->r0a.bit.b4;
        rcflags.f25 = rcdpi->r0a.bit.b3;
        rcflags.f24 = rcdpi->r0a.bit.b0;
        STATUS_IRQ = 1;
        RX_IRQ = 1;
    } else {
        POKE(RAM_FIFO_LEVEL, 0xc0, 1);
        setFifo1();
        clearFifo2();
        if (rcdpi->format.bit.b4) {
            if (!isFaxConf()) {
                rts = RTS;
                RTS = 0;
                WAIT_CTS(CTS, 1370)
                rcdpi->format.bit.b4 = 0;
                RTS = rts;
                if (rts) {
                    WAIT_CTS(!CTS, 1380)
                }
            } else {
                rcdpi->format.bit.b4 = 0;
            }
        }
        RX_IRQ = 1;
    }
    _target_InstallDpIrq__FPFv_v(_dp_interrupt__Fv);
}

void _dp_disable_data_mode__Fv(void)
{
    unsigned char rts;
    unsigned char cts;

    _target_InstallDpIrq__FPFv_v(0);
    TX_IRQ = 0;
    RX_IRQ = 0;
    STATUS_IRQ = 0;
    if (rcdpi->format.bit.b4) {
        cts = CTS;
        rts = RTS;
        RTS = 0;
        WAIT_CTS(CTS, 1390)
        rcdpi->format.bit.b4 = 0;
        RTS = rts;
        if (rts && cts) {
            WAIT_CTS(!CTS, 1400)
        }
    }
}

/* the interrupt keeps TX_IRQ off; a change made inside it goes to the copy it restores at its end */
void _dp_enable_tx_irqs__Fv(void)
{
    if (rcflags.inInterrupt)
        rcflags.savedTxIrq = 1;
    else
        TX_IRQ = 1;
}

void _dp_disable_tx_irqs__Fv(void)
{
    if (rcflags.inInterrupt)
        rcflags.savedTxIrq = 0;
    else
        TX_IRQ = 0;
}

char _dp_tx_irqs_enabled__Fv(void)
{
    char on;

    if (rcflags.f10 || rcflags.txIrqLater || rcflags.f36)
        return 1;
    on = rcflags.inInterrupt ? rcflags.savedTxIrq : TX_IRQ;
    return on;
}

char _dp_get_rx_data_byte__FPUc(unsigned char *out)
{
    if (RX_WAITING || RX_FULL) {
        *out = rcdpi->rx.v;
        return 1;
    }
    return 0;
}

char _dp_ready_to_tx_data__Fv(void)
{
    if (rcflags.rxOnly)
        return 0;
    else
        return FIFO_ON ? TX_ROOM : TX_EMPTY;
}

void _dp_tx_data_byte__FUc(unsigned char c)
{
    rcdpi->tx.v = c;
}

void _dp_fill_tx_fifo__Fv(void)
{
}

/* ms (inferred) the transmit FIFO takes to empty at the present rate */
unsigned long _dp_get_tx_fifo_empty_time__Fv(void)
{
    unsigned char rate;

    rate = _dp_get_tx_bit_rate__Fv();
    if (txQueued == 1) {
        switch (rate) {
        case 2: return 96;
        case 3: return 48;
        case 4: return 24;
        case 5: return 16;
        case 6: return 12;
        case 7: return 10;
        case 8: return 8;
        }
        return 1;
    } else {
        if (rate > 5)
            return 2;
        switch (rate) {
        case 0: return 171;
        case 1:
            /* inferred dead code: it only changes which CPU register the compiler picks below */
            if (0)
                dataMode = 0;
            if (rcdpi->format.bit.b4)
                return 13;
            return 4;
        case 2: return 11;
        case 3: return 6;
        case 4: return 3;
        case 5: return 2;
        }
    }
    return 1;
}

char _dp_test_irq_pending__Fv(void)
{
    if (!rcdpi->irq.bit.b6 && !rcdpi->irq.bit.b7 && !rcdpi->control.bit.b7 && !rcdpi->control.bit.b6)
        return 0;
    return 1;
}

void _dp_interrupt__Fv(void)
{
    unsigned short left = 50;

    rcflags.inInterrupt = 1;
    rcflags.savedTxIrq = TX_IRQ;
    rcflags.savedStatusIrq = STATUS_IRQ;
    rcflags.savedRxIrq = RX_IRQ;
    TX_IRQ = 0;
    STATUS_IRQ = 0;
    RX_IRQ = 0;
    do {
        NEW_STATUS = 0;
        _dce_interrupt__Fv();
        NEW_STATUS = 0;
        if (left-- == 0) {
            _data_pump_error__Fv(1470);
            return;
        }
    } while (RX_FULL || (rcflags.savedTxIrq && TX_EMPTY) || (rcflags.savedStatusIrq && NEW_STATUS));
    TX_IRQ = rcflags.savedTxIrq;
    STATUS_IRQ = rcflags.savedStatusIrq;
    RX_IRQ = rcflags.savedRxIrq;
    rcflags.inInterrupt = 0;
}

/* a clear down is a renegotiation to rate 0 */
void _dp_start_sending_clear_down__Fv(void)
{
    _dp_disable_data_mode__Fv();
    if ((rcdpi->conf.v >= CONF_V34_FIRST && rcdpi->conf.v <= CONF_V34_LAST) ||
        (rcdpi->conf.v >= 0x91 && rcdpi->conf.v <= 0x9d) || IS_V90) {
        RATE_RANGE = 0;
        rcdpi->conf.v = CONF_V34;
        RENEGOTIATE = 1;
        START(clearDownEnd, 2000);
        clearDownStarted = 1;
    } else if (rcdpi->conf.v >= 0x71 && rcdpi->conf.v <= 0x76) {
        RATE_RANGE = 0;
        rcdpi->conf.v = CONF_V32;
        RENEGOTIATE = 1;
        START(clearDownEnd, 1000);
        clearDownStarted = 1;
    } else {
        clearDownStarted = 0;
    }
}

char _dp_is_clear_down_sent__Fv(void)
{
    if (clearDownStarted && RENEGOTIATE && !ENDED(clearDownEnd))
        return 0;
    return 1;
}

unsigned long _dp_read_ram_location__FUs(unsigned short address)
{
    return PEEK(address, 2);
}

unsigned short _dp_report_fw__Fv(void)
{
    return _DspDbGetRamFlexPcmVersion__Fv();
}

/* pump RAM: the option byte, and its bit that is set when the pump has V.90 */
#define RAM_OPTIONS 0x09f
#define OPTION_V90 0x80

void _dp_get_avail_mod_type__FPUlPUc(unsigned long *mods, unsigned char *maxRate)
{
    if (!(PEEK(RAM_OPTIONS, 1) & OPTION_V90))
        *mods = 0x005f00ff;
    else
        *mods = 0x005f02ff;
    if (*mods & (M_K56 | M_V90))
        *maxRate = 56;
    else
        *maxRate = 32;
}

#define SEND_CONF(on, c) \
    rcdpi->r07.bit.b0 = on; \
    rcdpi->conf.v = c; \
    break

#define SEND_FAX(on, c) \
    _dp_set_short_train__FUc(on); \
    rcdpi->conf.v = c; \
    break

#define SEND_V34(r) \
    _dp_set_modulation_type__FUlUcT2T2T2(M_V34, r, r, r, r); \
    v34 = 1; \
    break

/* approval tests: sends a DTMF digit, a tone or the signal of one modulation */
void _dp_transmit_PTT__FUcT1T1(unsigned char test, unsigned char guard, unsigned char dB)
{
    char v34 = 0;

    _dp_set_tx_level__FUc(dB);
    if (test <= 15) {
        _dp_set_dtmf_duration__FUsT1(0, 0);
        _dp_set_dial_mode__Fv();
        if (test < 10) {
            _dp_dial_number__FUc(test);
        } else {
            switch (test) {
            case 10: _dp_dial_number__FUc(14); break;
            case 11: _dp_dial_number__FUc(10); break;
            case 12: _dp_dial_number__FUc(11); break;
            case 13: _dp_dial_number__FUc(12); break;
            case 14: _dp_dial_number__FUc(15); break;
            case 15: _dp_dial_number__FUc(13); break;
            }
        }
        return;
    } else {
        switch (test) {
        case 16: SEND_CONF(1, 0xa0);
        case 17: SEND_CONF(1, 0xa8);
        case 18: SEND_CONF(1, 0xa4);
        case 19: SEND_CONF(1, 0xa1);
        case 21: SEND_CONF(1, 0x52);
        case 22: SEND_CONF(1, 0x84);
        case 23:
            _dp_set_guard_tone__FUc(guard);
            rcdpi->conf.v = 0x51;
            break;
        case 24:
            _dp_set_guard_tone__FUc(guard);
            SEND_CONF(0, 0x82);
        case 25: SEND_CONF(0, 0xa0);
        case 26: rcdpi->conf.v = 0x75; break;
        case 27: rcdpi->conf.v = 0x76; break;
        case 28: SEND_CONF(0, 0xa8);
        case 29: SEND_CONF(0, 0xa4);
        case 30: SEND_CONF(0, 0xa1);
        case 31:
            rcdpi->conf.v = 0x86;
            return;
        case 32:
            _dp_start_tone_generator__FUs(2100);
            return;
        case 33:
            _dp_set_guard_tone__FUc(2);
            rcdpi->conf.v = 0x86;
            break;
        case 34:
            _dp_start_tone_generator__FUs(1300);
            return;
        case 35:
            _dp_start_tone_generator__FUs(1100);
            return;
        case 36: break;
        case 37: rcdpi->conf.v = 0x01; break;
        case 38: rcdpi->conf.v = 0x02; break;
        case 39: rcdpi->conf.v = 0x12; break;
        case 40: rcdpi->conf.v = 0x14; break;
        case 41: SEND_FAX(0, 0xb8);
        case 42: SEND_FAX(1, 0xb8);
        case 43: SEND_FAX(0, 0xb4);
        case 44: SEND_FAX(1, 0xb4);
        case 45: SEND_FAX(0, 0xb2);
        case 46: SEND_FAX(1, 0xb2);
        case 47: SEND_FAX(0, 0xb1);
        case 48: SEND_FAX(1, 0xb1);
        case 49: rcdpi->conf.v = 0x71; break;
        case 50: rcdpi->conf.v = 0x75; break;
        case 51: rcdpi->conf.v = 0x71; break;
        case 52: rcdpi->conf.v = 0x78; break;
        case 53: rcdpi->conf.v = 0x74; break;
        case 54: rcdpi->conf.v = 0x72; break;
        case 55: rcdpi->conf.v = 0x76; break;
        case 56: SEND_V34(5);
        case 57: SEND_V34(6);
        case 58: SEND_V34(7);
        case 59: SEND_V34(8);
        case 60: SEND_V34(12);
        case 61: SEND_V34(13);
        case 62: SEND_V34(14);
        case 63: SEND_V34(21);
        case 64: SEND_V34(22);
        case 65: SEND_V34(23);
        case 66: SEND_V34(25);
        case 67: SEND_V34(29);
        case 68: SEND_V34(32);
        default: return;
        }
    }
    if (v34)
        USE_V34_CONF();
    AUTO_MODE = 0;
    RTS = 1;
    rcdpi->r09.bit.b2 = 1;
    rcdpi->r09.bit.b0 = 1;
    rcdpi->r15.bit.b1 = 1;
    ANALOG_LOOP = 1;
    if (v34) {
        START_V34()
    } else {
        _newc__Fv();
    }
}

void _dp_set_volume__FUc(unsigned char level)
{
    if (level == 1)
        rcdpi->volume.ends.top = volume_state = 3;
    else if (level == 2)
        rcdpi->volume.ends.top = volume_state = 1;
    else if (level == 3)
        rcdpi->volume.ends.top = volume_state = 2;
    else
        rcdpi->volume.ends.top = volume_state = 0;
}

unsigned char _dp_get_eqm10__Fv(void)
{
    return PEEK(RAM_ERROR10, 1);
}

char _dp_will_eqm_be_ok__FUlUc(unsigned long mod, unsigned char rate)
{
    (void)mod;
    (void)rate;
    if (_dp_get_eqm10__Fv() < 10)
        return 1;
    return 0;
}

unsigned char _dp_get_rx_baud_rate__Fv(void)
{
    if ((IS_V90 && !k56flags.v90AsV34) || (IS_CLASS(CONF_K56) && !k56flags.k56AsV34))
        return 10;
    else
        return PEEK(RAM_SYMBOL_RATE, 1);
}

unsigned char _dp_get_tx_baud_rate__Fv(void)
{
    return PEEK(RAM_SYMBOL_RATE, 1);
}

/* the four converters below give the TCI speed code of a pump rate index */
static unsigned char v90Speed(unsigned char r)
{
    switch (r) {
    case 1: r = 14; break;
    case 2: r = 16; break;
    case 3: r = 17; break;
    case 4: r = 19; break;
    case 5: r = 20; break;
    case 6: r = 23; break;
    case 7: r = 24; break;
    case 8: r = 25; break;
    case 9: r = 28; break;
    case 10: r = 29; break;
    case 11: r = 30; break;
    case 12: r = 32; break;
    case 13: r = 33; break;
    case 14: r = 34; break;
    case 15: r = 36; break;
    case 16: r = 37; break;
    case 17: r = 38; break;
    case 18: r = 40; break;
    case 19: r = 41; break;
    case 20: r = 42; break;
    case 21: r = 44; break;
    case 22: r = 45; break;
    }
    return r;
}

static unsigned char k56Speed(unsigned char r)
{
    switch (r) {
    case 1: r = 19; break;
    case 2: r = 22; break;
    case 3: r = 24; break;
    case 4: r = 26; break;
    case 5: r = 29; break;
    case 6: r = 31; break;
    case 7: r = 33; break;
    case 8: r = 35; break;
    case 9: r = 37; break;
    case 10: r = 39; break;
    case 11: r = 41; break;
    case 12: r = 43; break;
    case 13: r = 45; break;
    }
    return r;
}

static unsigned char v34Speed(unsigned char r)
{
    switch (r) {
    case 1: r = 3; break;
    case 2: r = 4; break;
    case 3: r = 5; break;
    case 4: r = 6; break;
    case 5: r = 7; break;
    case 6: r = 8; break;
    case 7: r = 9; break;
    case 8: r = 10; break;
    case 9: r = 11; break;
    case 10: r = 12; break;
    case 11: r = 13; break;
    case 12: r = 15; break;
    case 13: r = 18; break;
    case 14: r = 21; break;
    }
    return r;
}

static unsigned char registerSpeed(unsigned char r)
{
    switch (r) {
    case 0:
    case 1: r = 1; break;
    case 2: r = 2; break;
    case 3: r = 3; break;
    case 4: r = 4; break;
    case 5: r = 6; break;
    case 6: r = 7; break;
    case 7: r = 8; break;
    case 8: r = 5; break;
    case 9: r = 9; break;
    case 10: r = 10; break;
    case 11: r = 11; break;
    case 12: r = 12; break;
    case 13: r = 13; break;
    case 14: r = 15; break;
    case 15: r = 18; break;
    case 16: r = 21; break;
    case 17: r = 19; break;
    case 18: r = 22; break;
    case 19: r = 24; break;
    case 20: r = 26; break;
    case 21: r = 29; break;
    case 22: r = 31; break;
    case 23: r = 33; break;
    case 24: r = 35; break;
    case 25: r = 37; break;
    case 26: r = 39; break;
    case 27: r = 41; break;
    case 28: r = 43; break;
    case 29: r = 45; break;
    }
    return r;
}

unsigned char _dp_get_tx_bit_rate__Fv(void)
{
    if (IS_CLASS(CONF_K56) || IS_CLASS(CONF_V34) || IS_V90)
        return registerSpeed(rcdpi->speed.five.low);
    else
        return registerSpeed(rcdpi->speed.half.lo);
}

unsigned char _dp_get_rx_bit_rate__Fv(void)
{
    if (IS_V90 && !k56flags.v90AsV34)
        return v90Speed(PEEK(RAM_RX_RATE, 1));
    if (IS_CLASS(CONF_K56) && !k56flags.k56AsV34)
        return k56Speed(PEEK(RAM_RX_RATE, 1));
    if (IS_CLASS(CONF_V34) || k56flags.k56AsV34 || k56flags.v90AsV34)
        return v34Speed(PEEK(RAM_RX_RATE, 1));
    return registerSpeed(rcdpi->speed.half.lo);
}

char _dp_test__Fv(void)
{
    rcdpi = (volatile Pump *)_targetGetComMemInterfaceAddr__Fv();
    if (!_dp_hardware_reset__Fv())
        return 0;
    return 1;
}
