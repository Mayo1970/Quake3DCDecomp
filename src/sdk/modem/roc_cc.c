/* modem.lib roc_cc.obj: sets up the data pump's tone detectors, with dial tone and call progress filters by country
 * profile. */
#ifdef __GNUC__
/* Host build only: the layout needs char bit-fields. */
#pragma GCC diagnostic ignored "-Wpedantic"
#endif
/* the pump's registers: one byte in each longword */
typedef union {
    unsigned char v;
    unsigned char pad[4];
} Reg;

typedef union {
    unsigned char v;
    struct {
        unsigned char : 1;
        unsigned char toneC : 1;
        unsigned char : 6;
    } bit;
    unsigned char pad[4];
} ToneReg;

typedef union {
    unsigned char v;
    struct {
        unsigned char toneA : 1;
        unsigned char : 7;
    } bit;
    unsigned char pad[4];
} HeardReg;

typedef struct {
    Reg r00[2];
    ToneReg r02;
    Reg r03[8];
    HeardReg heard;
    Reg r0c[6];
    Reg conf;
} Pump;

typedef struct {
    unsigned short b0, b1, b2, a1, a2;
} Biquad;

typedef struct {
    Biquad first, second;
    unsigned short scale, gain, threshold;
    unsigned short onTicks, offTicks; /* tone and gap lengths until measured; onTicks == 0 for no cadence */
} ToneFilter;

extern volatile Pump *rcdpi;

void _init_biquad_cc__FUsT1T1T1T1T1(unsigned short address, unsigned short b0, unsigned short b1,
                                    unsigned short b2, unsigned short a1, unsigned short a2);
void _init_biquad_parameter_cc__FUsT1T1T1T1(unsigned short detector, unsigned short gain, unsigned short threshold,
                                            unsigned short up, unsigned short down);
void _init_tonec_cc__Fv(void);
void _target_dpNeedsHookControl__FUc(unsigned char on);
void _setup_timer__FPUlUl(unsigned long *when, unsigned long ticks);
char _timer_expired__FUl(unsigned long when);

/* amplitude ratios for 0 to 5 dB in 1 dB steps, in units of 1/10000 */
static const unsigned short gains[6] = {10000, 11220, 12589, 14125, 15848, 17782};

#define LEVELS(scale) scale, 31536, 1231
#define TONE_1 {0x08c2, 0xee7c, 0x08c2, 0xc774, 0x74fe}
#define DEFAULT_TONE(scale) \
    {TONE_1, {0x08c2, 0x1184, 0x08c2, 0xcd4f, 0x6495}, LEVELS(scale), 0, 0}
