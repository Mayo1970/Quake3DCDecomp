/* Kamui2 (0xca2f4): clears bit 29 of a control word. */
void fn_8c0da2f4(unsigned long *p)
{
    *p &= 0xdfffffff;
}
