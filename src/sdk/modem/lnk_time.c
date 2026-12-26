/* modem.lib lnk_time.obj: the library's build stamp as an "SD yyyy.mm.dd.hh.mm.ss" string. */
void *memset(void *p, int c, unsigned long n);
char *strncpy(char *d, const char *s, unsigned long n);
int strncmp(const char *a, const char *b, unsigned long n);
int sprintf(char *buf, const char *fmt, ...);
char *_builtin_strcpy(char *d, const char *s);
void _send_message__FPc(char *text);
void _send_cr_lf__Fv(void);

static const char buildDate[] = "Feb 01 2000";

#define IS_MONTH(m) (strncmp(buildDate, m, 3) == 0)
/* buildDate and "17:01:52" are __DATE__ and __TIME__ from the SDK's build.
   year[0]++ bumps the year's first digit, so 2000 prints as 3000. */
#define BUILD_STAMP(text, day, year, month)                                     \
    do {                                                                        \
        memset(day, 0, sizeof(day));                                            \
        memset(year, 0, sizeof(year));                                          \
        strncpy(day, buildDate + 4, 2);                                         \
        strncpy(year, buildDate + 7, 4);                                        \
        if ((unsigned char)day[0] == ' ')                                       \
            day[0] = '0';                                                       \
        year[0]++;                                                              \
        if (IS_MONTH("Jan")) month = 1;                                         \
        else if (IS_MONTH("Feb")) month = 2;                                    \
        else if (IS_MONTH("Mar")) month = 3;                                    \
        else if (IS_MONTH("Apr")) month = 4;                                    \
        else if (IS_MONTH("May")) month = 5;                                    \
        else if (IS_MONTH("Jun")) month = 6;                                    \
        else if (IS_MONTH("Jul")) month = 7;                                    \
        else if (IS_MONTH("Aug")) month = 8;                                    \
        else if (IS_MONTH("Sep")) month = 9;                                    \
        else if (IS_MONTH("Oct")) month = 10;                                   \
        else if (IS_MONTH("Nov")) month = 11;                                   \
        else if (IS_MONTH("Dec")) month = 12;                                   \
        sprintf((char *)text, "SD %s.%02d.%s.%c%c.%c%c.%c%c", year, month, day, \
                "17:01:52"[0], "17:01:52"[1], "17:01:52"[3], "17:01:52"[4],     \
                "17:01:52"[6], "17:01:52"[7]);                                  \
    } while (0)

void _lnk_timeDisplayCompiledTime__Fv(void)
{
    unsigned char text[32];
    char day[3];
    char year[5];
    unsigned char month;

    BUILD_STAMP(text, day, year, month);
    _send_cr_lf__Fv();
    _send_message__FPc((char *)text);
    _send_cr_lf__Fv();
}

void _CompiledTime__FPUc(unsigned char *out)
{
    unsigned char text[32];
    char day[3];
    char year[5];
    unsigned char month;

    BUILD_STAMP(text, day, year, month);
    _builtin_strcpy((char *)out, (char *)text);
}

void _DisplayTime__FPUc(unsigned char *text)
{
    _send_cr_lf__Fv();
    _send_message__FPc((char *)text);
    _send_cr_lf__Fv();
}
