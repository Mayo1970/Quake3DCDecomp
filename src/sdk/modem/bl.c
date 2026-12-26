/* modem.lib bl.obj: the blacklist that delays or bars calls after failures, counted for each
 * number or for all calls together. */
typedef struct {
    unsigned char name[32];
    unsigned short id;
    unsigned char other[110];
    unsigned short blOptions, blDelayAfter, blDelaySecs, blBarAfter, blBarMins, blExpireMins;
    unsigned short blCountEvents, blResetClock, blClearNumber, blClearAll;
} country_st;

/* a time on the blacklist clock, which counts up from its last reset, or a duration */
typedef struct {
    char day, hour, min, sec;
} BlTime;

/* number ends with ':'; a 40 digit number has no room for it, so findNumber never matches it */
typedef struct {
    char state;
    char number[40];
    unsigned char failures;
    BlTime last, first;
} BlEntry;

typedef struct {
    BlTime last;
    char failures;
} BlCalls;

extern country_st *cur_cnt;
extern unsigned char at_com_result;
extern unsigned char S3_THEN;
extern unsigned long BL_clock_parse_tmr;

void _message_byte_to_dte__FUc(unsigned char c);
void _send_message__FPc(char *text);
void _send_cr_lf__Fv(void);
void _convert_value_to_ascii__FUlUcT2Pc(unsigned long value, unsigned char base, unsigned char width, char *out);
char _timer_expired__FUl(unsigned long when);

#define ENTRIES 40
#define DIGITS 40
#define FREE '*'
#define DELAYED 'D'
#define BARRED 'B'

#define OPT (cur_cnt->blOptions)
#define DELAY_MODE (OPT & 3)
#define BAR_MODE ((OPT & 0x0c) >> 2)
#define STAMP_ON_FAILURE 0x10
#define ENTRY_STAMP_ON_FAILURE 0x20
#define KEEP_AT_LIMIT 0x40
#define SILENT 0x80
#define EXPIRE_FROM_FIRST 0x100
#define DELAY_FROM_FIRST 0x200

static BlEntry list[ENTRIES];
static BlTime now;
static BlTime elapsed;
static BlTime wait;
static BlTime waited;
static BlCalls calls;
static unsigned char current;
static char days, hours, minutes, seconds;
static char shown;
static unsigned char dialed[DIGITS + 1];

static void resetClock(void);
static void tickClock(void);
static void subTime(volatile BlTime a, volatile BlTime b);
static void clearAll(void);
static void clearCurrent(void);
static void dropUnused(void);
static char findNumber(unsigned char *num, unsigned char *at);
static void addNumber(unsigned char *num, unsigned char *at);
static char isBarred(unsigned char *num);
static char isDelayed(unsigned char *num);
static char callsExpired(void);
static char entryExpired(unsigned char at);
static void countFailure(void);
static void showList(void);
static char isDialChar(unsigned char c);

#define PUT(v, w) { _convert_value_to_ascii__FUlUcT2Pc((v), 10, (w), text); _send_message__FPc(text); }
/* the inline copy constructor of the C++ source */
#pragma inline(ctTime)
static BlTime *ctTime(BlTime *to, BlTime *from)
{
    to->day = from->day;
    to->hour = from->hour;
    to->min = from->min;
    to->sec = from->sec;
    return to;
}
/* inferred: SHC loads subTime's stack arguments as the disc does only if subTime makes an inline call */
#pragma inline(setDay)
static void setDay(int day)
{
    elapsed.day = day;
}
/* elapsed = now - t */
#define SINCE(t) { BlTime to; BlTime from; subTime(*ctTime(&to, &now), *ctTime(&from, &(t))); }
/* the day count comes from wait and not from elapsed, an SDK error that isDelayed repeats */
#define ELAPSED_MINS (elapsed.hour * 60 + elapsed.min + wait.day * 1440)

void _BL_analyser__Fv(void)
{
    while (_timer_expired__FUl(BL_clock_parse_tmr)) {
        tickClock();
        BL_clock_parse_tmr += 100;
    }
}

