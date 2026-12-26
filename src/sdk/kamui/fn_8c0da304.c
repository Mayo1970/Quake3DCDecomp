/* Kamui2 (0xca304): sets bit 30 of a control word. */
void fn_8c0da304(unsigned long *p)
{
    *p |= 0x40000000;
}
