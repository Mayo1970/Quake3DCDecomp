/* Kamui2 (0xca314): sets bit 29 of a control word. */
void fn_8c0da314(unsigned long *p)
{
    *p |= 0x20000000;
}
