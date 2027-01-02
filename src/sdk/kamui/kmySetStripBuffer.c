/* Kamui2 (0xba34c): stores the strip buffer enable bit (on) and n / 32 into 0x8c52aad0, the copy of register
   0x44, and keeps on and n as passed. */
extern volatile unsigned long kmyDisplayReadCtrl;
extern volatile long kmyDisplayStripBufferOn;
extern volatile long kmyDisplayStripBufferLines;

int kmySetStripBuffer(long on, long n)
{
    long d = n / 32;
    unsigned long v = kmyDisplayReadCtrl & 0xffa0ffff;

    v |= ((d & 31) << 16) | ((on & 1) << 22);
    kmyDisplayReadCtrl = v;
    kmyDisplayStripBufferOn = on;
    kmyDisplayStripBufferLines = n;
    return 0;
}
