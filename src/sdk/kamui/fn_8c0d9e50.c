/* Kamui2 register write and read at 0xa05f8000 plus an offset. */

int fn_8c0d9e50(unsigned long off, unsigned long val)
{
    *(volatile unsigned long *)(0xa05f8000 + off) = val;
    return 1;
}

unsigned long fn_8c0d9e5a(unsigned long off)
{
    return *(volatile unsigned long *)(0xa05f8000 + off);
}
