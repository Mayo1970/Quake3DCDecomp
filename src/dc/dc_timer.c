/* DC millisecond and microsecond clocks on SH-4 TMU channel 1 (peripheral clock/1024, 20.48 us per tick). */
#define TSTR  (*(volatile unsigned char *)0xffd80004)
#define TCOR1 (*(volatile unsigned int *)0xffd80020)
#define TCNT1 (*(volatile unsigned int *)0xffd80024)
#define TCR1  (*(volatile unsigned short *)0xffd80028)

void syTmrGenStart(void);

extern unsigned int g_8c304be8;
extern unsigned int g_8c304bec;

int fn_8c057fb0(void)
{
    unsigned int now;
    float scale;
    int ms;

    now = 0xffffffff - TCNT1;
    scale = 0.02048f;
    ms = (now < g_8c304bec ? (float)(now - g_8c304bec - 1) : (float)(now - g_8c304bec)) * scale;
    if (ms) {
        g_8c304be8 += ms;
        g_8c304bec = now;
    }
    return g_8c304be8;
}

int fn_8c058008(void)
{
    return (float)(0xffffffff - TCNT1) * 20.48f;
}

void fn_8c05802c(void)
{
    unsigned char tstr;

    syTmrGenStart();
    tstr = TSTR;
    tstr &= 3;
    TSTR = tstr;
    TCOR1 = 0xffffffff;
    TCNT1 = 0xffffffff;
    TCR1 = 4;
    tstr = TSTR;
    tstr |= 4;
    TSTR = tstr;
}
