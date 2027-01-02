/* Kamui2 (0xb7e28): rewrites register 0xe8 with bit 3 set for mode 1, holding bit 0 of register 0x44 clear meanwhile. */
extern volatile unsigned long kmyDisplayReadCtrl;
extern volatile unsigned long kmyDisplayVideoCtrl;

int kmiWriteRegister(unsigned long off, unsigned long val);

int kmyBlankScreen(int mode)
{
    unsigned long v;

    if (mode == 1) {
        kmiWriteRegister(0x44, kmyDisplayReadCtrl & ~1UL);
        v = kmyDisplayVideoCtrl | 8;
    } else {
        kmiWriteRegister(0x44, kmyDisplayReadCtrl & ~1UL);
        v = kmyDisplayVideoCtrl;
    }
    kmiWriteRegister(0xe8, v);
    kmiWriteRegister(0x44, kmyDisplayReadCtrl);
    return 0;
}
