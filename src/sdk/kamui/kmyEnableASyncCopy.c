/* Kamui2 kmyEnableASyncCopy (0xb8568): turns the asynchronous copy flag on or off, but only while kmyGetInterruptLevel()
   is 0. */
extern unsigned long kmyASyncCopyOn;

unsigned long kmyGetInterruptLevel(void);

int kmyEnableASyncCopy(int on)
{
    if (kmyGetInterruptLevel() == 0) {
        kmyASyncCopyOn = on ? 1 : 0;
        return 0;
    }
    return 0xeeee;
}
