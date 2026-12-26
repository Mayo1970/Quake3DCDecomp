/* modem.lib osif.obj: the system services the modem uses (interrupt hooks, a 10 ms clock, the date). */
typedef struct {
    unsigned short year;
    unsigned char month, day, hour, minute, second, dayofweek, ageofmoon;
} SYS_RTC_DATE;

struct Sys_Time {
    unsigned short year;
    unsigned char month, day, hour, minute, second;
};

void *syChainAddHandler(int event, void (*func)(void *), unsigned int prio, void *arg);
void syChainDeleteHandler(void *chain);
unsigned long syTmrGetCount(void);
unsigned long syTmrCountToMicro(unsigned long count);
int syRtcGetDate(SYS_RTC_DATE *date);

static unsigned long wraps = 0;
static void *timerChain = 0;
static void *pumpChain = 0;
static char timerHooked = 0;
static char pumpHooked = 0;
static char busy = 0;
static unsigned long lastCount = 0;
static unsigned long ticks = 0;

void _osifHookDataPumpIntr__FcPFPv_v(char on, void (*func)(void *))
{
    if (on) {
        pumpChain = syChainAddHandler(0xb40, func, 16, 0);
        pumpHooked = 1;
    } else if (pumpHooked) {
        syChainDeleteHandler(pumpChain);
        pumpHooked = 0;
    }
}

void _osifHookTimerIntr__FcPFPv_v(char on, void (*func)(void *))
{
    if (on) {
        timerChain = syChainAddHandler(0x900, func, 72, 0);
        timerHooked = 1;
    } else if (timerHooked) {
        syChainDeleteHandler(timerChain);
        timerHooked = 0;
    }
}

unsigned long _osifGet10msCount__Fv(void)
{
    unsigned long now, half, sum;

    if (!busy) {
        busy = 1;
        now = syTmrGetCount();
        if (lastCount > now)
            wraps++;
        lastCount = now;
        /* convert in two halves: syTmrCountToMicro overflows on large counts */
        half = now >> 1;
        now -= half;
        sum = syTmrCountToMicro(now) / 10000;
        now = syTmrCountToMicro(half);
        sum += now / 10000;
        sum = sum + wraps * 515396;
        busy = 0;
        ticks = sum;
    }
    return ticks;
}

void _osifGetSystemTime__FP8Sys_Time(struct Sys_Time *t)
{
    SYS_RTC_DATE d;

    if (syRtcGetDate(&d) == 0) {
        t->year = d.year;
        t->month = d.month;
        t->day = d.day;
        t->hour = d.hour;
        t->minute = d.minute;
        t->second = d.second;
    } else {
        t->year = 0;
        t->month = 0;
        t->day = 0;
        t->hour = 0;
        t->minute = 0;
        t->second = 0;
    }
}
