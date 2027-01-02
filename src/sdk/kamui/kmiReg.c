/* Kamui2 register write and read at 0xa05f8000 plus an offset. */

int kmiWriteRegister(unsigned long off, unsigned long val)
{
    *(volatile unsigned long *)(0xa05f8000 + off) = val;
    return 1;
}

unsigned long kmiReadRegister(unsigned long off)
{
    return *(volatile unsigned long *)(0xa05f8000 + off);
}
