/* modem.lib countrydb.obj: reads one country's settings and S-register limits from the database. */
typedef struct {
    unsigned char reg, init, min, max;
} Slimit;

typedef struct {
    unsigned short max, min;
} span_t;

typedef struct {
    span_t on1, off1, on2, off2;
} cadence_t;

typedef struct {
    unsigned char name[32];
    unsigned short id;
    unsigned char toneLevel, toneTable, toneOn, toneOff;
    unsigned short pulseBreak, fastPulseBreak, pulsePause, fastPulsePause;
    unsigned char pulseFormat;
    cadence_t busy, ringback, unobtainable, congested, dialtone;
    unsigned long firstDialtone, nextDialtone;
    unsigned char pumpOpt1, pumpOpt2, s35;
    unsigned short ringOff, ringOn;
    unsigned short blOptions, blDelayAfter, blDelaySecs, blBarAfter, blBarMins, blExpireMins;
    unsigned short blCountEvents, blReservedEvents, blClearNumber, blClearAll;
    unsigned short redialDelay, answerToneTime, blindDialDelay, muteDelay, unmuteDelay;
    unsigned short hookFlashTime, options, resetFlags, handshakeTones;
} country_st;

void _copyUINT8__FPUcT1Ul(unsigned char *d, unsigned char *s, unsigned long n);
void _LeToBeCopyUINT16__FPUcT1(unsigned char *d, unsigned char *s);
void _LeToBeCopyUINT32__FPUcT1(unsigned char *d, unsigned char *s);
unsigned char *_getCountryCodeFromArrayAndConvert__FP10country_stPUc(country_st *c, unsigned char *p);

/* the database: 4 skipped bytes, the country count, a default code, the record size, then per country a code
   byte, the record, the limits' length in bytes and the 4-byte limits, 2 trailing bytes */
void _CountryDbGetData__FUcPUcP10country_stP6Slimit(unsigned char code, unsigned char *db,
                                                    country_st *c, Slimit *lim)
{
    /* the SDK keeps the four volatile variables in memory */
    volatile unsigned char count = 0;
    volatile unsigned char recSize = 0;
    unsigned long n = 0;
    volatile unsigned char defCode = 0xff;
    volatile unsigned char limSize = 0;
    unsigned short i;
    unsigned char nlim;
    unsigned char *p = db;
    Slimit *l;

    if (p) {
        p += 4;
        count = *p++;
        defCode = *p++;
        recSize = *p++;
        while (n < count && *p != code) {
            for (i = 0; i < recSize + 1; i++)
                p++;
            limSize = *p;
            p++;
            p += limSize;
            p += 2;
            n++;
        }
        /* an unknown code is not caught: the limits are read from past the last country, and
           so is the record if the byte there equals code */
        if (*p == code) {
            p++;
            _getCountryCodeFromArrayAndConvert__FP10country_stPUc(c, p);
        }
        for (i = 0; i < recSize; i++)
            p++;
        limSize = *p;
        p++;
        nlim = limSize;
        nlim = nlim / 4;
        l = lim;
        for (i = 0; i < nlim; i++) {
            l->reg = *p;
            p++;
            l->init = *p++;
            l->min = *p++;
            l->max = *p++;
            l++;
        }
    }
}

void _copyUINT8__FPUcT1Ul(unsigned char *d, unsigned char *s, unsigned long n)
{
    unsigned long i;

    for (i = 0; i < n; i++)
        *d++ = *s++;
}

void _LeToBeCopyUINT16__FPUcT1(unsigned char *d, unsigned char *s)
{
    s++;
    *d++ = *s--;
    *d = *s;
}

void _LeToBeCopyUINT32__FPUcT1(unsigned char *d, unsigned char *s)
{
    unsigned long i;

    s += 3;
    for (i = 0; i < 4; i++)
        *d++ = *s--;
}

#define GET8(f) (_copyUINT8__FPUcT1Ul(&(f), p, 1), p += 1)
#define GET16(f) (_LeToBeCopyUINT16__FPUcT1((unsigned char *)&(f), p), p += 2)
#define GET32(f) (_LeToBeCopyUINT32__FPUcT1((unsigned char *)&(f), p), p += 4)
#define GETSPAN(s) (GET16((s).max), GET16((s).min))
#define GETCAD(k) (GETSPAN((k).on1), GETSPAN((k).off1), GETSPAN((k).on2), GETSPAN((k).off2))

unsigned char *_getCountryCodeFromArrayAndConvert__FP10country_stPUc(country_st *c, unsigned char *p)
{
    _copyUINT8__FPUcT1Ul(c->name, p, sizeof(c->name));
    p += sizeof(c->name);
    GET16(c->id);
    GET8(c->toneLevel);
    GET8(c->toneTable);
    GET8(c->toneOn);
    GET8(c->toneOff);
    GET16(c->pulseBreak);
    GET16(c->fastPulseBreak);
    GET16(c->pulsePause);
    GET16(c->fastPulsePause);
    GET8(c->pulseFormat);
    GETCAD(c->busy);
    GETCAD(c->ringback);
    GETCAD(c->unobtainable);
    GETCAD(c->congested);
    GETCAD(c->dialtone);
    GET32(c->firstDialtone);
    GET32(c->nextDialtone);
    GET8(c->pumpOpt1);
    GET8(c->pumpOpt2);
    GET8(c->s35);
    GET16(c->ringOff);
    GET16(c->ringOn);
    GET16(c->blOptions);
    GET16(c->blDelayAfter);
    GET16(c->blDelaySecs);
    GET16(c->blBarAfter);
    GET16(c->blBarMins);
    GET16(c->blExpireMins);
    GET16(c->blCountEvents);
    GET16(c->blReservedEvents);
    GET16(c->blClearNumber);
    GET16(c->blClearAll);
    GET16(c->redialDelay);
    GET16(c->answerToneTime);
    GET16(c->blindDialDelay);
    GET16(c->muteDelay);
    GET16(c->unmuteDelay);
    GET16(c->hookFlashTime);
    GET16(c->options);
    GET16(c->resetFlags);
    GET16(c->handshakeTones);
    return p;
}
