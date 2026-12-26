extern unsigned long syTmrGetCount(void);
extern unsigned long syTmrDiffCount(unsigned long start, unsigned long end);
extern unsigned long syTmrCountToMicro(unsigned long n);
void ETD_DlcWait(unsigned long usec)
{
    unsigned long start;
    unsigned long us;
    start = syTmrGetCount();
    for (;;) {
        us = syTmrDiffCount(start, syTmrGetCount());
        us = syTmrCountToMicro(us);
        if (us > usec) {
            break;
        }
    }
}
