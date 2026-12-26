/* Shinobi syRtc: AICA real-time clock (seconds since 1950) and date conversion. */
typedef unsigned char Uint8;
typedef short Sint16;
typedef unsigned short Uint16;
typedef long Sint32;
typedef unsigned long Uint32;
typedef enum { W8 = 1, W16 = 2, W32 = 4 } Width;
typedef enum { FIX, ADD, SUB } AdrMode;

#define NULL ((void *)0)
#define RTC_HI ((void *)0xa0710000)
#define RTC_LO ((void *)0xa0710004)
#define RTC_WE ((void *)0xa0710008)
#define DIRECT 1
#define FULL_READ 2
#define LOG 8
#define BASE_YEAR 1950
/* the library's reference new moon (1999-04-15 05:34:09, as a count) and the synodic month, in seconds */
#define NEW_MOON 0x5cb417d1
#define LUNATION 0x26ee7f

typedef struct {
    Uint16 year;
    Uint8 month;
    Uint8 day;
    Uint8 hour;
    Uint8 minute;
    Uint8 second;
    Uint8 dayofweek;
    Uint8 ageofmoon;
} SYS_RTC_DATE;

const char *const sygRtcBuild = "\nsyRtc Ver 1.02 Build:Sep 29 2000 10:24:10\n";

Sint32 syG2Read(void *g2, void *buf, Width w, Sint32 n, AdrMode src, AdrMode dst);
Sint32 syG2Write(void *buf, void *g2, Width w, Sint32 n, AdrMode src, AdrMode dst);
Uint32 syChainAddHandler(Sint16 ev, void (*fn)(void *), Uint32 prio, void *arg);
void syChainDeleteHandler(Uint32 id);
void syRtcExecServer(void);
void syRtcDateToCount(const SYS_RTC_DATE *d, Uint32 *count);
void syRtcCountToDate(Uint32 count, SYS_RTC_DATE *d);
void syRtcDbgSetLogAddr(Uint32 begin, Uint32 limit);
void syRtcDbgWriteLog(Uint32 v);
Uint32 syRtcGetAndCheckCount(Uint32 last);
Uint32 syRtcGetCountForce(void);
Sint32 syRtcAicaGetCount(Uint32 *count);
Sint32 syRtcAicaSetWriteFlag(void);
Sint32 syRtcAicaSetDateLo(Uint32 v);
Sint32 syRtcAicaSetDateHi(Uint32 v);
Uint8 syRtcMakeDayOfWeek(Uint16 y, Uint8 m, Uint8 d);
Uint8 syRtcMakeAgeOfMoon(SYS_RTC_DATE *d);

/* the vblank chain updates the count and reads the status, hence volatile */
volatile Uint32 sygRtcCount;
volatile Sint32 sygRtcStat;
Uint32 sygRtcChain;
Sint32 sygRtcChangeStatFlag;
Uint32 sygRtcDbgLogAddr;
Uint32 sygRtcDbgLogMax;

Sint32 syRtcInit(void)
{
    sygRtcCount = syRtcGetCountForce();
    sygRtcStat = 0;
    syRtcExecServer();
    sygRtcChain = syChainAddHandler(0x900, (void (*)(void *))syRtcExecServer, 92, NULL);
    return 0;
}

void syRtcFinish(void)
{
    sygRtcCount = 0;
    syChainDeleteHandler(sygRtcChain);
}

/* Q3's build adds the block after the reads: unless the byte at 0x8c004020 is 'K', it clears the bytes at
   0xffe80004 and 0xffe00004; the first address assumes a stack at 0x8xxxxxxx */
void syRtcExecServer(void)
{
    volatile Uint32 a;

    if (!(sygRtcStat & DIRECT))
        sygRtcCount = syRtcGetAndCheckCount(sygRtcCount);
    if (sygRtcStat & FULL_READ)
        sygRtcCount = syRtcGetCountForce();
    a = 0xffe0;
    if (*(volatile char *)0x8c004020 != 'K') {
        a = (((Uint32)&a & 0xf0000000) >> 12) | (a << 16) | 4;
        *(volatile char *)a = 0;
        a &= 0xfff0ffff;
        *(volatile char *)a = 0;
    }
}