void _BL_Dial_Delay__Fv(void)
{
    char text[8];

    if (!(OPT & SILENT)) {
        _send_cr_lf__Fv();
        _send_message__FPc("DELAYED ");
        PUT(wait.hour, 2);
        _send_message__FPc(":");
        PUT(wait.min, 2);
        _send_message__FPc(":");
        PUT(wait.sec, 2);
        _send_cr_lf__Fv();
    }
}

void _BL_Reset__Fv(void)
{
    resetClock();
    clearAll();
}

unsigned char _BL_Checking__FPUc(unsigned char *num)
{
    unsigned char i, n;

    i = 0;
    n = 0;
    while (S3_THEN != num[i] && n < DIGITS) {
        if (isDialChar(num[i]))
            dialed[n++] = num[i];
        i++;
    }
    dialed[n] = 0;
    if (isBarred(dialed))
        return 3;
    if (isDelayed(dialed))
        return 2;
    if (!(OPT & STAMP_ON_FAILURE))
        ctTime(&calls.last, &now);
    if ((DELAY_MODE == 2 || BAR_MODE == 2) && !(OPT & ENTRY_STAMP_ON_FAILURE))
        ctTime(&list[current].last, &now);
    return 1;
}

void _BL_Condition__FUc(unsigned char event)
{
    if (cur_cnt->blCountEvents & event)
        countFailure();
    if (cur_cnt->blResetClock & event)
        resetClock();
    if (cur_cnt->blClearNumber & event)
        clearCurrent();
    if (event & cur_cnt->blClearAll)
        clearAll();
    if (!event)
        dropUnused();
}

void _BL_show_struct__FUc(unsigned char what)
{
    char text[8];

    if (what == 0) {
        showList();
    } else if (what == 1) {
        _send_cr_lf__Fv();
        PUT(days, 3);
        _send_message__FPc("  ");
        PUT(hours, 2);
        _send_message__FPc(":");
        PUT(minutes, 2);
        _send_message__FPc(":");
        PUT(seconds, 2);
        _send_cr_lf__Fv();
    } else if (what == 'K') {
        clearAll();
    } else {
        at_com_result = 2;
    }
}

unsigned short _BL_GetBlackListBuffer__FPPUc(unsigned char **buf)
{
    *buf = (unsigned char *)list;
    return sizeof(list);
}

void _BL_GetClock__FPPUc(unsigned char **buf)
{
    *buf = (unsigned char *)&now;
}

static void resetClock(void)
{
    now.sec = 0;
    now.min = 0;
    now.hour = 0;
    now.day = 0;
}

static void tickClock(void)
{
    now.sec++;
    if (now.sec >= 60) {
        now.sec = 0;
        now.min++;
        if (now.min >= 60) {
            now.min = 0;
            now.hour++;
            if (now.hour >= 24) {
                now.hour = 0;
                now.day++;
            }
        }
    }
    seconds = now.sec;
    minutes = now.min;
    hours = now.hour;
    days = now.day;
}

static void subTime(volatile BlTime a, volatile BlTime b)
{
    if ((elapsed.sec = a.sec - b.sec) < 0) {
        elapsed.sec += 60;
        elapsed.min = -1;
    } else {
        elapsed.min = 0;
    }
    if ((elapsed.min = elapsed.min + a.min - b.min) < 0) {
        elapsed.min += 60;
        elapsed.hour = -1;
    } else {
        elapsed.hour = 0;
    }
    if ((elapsed.hour = elapsed.hour + a.hour - b.hour) < 0) {
        elapsed.hour += 24;
        setDay(-1);
    } else {
        setDay(0);
    }
    elapsed.day = elapsed.day + a.day - b.day;
}

static void clearAll(void)
{
    signed char i, j;

    calls.last.day = calls.last.hour = calls.last.min = calls.last.sec = calls.failures = 0;
    current = 0;
    for (i = 0; i < ENTRIES; i++) {
        list[i].state = FREE;
        j = 0;
        do {
            list[i].number[j] = ' ';
        } while (++j < DIGITS);
        list[i].failures = 0;
        list[i].last.day = 0;
        list[i].last.hour = 0;
        list[i].last.min = 0;
        list[i].last.sec = 0;
        list[i].first.day = 0;
        list[i].first.hour = 0;
        list[i].first.min = 0;
        list[i].first.sec = 0;
    }
}

