/* Kamui2 (0xba260): writes the low 24 bits of n to register 0x40. */
int kmiWriteRegister(unsigned long off, unsigned long val);

int kmySetBorderColor(unsigned long n)
{
    kmiWriteRegister(0x40, n & 0xffffff);
    return 0;
}