Sint32 syRtcGetDate(SYS_RTC_DATE *d)
{
    Uint32 n;

    if ((sygRtcStat & DIRECT) == DIRECT) {
        n = syRtcGetCountForce();
        syRtcCountToDate(n, d);
        sygRtcCount = n;
    } else {
        syRtcCountToDate(sygRtcCount, d);
    }
    d->dayofweek = syRtcMakeDayOfWeek(d->year, d->month, d->day);
    d->ageofmoon = syRtcMakeAgeOfMoon(d);
    return sygRtcStat;
}

Sint32 syRtcSetDate(const SYS_RTC_DATE *d)
{
    Uint32 n;
    Sint32 rc;
    Uint32 back;

    syRtcDateToCount(d, &n);
    rc = syRtcAicaSetWriteFlag();
    if (rc == 0) {
        rc = syRtcAicaSetDateLo(n & 0xffff);
        if (rc == 0) {
            rc = syRtcAicaSetDateHi((n >> 16) & 0xffff);
            if (rc == 0) {
                /* the clock may tick once before the read-back */
                back = syRtcGetCountForce();
                if (back == n || back == n + 1) {
                    sygRtcCount = back;
                    rc = 0;
                } else {
                    rc = -1;
                }
            }
        }
    }
    return rc;
}

void syRtcSetServerMode(Sint32 mode)
{
    sygRtcStat = mode;
}

Sint32 syRtcGetStat(void)
{
    return sygRtcStat;
}

Sint32 syRtcCompareDate(const SYS_RTC_DATE *a, const SYS_RTC_DATE *b)
{
    Uint32 na;
    Uint32 nb;
    Sint32 r;

    syRtcDateToCount(a, &na);
    syRtcDateToCount(b, &nb);
    if (na == nb)
        r = 0;
    else if (na > nb)
        r = 1;
    else
        r = -1;
    return r;
}

/* every fourth year is a leap year; y + 2 counts years from 1948, a leap year */
void syRtcDateToCount(const SYS_RTC_DATE *d, Uint32 *count)
{
    Uint32 y;
    Uint32 days;
    Uint32 ydays[12] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};

    y = d->year - BASE_YEAR;
    days = (y * 365) + ((y + 2) / 4);
    if ((y + 2) % 4 == 0 && d->month <= 2)
        days--;
    days += ydays[d->month - 1];
    days += d->day - 1;
    *count = ((((((days * 24) + d->hour) * 60) + d->minute) * 60) + d->second);
}

void syRtcCountToDate(Uint32 count, SYS_RTC_DATE *d)
{
    Uint32 t;
    Uint32 y;
    Uint32 days;
    Uint32 m;
    Uint32 ydays[12] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};

    d->second = count % 60;
    count /= 60;
    t = count;
    d->minute = t % 60;
    t /= 60;
    d->hour = t % 24;
    t /= 24;
    y = t / 365;
    days = t % 365;
    t = (y + 1) / 4;
    if (t <= days) {
        days -= t;
        d->year = y + BASE_YEAR;
    } else {
        d->year = y + (BASE_YEAR - 1);
        days += 365 - t;
        if (d->year % 4 == 0)
            days++;
    }
    m = 1;
    if (d->year % 4 == 0) {
        if (days >= ydays[1]) {
            for (m = 2; m < 12; m++) {
                if (days < ydays[m] + 1)
                    break;
            }
        }
    } else {
        for (m = 1; m < 12; m++) {
            if (days < ydays[m])
                break;
        }
    }
    d->month = m;
    d->day = days - ydays[m - 1] + 1;
    if (d->year % 4 == 0 && d->month > 2)
        d->day--;
    d->dayofweek = syRtcMakeDayOfWeek(d->year, d->month, d->day);
    d->ageofmoon = syRtcMakeAgeOfMoon(d);
}

