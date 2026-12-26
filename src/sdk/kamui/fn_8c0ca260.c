/* Kamui2 (0xba260): writes the low 24 bits of n to register 0x40. */
int fn_8c0d9e50(unsigned long off, unsigned long val);

int fn_8c0ca260(unsigned long n)
{
    fn_8c0d9e50(0x40, n & 0xffffff);
    return 0;
}