static void clearCurrent(void)
{
    signed char j;

    calls.failures = 0;
    list[current].state = FREE;
    for (j = 0; j < DIGITS; j++)
        list[current].number[j] = ' ';
    list[current].failures = 0;
    list[current].last.day = 0;
    list[current].last.hour = 0;
    list[current].last.min = 0;
    list[current].last.sec = 0;
    list[current].first.day = 0;
    list[current].first.hour = 0;
    list[current].first.min = 0;
    list[current].first.sec = 0;
}

static void dropUnused(void)
{
    signed char j;

    if (!list[current].failures) {
        list[current].state = FREE;
        for (j = 0; j < DIGITS; j++)
            list[current].number[j] = ' ';
        list[current].failures = 0;
        list[current].last.day = 0;
        list[current].last.hour = 0;
        list[current].last.min = 0;
        list[current].last.sec = 0;
        list[current].first.day = 0;
        list[current].first.hour = 0;
        list[current].first.min = 0;
        list[current].first.sec = 0;
    }
}

static char findNumber(unsigned char *num, unsigned char *at)
{
    unsigned char k, have, want, i;

    for (k = 0; k < ENTRIES; k++) {
        if (list[k].state == BARRED || list[k].state == DELAYED) {
            have = 0;
            want = 0;
            while (list[k].number[have] != ':' && have < DIGITS)
                have++;
            while (isDialChar(num[want]) && want < DIGITS)
                want++;
            if (have == want && have < DIGITS) {
                for (i = 0; list[k].number[i] != ':' && list[k].number[i] == num[i]; i++)
                    ;
                if (list[k].number[i] == ':') {
                    *at = k;
                    return 1;
                }
            }
        }
    }
    return 0;
}

static void addNumber(unsigned char *num, unsigned char *at)
{
    unsigned char k, i;

    for (k = 0; k < ENTRIES; k++) {
        if (list[k].state != BARRED && list[k].state != DELAYED) {
            list[k].state = DELAYED;
            for (i = 0; isDialChar(num[i]) && i < DIGITS; i++)
                list[k].number[i] = num[i];
            list[k].number[i] = ':';
            list[k].failures = 0;
            ctTime(&list[k].last, &now);
            ctTime(&list[k].first, &now);
            *at = k;
            break;
        }
    }
}

static char isBarred(unsigned char *num)
{
    unsigned long mins;

    switch (BAR_MODE) {
    case 0:
        return 0;
    case 1:
        if (callsExpired()) {
            calls.failures = 0;
            clearAll();
        }
        if (calls.failures >= cur_cnt->blBarAfter)
            return 1;
        return 0;
    case 2:
        if (findNumber(num, &current)) {
            if (entryExpired(current)) {
                list[current].failures = 0;
                ctTime(&list[current].first, &now);
                list[current].state = DELAYED;
            }
            if (list[current].state == BARRED) {
                return 1;
            } else if (list[current].failures >= cur_cnt->blBarAfter) {
                list[current].state = BARRED;
                return 1;
            } else {
                SINCE(list[current].first);
                mins = ELAPSED_MINS;
                if (mins >= cur_cnt->blBarMins && cur_cnt->blBarMins > 0) {
                    list[current].state = BARRED;
                    return 1;
                }
            }
        } else {
            addNumber(num, &current);
        }
        break;
    }
    return 0;
}