/* two reads must agree, else the previous count stands */
Uint32 syRtcGetAndCheckCount(Uint32 last)
{
    Uint32 r[2];
    Uint32 n;
    Sint32 k;
    Sint32 diff;

    n = last;
    for (k = 0; k < 2; k++) {
        if (syRtcAicaGetCount(&r[k]) != 0)
            r[k] = last;
    }
    diff = 0;
    for (k = 0; k < 1; k++) {
        if (r[k] != r[k + 1]) {
            diff = 1;
            break;
        }
    }
    if (diff == 0)
        n = r[0];
    return n;
}

/* first = next runs only when the two are equal, so if the clock ticks before three
 * reads in a row match first, this spins forever (as on the disc) */
Uint32 syRtcGetCountForce(void)
{
    Sint32 k;
    Sint32 rc;
    Sint32 ok;
    Uint32 first;
    Uint32 next;

    ok = 0;
    do {
        rc = syRtcAicaGetCount(&first);
        if (rc == 0)
            ok = 1;
    } while (ok == 0);
    if (ok == 0)
        return -1;
    ok = 0;
    do {
        for (k = 0; k < 3; k++) {
            if (syRtcAicaGetCount(&next) != 0)
                break;
            else if (first != next)
                break;
            first = next;
        }
        if (k == 3)
            ok = 1;
    } while (ok == 0);
    return next;
}

Sint32 syRtcAicaGetCount(Uint32 *count)
{
    Uint32 w[2];

    if (syG2Read(RTC_HI, w, W32, 2, ADD, ADD) != 0)
        return -1;
    *count = ((w[0] << 16) & 0xffff0000) | (w[1] & 0xffff);
    syRtcDbgWriteLog(w[0]);
    syRtcDbgWriteLog(w[1]);
    return 0;
}

/* the high 16 bits written are uninitialized: only v.lo is assigned */
Sint32 syRtcAicaSetWriteFlag(void)
{
    union {
        Uint16 lo;
        Uint32 all;
    } v;

    v.lo = 1;
    syG2Write(&v, RTC_WE, W32, 1, FIX, FIX);
    return 0;
}

Sint32 syRtcAicaSetDateLo(Uint32 v)
{
    syG2Write(&v, RTC_LO, W32, 1, FIX, FIX);
    return 0;
}

Sint32 syRtcAicaSetDateHi(Uint32 v)
{
    syG2Write(&v, RTC_HI, W32, 1, FIX, FIX);
    return 0;
}

/* Zeller's weekday, 0 = Sunday; the fixed -15 century term holds from
 * March 1900 through February 2100 */
Uint8 syRtcMakeDayOfWeek(Uint16 y, Uint8 m, Uint8 d)
{
    if (m <= 2) {
        y--;
        m += 12;
    }
    return ((y / 4) + (((m * 13) + 8) / 5) + y + d - 15) % 7;
}

Uint8 syRtcMakeAgeOfMoon(SYS_RTC_DATE *d)
{
    Uint32 n;
    Uint32 ph;

    syRtcDateToCount(d, &n);
    if (n >= NEW_MOON) {
        ph = n - NEW_MOON;
        ph %= LUNATION;
    } else {
        ph = NEW_MOON - n;
        ph %= LUNATION;
        ph = LUNATION - ph;
    }
    return ph / 86400;
}

void syRtcDbgSetLogAddr(Uint32 begin, Uint32 limit)
{
    if (sygRtcStat & LOG) {
        sygRtcDbgLogAddr = begin;
        sygRtcDbgLogMax = limit;
    }
}

void syRtcDbgWriteLog(Uint32 v)
{
    if (sygRtcStat & LOG) {
        if (sygRtcDbgLogAddr < sygRtcDbgLogMax) {
            *(Uint32 *)sygRtcDbgLogAddr = v;
            sygRtcDbgLogAddr += 4;
        }
    }
}