/* pairs of a dial tone filter, then a call progress filter; PickFilter maps profiles to pairs */
static const ToneFilter filters[42] = {
    DEFAULT_TONE(1280),
    DEFAULT_TONE(512),
    {{0x14e2, 0xcfe8, 0x1c3d, 0xd0ab, 0x69f2},
     {0x1bad, 0xe51c, 0x1c3d, 0xd0ab, 0x6583}, LEVELS(3328), 0, 0},
    {{0x081c, 0xeeff, 0x08fc, 0xc505, 0x742f},
     {0x079b, 0xf904, 0x08fc, 0xc63e, 0x6e34}, LEVELS(512), 0, 0},
    {{0x0a52, 0xea5a, 0x0b70, 0xc467, 0x74c9},
     {0x0b35, 0xfcf7, 0x0b70, 0xc5a2, 0x6ddd}, LEVELS(2048), 0, 0},
    DEFAULT_TONE(1024),
    {{0x0da1, 0xe9c9, 0x0f6d, 0xc5a2, 0x70ba},
     {0x0e37, 0xe269, 0x0f6d, 0xc505, 0x7643}, LEVELS(512), 0, 0},
    {{0x0937, 0xefb8, 0x0997, 0xc289, 0x757e},
     {0x0937, 0xeda6, 0x0997, 0xc289, 0x7377}, LEVELS(512), 0, 0},
    {{0x095a, 0xed34, 0x09bd, 0xc289, 0x769a},
     {0x07e3, 0xf293, 0x09bd, 0xc289, 0x7308}, LEVELS(1792), 0, 0},
    {{0x1851, 0xcb39, 0x1eb2, 0xcd4f, 0x6bdf},
     {0x1851, 0xd625, 0x1eb2, 0xcd4f, 0x6845}, LEVELS(2304), 120, 540},
    {{0x1153, 0xdd2f, 0x1209, 0xc505, 0x742f},
     {0x109f, 0xe9bd, 0x1209, 0xc6ba, 0x6be3}, LEVELS(1536), 0, 0},
    {{0x0a60, 0xeaa7, 0x0b42, 0xc505, 0x745b},
     {0x0987, 0xf73f, 0x0b42, 0xc63e, 0x6bdb}, LEVELS(1280), 0, 0},
    DEFAULT_TONE(1280),
    DEFAULT_TONE(352),
    {{0x09ae, 0xebe5, 0x0a81, 0xc3c9, 0x7669},
     {0x0882, 0xf3d9, 0x0a81, 0xc3c9, 0x7086}, LEVELS(1672), 0, 0},
    {{0x14af, 0xd336, 0x186f, 0xcb01, 0x6f16},
     {0x143c, 0xddef, 0x186f, 0xcb01, 0x6990}, LEVELS(1573), 0, 0},
    DEFAULT_TONE(2304),
    DEFAULT_TONE(1536),
    {{0x1004, 0xe100, 0x10ae, 0xc289, 0x757e},
     {0x1004, 0xe223, 0x10ae, 0xc289, 0x744d}, LEVELS(384), 0, 0},
    {{0x0a7a, 0xeb42, 0x0ae8, 0xc63e, 0x71e5},
     {0x08d6, 0xf7b4, 0x0ae8, 0xc9d5, 0x6d2f}, LEVELS(368), 0, 0},
    {{0x0807, 0xeefe, 0x09e9, 0xc147, 0x7675},
     {0x0807, 0xf02e, 0x09e9, 0xc147, 0x74a5}, LEVELS(1536), 0, 0},
    {{0x0d49, 0xe32e, 0x1066, 0xc3c9, 0x74ab},
     {0x0d49, 0xe66f, 0x1066, 0xc3c9, 0x71dc}, LEVELS(768), 0, 0},
    {{0x3dbe, 0x87d4, 0x4049, 0xc289, 0x769a},
     {0x3dbe, 0x903c, 0x4049, 0xc289, 0x70be}, LEVELS(3328), 0, 0},
    {{0x0b94, 0xe6f0, 0x0dfc, 0xcb01, 0x6e21},
     {0x0b94, 0xf53f, 0x0dfc, 0xc9d5, 0x69d7}, LEVELS(364), 0, 0},
    {{0x090b, 0xec04, 0x0b2a, 0xcc29, 0x6ddd},
     {0x090b, 0x037d, 0x0b2a, 0xcc29, 0x662e}, LEVELS(896), 0, 0},
    {{0x090b, 0xec04, 0x0b2a, 0xcc29, 0x6ddd},
     {0x090b, 0x037d, 0x0b2a, 0xcc29, 0x662e}, LEVELS(1024), 0, 0},
    DEFAULT_TONE(1280),
    DEFAULT_TONE(512),
    {{0x04b5, 0xfe99, 0x04b5, 0xc8b9, 0x6b63},
     {0x2ab9, 0xaaaa, 0x2ab9, 0xc58e, 0x7637}, LEVELS(1536), 0, 0},
    {{0x026b, 0x021c, 0x026b, 0xcbcb, 0x67ab},
     {0x24c8, 0xb67e, 0x24c8, 0xc6c2, 0x75dd}, LEVELS(512), 0, 0},
    {{0x0a45, 0xea76, 0x0b61, 0xc467, 0x74c9},
     {0x930a, 0xf693, 0x0b61, 0xc5a2, 0x6dde}, LEVELS(2048), 0, 0},
    DEFAULT_TONE(1024),
    {{0x0c08, 0xe726, 0x0d0e, 0xc505, 0x7377},
     {0x0b89, 0xed33, 0x0d0e, 0xc63e, 0x6f4c}, LEVELS(2048), 0, 0},
    {{0x06f1, 0xf182, 0x07b1, 0xc505, 0x7377},
     {0x06a7, 0xf9f4, 0x07b1, 0xc63e, 0x6f15}, LEVELS(1024), 0, 0},
    {{0x095a, 0xed34, 0x09bd, 0xc289, 0x769a},
     {0x07e3, 0xf293, 0x09bd, 0xc289, 0x7308}, LEVELS(2304), 0, 0},
    {{0x0a7a, 0xeb42, 0x0ae8, 0xc63e, 0x71e5},
     {0x08d6, 0xf7b4, 0x0ae8, 0xc9d5, 0x6d2f}, LEVELS(2304), 0, 0},
    {{0x2dbe, 0xa0b5, 0x31a2, 0xc505, 0x7a69},
     {0x2dbe, 0xaf2f, 0x31a2, 0xc505, 0x6c7e}, LEVELS(2048), 0, 0},
    {{0x1811, 0xcab8, 0x1db7, 0xcc29, 0x6e2a},
     {0x1811, 0xd707, 0x1db7, 0xcc29, 0x662e}, LEVELS(1536), 0, 0},
    {{0x0fc9, 0xdf93, 0x10c7, 0xc505, 0x76b0},
     {0x0f25, 0xe794, 0x10c7, 0xc63e, 0x7057}, LEVELS(2048), 0, 0},
    {{0x0920, 0xed42, 0x09b3, 0xc505, 0x76b0},
     {0x0863, 0xf860, 0x09b3, 0xc63e, 0x7057}, LEVELS(832), 0, 0},
    {{0x0a45, 0xea76, 0x0b61, 0xc467, 0x74c9},
     {0x930a, 0xf693, 0x0b61, 0xc5a2, 0x6dde}, LEVELS(4096), 0, 0},
    {{0x08c2, 0xee7c, 0x08c2, 0xc774, 0x74fe},
     {0x0bc2, 0x1184, 0x08c2, 0xcd4f, 0x6495}, LEVELS(304), 0, 0},
};

