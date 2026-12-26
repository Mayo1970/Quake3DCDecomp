/* modem.lib country.obj: S-register limits and call progress cadence tests of the selected country. */
typedef struct {
    unsigned char reg, init, min, max;
} Slimit;

typedef struct {
    unsigned short max, min;
} Span;

typedef struct {
    Span on1, off1, on2, off2;
} Cadence;

typedef struct {
    unsigned char name[32];
    unsigned short id;
    unsigned char toneLevel, toneTable, toneOn, toneOff;
    unsigned short pulseBreak, fastPulseBreak, pulsePause, fastPulsePause;
    unsigned char pulseFormat;
    Cadence busy, ringback, unobtainable, congested, dialtone;
    unsigned long firstDialtone, nextDialtone;
    unsigned char pumpOpt1, pumpOpt2, s35;
    unsigned short ringOff, ringOn;
    unsigned short blOptions, blDelayAfter, blDelaySecs, blBarAfter, blBarMins, blExpireMins;
    unsigned short blCountEvents, blReservedEvents, blClearNumber, blClearAll;
    unsigned short redialDelay, answerToneTime, blindDialDelay, muteDelay, unmuteDelay;
    unsigned short hookFlashTime, options, resetFlags, handshakeTones;
} country_st;

extern unsigned char busy_cntr;

void _target_set_country__FUc(unsigned char code);
char _target_check_country__FUc(unsigned char code);
void _targetGetCountryInfo__FUcPP10country_stPP6Slimit(unsigned char code, country_st **country, Slimit **limits);

country_st *cur_cnt;
Slimit *cur_slimits;
static unsigned char countryCode;
static unsigned char dialtoneSeen;
static unsigned char dialtoneState;
static unsigned char dialtoneCycles;
static unsigned char progressSeen;
static unsigned char busyState;
static unsigned char ringbackState;
static unsigned char ringbackCycles;
static unsigned char congestedState;
static unsigned char congestedCycles;
static unsigned char unobtainableState;
static unsigned char unobtainableCycles;

static const unsigned char pulseNext[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 0};
static const unsigned char pulseMirror[10] = {0, 9, 8, 7, 6, 5, 4, 3, 2, 1};

#define END 0xff
#define IN_SPAN(t, span) ((t) <= (span).max && (t) >= (span).min)

void _country_InitCountry__FUc(unsigned char code)
{
    countryCode = code;
    _target_set_country__FUc(code);
    _targetGetCountryInfo__FUcPP10country_stPP6Slimit(code, &cur_cnt, &cur_slimits);
}

char _country_CheckCountry__FUc(unsigned char code)
{
    if (!_target_check_country__FUc(code))
        return 0;
    return 1;
}

void _country_CheckSregLimits__FUcPUc(unsigned char reg, unsigned char *value)
{
    Slimit *l;
    int now, bound;

    for (l = cur_slimits; l->reg != END; l++) {
        if (l->reg == reg) {
            *value = (unsigned char)(now = (signed char)*value) > (unsigned char)(bound = (signed char)l->min) ? now : bound;
            *value = (unsigned char)(now = (signed char)*value) < (unsigned char)(bound = (signed char)l->max) ? now : bound;
            return;
        }
    }
}

void _country_CheckAllSregLimits__FPUc(unsigned char *regs)
{
    Slimit *l;
    unsigned char *r;
    unsigned char now, bound;

    for (l = cur_slimits; l->reg != END; l++) {
        r = regs + l->reg;
        bound = l->min;
        now = *r;
        if (now <= bound)
            now = bound;
        /* the dead tests and the final continue are inferred; with them the compiler picks the registers the
           disc uses */
        if (0) {
            if (bound) {
            }
        }
        if (0) {
            if (l->reg == END) {
            }
        }
        if (now >= (bound = l->max))
            now = bound;
        *r = now;
        continue;
    }
}

void _country_CheckSregDefault__FUcPUc(unsigned char reg, unsigned char *value)
{
    Slimit *l;

    for (l = cur_slimits; l->reg != END; l++) {
        if (l->reg == reg) {
            *value = l->init;
            return;
        }
    }
}

void _country_CheckAllSregDefaults__FPUc(unsigned char *regs)
{
    Slimit *l;

    regs[35] = cur_cnt->s35;
    regs[57] = cur_cnt->s35;
    for (l = cur_slimits; l->reg != END; l++)
        regs[l->reg] = l->init;
}

void _country_InitDialtoneDetection__Fv(void)
{
    dialtoneSeen = 0;
    dialtoneState = 0;
    dialtoneCycles = 0;
}

void _country_InitCallProgress__Fv(void)
{
    progressSeen = 0;
    busyState = 0;
    ringbackState = 0;
    ringbackCycles = 0;
    congestedState = 0;
    congestedCycles = 0;
    unobtainableState = 0;
    unobtainableCycles = 0;
}

