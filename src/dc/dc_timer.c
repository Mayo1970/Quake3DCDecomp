/* DC millisecond and microsecond clocks on SH-4 TMU channel 1 (peripheral clock/1024, 20.48 us per tick). */
#define TSTR  (*(volatile unsigned char *)0xffd80004)
#define TCOR1 (*(volatile unsigned int *)0xffd80020)
#define TCNT1 (*(volatile unsigned int *)0xffd80024)
#define TCR1  (*(volatile unsigned short *)0xffd80028)

void syTmrGenStart(void);

extern unsigned int sys_milliseconds;
extern unsigned int sys_lastTicks;

int Sys_Milliseconds(void)
{
    unsigned int now;
    float scale;
    int ms;

    now = 0xffffffff - TCNT1;
    scale = 0.02048f;
    ms = (now < sys_lastTicks ? (float)(now - sys_lastTicks - 1) : (float)(now - sys_lastTicks)) * scale;
    if (ms) {
        sys_milliseconds += ms;
        sys_lastTicks = now;
    }
    return sys_milliseconds;
}

int DC_Microseconds(void)
{
    return (float)(0xffffffff - TCNT1) * 20.48f;
}

void DC_InitTimer(void)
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