/* the tone and gap lengths that FollowCadence repeats while the pump makes its own tone */
static struct {
    char tone, measuring;
    unsigned long onTicks, offTicks, since;
} cadence;
static const ToneFilter *filter;

static void ResetCadence(void);
static char FollowCadence(char tone, char own);
static const ToneFilter *PickFilter(unsigned short profile, unsigned char progress);

void _dp_set_handshake_tone_detector__FUcT1(unsigned short profile, unsigned char progress)
{
    filter = PickFilter(profile, progress);
    _target_dpNeedsHookControl__FUc(0);
#define BIQUAD(address, q) _init_biquad_cc__FUsT1T1T1T1T1(address, (q).b0, (q).b1, (q).b2, (q).a1, (q).a2)
    BIQUAD(0x0aa1, filter->first);
    BIQUAD(0x0ba1, filter->second);
    _init_biquad_parameter_cc__FUsT1T1T1T1(0, filter->gain, filter->threshold,
                                           filter->scale * gains[0] / 10000, filter->scale * gains[0] / 10000);
    /* detector B: 2225 Hz */
    _init_biquad_cc__FUsT1T1T1T1T1(0x0aa7, 0x0205, 0xfbf9, 0x0206, 0xc147, 0xd22d);
    _init_biquad_cc__FUsT1T1T1T1T1(0x0ba7, 0x0205, 0x0380, 0x0206, 0xc147, 0xd1f8);
    _init_biquad_parameter_cc__FUsT1T1T1T1(1, 0x7e67, 0x02df, 0x2a00, 0x1c00);
    /* detector C: 1300 Hz */
    rcdpi->r02.bit.toneC = 1;
    _init_biquad_cc__FUsT1T1T1T1T1(0x0ab2, 0, 0, 0x7fff, 0, 0);
    _init_biquad_cc__FUsT1T1T1T1T1(0x0bb2, 0, 0, 0x7fff, 0, 0);
    _init_biquad_cc__FUsT1T1T1T1T1(0x0aad, 0x0244, 0xfb7b, 0x0245, 0xc147, 0x35a7);
    _init_biquad_cc__FUsT1T1T1T1T1(0x0bad, 0x0244, 0x00ca, 0x0245, 0xc147, 0x3574);
    _init_biquad_parameter_cc__FUsT1T1T1T1(2, 0x7e67, 0x02df, 0x2a00, 0x1c00);
    ResetCadence();
    _init_tonec_cc__Fv();
}