/* one step of a cadence match. tone: 0 when a tone of t ticks just ended, else a silence did. States 1 and 3
   follow the first and second tone (bits a and b); 2 expects the second tone next, 4 the first. */
#define FAIL(state, next, cycles, seen, a, b) \
    seen &= ~((a) | (b)); \
    cycles = 0; \
    state = next;
#define HEARD(state, next, seen, bit) \
    seen |= bit; \
    state = next;
#define CADENCE_STEP(tone, t, cad, state, cycles, seen, a, b, whole) \
    if (!tone) { \
        switch (state) { \
        case 0: \
            if (IN_SPAN(t, cad.on1)) { \
                HEARD(state, 1, seen, a) \
            } else if (IN_SPAN(t, cad.on2)) { \
                HEARD(state, 3, seen, b) \
            } \
            break; \
        case 2: \
            if (IN_SPAN(t, cad.on2)) { \
                HEARD(state, 3, seen, b) \
            } else { \
                FAIL(state, 0, cycles, seen, a, b) \
            } \
            break; \
        case 4: \
            if (IN_SPAN(t, cad.on1)) { \
                HEARD(state, 1, seen, a) \
            } else { \
                FAIL(state, 0, cycles, seen, a, b) \
            } \
            break; \
        default: \
            FAIL(state, 0, cycles, seen, a, b) \
        } \
    } else { \
        switch (state) { \
        case 1: \
            if (IN_SPAN(t, cad.off1)) { \
                if (whole) { \
                    cycles++; \
                    seen &= ~((a) | (b)); \
                } \
                state = 2; \
            } else { \
                FAIL(state, 4, cycles, seen, a, b) \
            } \
            break; \
        case 3: \
            if (IN_SPAN(t, cad.off2)) { \
                if (whole) { \
                    cycles++; \
                    seen &= ~((a) | (b)); \
                } \
                state = 4; \
            } else { \
                FAIL(state, 2, cycles, seen, a, b) \
            } \
        } \
    }

char _country_BusyTest__FUcUl(unsigned char tone, unsigned long t)
{
    if (cur_cnt->options & 0x0800) {
        CADENCE_STEP(tone, t, cur_cnt->busy, busyState, busy_cntr, progressSeen, 0x01, 0x02,
                     (progressSeen & 0x02) && (progressSeen & 0x01))
        if (busy_cntr == 3)
            return 1;
    }
    return 0;
}

char _country_RingbackTest__FUcUl(unsigned char tone, unsigned long t)
{
    if (cur_cnt->options & 0x1000) {
        /* with two equal silences, either one completes a ring */
        CADENCE_STEP(tone, t, cur_cnt->ringback, ringbackState, ringbackCycles, progressSeen, 0x10, 0x20,
                     ((progressSeen & 0x10) && (progressSeen & 0x20)) ||
                     (cur_cnt->ringback.off1.max == cur_cnt->ringback.off2.max &&
                      cur_cnt->ringback.off1.min == cur_cnt->ringback.off2.min))
        if (ringbackCycles >= 1) {
            ringbackCycles = 0;
            return 1;
        }
    }
    return 0;
}

char _country_CongestedTest__FUcUl(unsigned char tone, unsigned long t)
{
    if (cur_cnt->options & 0x2000) {
        CADENCE_STEP(tone, t, cur_cnt->congested, congestedState, congestedCycles, progressSeen, 0x04, 0x08,
                     (progressSeen & 0x04) && (progressSeen & 0x08))
        if (congestedCycles == 3)
            return 1;
    }
    return 0;
}

char _country_UnobtainableTest__FUcUl(unsigned char tone, unsigned long t)
{
    if (cur_cnt->options & 0x4000) {
        CADENCE_STEP(tone, t, cur_cnt->unobtainable, unobtainableState, unobtainableCycles, progressSeen,
                     0x40, 0x80, (progressSeen & 0x80) && (progressSeen & 0x40))
        if (unobtainableCycles == 3)
            return 1;
    }
    return 0;
}

char _country_DialtoneTest__FUcUl(unsigned char tone, unsigned long t)
{
    if (cur_cnt->dialtone.on1.max > 0) {
        CADENCE_STEP(tone, t, cur_cnt->dialtone, dialtoneState, dialtoneCycles, dialtoneSeen, 0x01, 0x02,
                     (dialtoneSeen & 0x01) && (dialtoneSeen & 0x02))
        if (dialtoneCycles == 1)
            return 1;
    }
    return 0;
}

/* pulses for a digit 0-9 where the exchange counts N, N+1 or 10-N; a result of 0 means ten pulses */
unsigned char _country_convert_pulse_format__FUc(unsigned char digit)
{
    switch (cur_cnt->pulseFormat) {
    case 0:
        break;
    case 1:
        return pulseNext[digit];
    case 2:
        return pulseMirror[digit];
    }
    return digit;
}
