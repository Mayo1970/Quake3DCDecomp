/* Kamui2 kmyWaitVBlank (0xba498): waits for the vertical blank flag to be clear and then to rise. Both waits
   share one TMU timeout, and the caller can't tell a timeout from success. */
#define VBLANK_TIMEOUT 0x3d09 /* TMU ticks */
#define VBLANK_FLAG 0x2000

unsigned long kmiReadRegister(unsigned long off);

int kmyWaitVBlank(void)
{
    volatile unsigned long *tmu;
    unsigned long start;
    unsigned long v;
    int high;

    tmu = (volatile unsigned long *)0xffd8000c;
    start = *tmu;
    high = 1;
    while (start - *tmu < VBLANK_TIMEOUT) {
        v = kmiReadRegister(0x10c);
        if ((v & VBLANK_FLAG) == 0) {
            high = 0;
            break;
        }
    }
    if (high == 0) {
        while (start - *tmu < VBLANK_TIMEOUT) {
            v = kmiReadRegister(0x10c);
            if ((v & VBLANK_FLAG) != 0) {
                break;
            }
        }
    }
    return 0;
}