unsigned char _dp_filter_test__Fv(void)
{
    return FollowCadence(rcdpi->heard.bit.toneA, rcdpi->conf.v == 0x80);
}

static void ResetCadence(void)
{
    cadence.tone = 0;
    cadence.measuring = 1;
    cadence.since = 0;
    cadence.onTicks = filter->onTicks;
    cadence.offTicks = filter->offTicks;
}

static char FollowCadence(char tone, char own)
{
    if (filter->onTicks == 0)
        return tone;
    if (!own) {
        if (tone != cadence.tone) {
            if (cadence.measuring) {
#define SLACK_TICKS 3 /* added to each measured length */
                if (cadence.tone) {
                    _setup_timer__FPUlUl(&cadence.onTicks, 0);
                    cadence.onTicks = cadence.onTicks - cadence.since + SLACK_TICKS;
                } else {
                    _setup_timer__FPUlUl(&cadence.offTicks, 0);
                    cadence.offTicks = cadence.offTicks - cadence.since + SLACK_TICKS;
                }
            }
            _setup_timer__FPUlUl(&cadence.since, 0);
            cadence.measuring = 1;
            cadence.tone = tone;
        }
        return tone;
    } else {
        unsigned long from = cadence.since;

        if (cadence.tone) {
            if (_timer_expired__FUl(cadence.onTicks + from)) {
                cadence.tone = 0;
                _setup_timer__FPUlUl(&cadence.since, 0);
            }
        } else {
            if (_timer_expired__FUl(cadence.offTicks + from)) {
                cadence.tone = 1;
                _setup_timer__FPUlUl(&cadence.since, 0);
            }
        }
        cadence.measuring = 0;
        return cadence.tone;
    }
}

static const ToneFilter *PickFilter(unsigned short profile, unsigned char progress)
{
#define P(n, pair) \
    case n: \
        if (!progress) \
            return &filters[2 * pair]; \
        else \
            return &filters[2 * pair + 1];
    switch (profile) {
    P(0, 0)
    P(1, 1)
    P(2, 2)
    P(3, 3)
    P(4, 4)
    P(5, 5)
    P(6, 6)
    P(7, 11)
    P(8, 10)
    P(9, 12)
    P(10, 9)
    P(11, 8)
    P(12, 7)
    P(13, 15)
    P(14, 0)
    P(15, 13)
    P(16, 14)
    P(17, 0)
    P(18, 0)
    P(19, 0)
    P(20, 0)
    P(21, 16)
    P(22, 0)
    P(23, 0)
    P(24, 0)
    P(25, 0)
    P(26, 17)
    P(27, 0)
    P(28, 0)
    P(29, 0)
    P(30, 18)
    P(31, 0)
    P(32, 0)
    P(33, 0)
    P(34, 19)
    P(35, 0)
    P(36, 20)
    P(37, 0)
    P(38, 0)
    P(39, 0)
    P(40, 0)
    P(41, 0)
    default:
        return &filters[0];
    }
}
