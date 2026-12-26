/* Kamui2 (0xca324): clears bit 30 of a control word. */
void fn_8c0da324(unsigned long *p)
{
    *p &= 0xbfffffff;
}