static char isDelayed(unsigned char *num)
{
    char hold = 0;
    unsigned long secs;

    switch (DELAY_MODE) {
    case 0:
        break;
    case 1:
        if (callsExpired())
            calls.failures = 0;
        if (calls.failures >= cur_cnt->blDelayAfter) {
            SINCE(calls.last);
            secs = elapsed.min * 60 + elapsed.sec + elapsed.hour * 3600 + elapsed.day * 86400;
            if (secs < cur_cnt->blDelaySecs)
                hold = 1;
        }
        break;
    case 2:
        if (findNumber(num, &current)) {
            if (entryExpired(current)) {
                list[current].failures = 0;
                ctTime(&list[current].first, &now);
            } else if (list[current].failures >= cur_cnt->blDelayAfter) {
                if (OPT & DELAY_FROM_FIRST) {
                    SINCE(list[current].first);
                } else {
                    SINCE(list[current].last);
                }
                secs = elapsed.min * 60 + elapsed.sec + elapsed.hour * 3600 + wait.day * 86400;
                if (secs < cur_cnt->blDelaySecs)
                    hold = 1;
            }
        } else {
            addNumber(num, &current);
        }
        break;
    }
    if (hold == 1) {
        wait.day = 0;
        wait.hour = 0;
        wait.min = cur_cnt->blDelaySecs / 60;
        wait.sec = cur_cnt->blDelaySecs - wait.min * 60;
        ctTime(&waited, &elapsed);
        {
            BlTime to;
            BlTime from;

            subTime(*ctTime(&to, &wait), *ctTime(&from, &waited));
        }
        ctTime(&wait, &elapsed);
    }
    return hold;
}

static char callsExpired(void)
{
    unsigned long mins;

    SINCE(calls.last);
    mins = ELAPSED_MINS;
    if ((OPT & KEEP_AT_LIMIT) && calls.failures >= cur_cnt->blBarAfter)
        return 0;
    if (mins >= cur_cnt->blExpireMins && cur_cnt->blExpireMins)
        return 1;
    return 0;
}

static char entryExpired(unsigned char at)
{
    unsigned long mins;

    if (list[at].state == BARRED || list[at].state == DELAYED) {
        if (OPT & EXPIRE_FROM_FIRST) {
            SINCE(list[current].first);
        } else {
            SINCE(list[current].last);
        }
        mins = ELAPSED_MINS;
        if (mins >= cur_cnt->blExpireMins && cur_cnt->blExpireMins && !(OPT & KEEP_AT_LIMIT))
            return 1;
        return 0;
    }
    SINCE(list[at].first);
    mins = ELAPSED_MINS;
    if (mins >= cur_cnt->blExpireMins && cur_cnt->blExpireMins)
        return 1;
    return 0;
}

static void countFailure(void)
{
    calls.failures++;
    if (OPT & STAMP_ON_FAILURE)
        ctTime(&calls.last, &now);
    if (DELAY_MODE == 2 || BAR_MODE == 2) {
        list[current].failures++;
        if (OPT & ENTRY_STAMP_ON_FAILURE)
            ctTime(&list[current].last, &now);
    }
}

static void showList(void)
{
    signed char i, j;
    char text[12];

    for (i = 0; i < ENTRIES / 2; i++) {
        shown = i;
        _send_cr_lf__Fv();
        PUT(shown, 2);
        _send_message__FPc("  ");
        shown = list[i].state;
        _message_byte_to_dte__FUc(shown);
        _send_message__FPc(" ");
        j = 0;
        do {
            shown = list[i].number[j];
            _message_byte_to_dte__FUc(shown);
        } while (++j < DIGITS);
        _send_message__FPc(" ");
        shown = list[i].failures;
        PUT(shown, 2);
        _send_message__FPc(" ");
        shown = list[i].last.hour;
        PUT(shown, 2);
        _send_message__FPc(":");
        shown = list[i].last.min;
        PUT(shown, 2);
        _send_message__FPc(":");
        shown = list[i].last.sec;
        PUT(shown, 2);
        _send_message__FPc("  ");
        shown = list[i].first.hour;
        PUT(shown, 2);
        _send_message__FPc(":");
        shown = list[i].first.min;
        PUT(shown, 2);
        _send_message__FPc(":");
        shown = list[i].first.sec;
        PUT(shown, 2);
        _send_message__FPc("  ");
        PUT(calls.failures, 2);
    }
}

static char isDialChar(unsigned char c)
{
    if ((c >= '0' && c <= '9') || c == 'A' || c == 'B' || c == 'C' || c == 'D' || c == '#' || c == '*')
        return 1;
    return 0;
}
