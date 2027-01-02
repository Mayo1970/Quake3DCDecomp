/* Kamui2 (0xca324): clears bit 30 of a control word. */
void kmyEnablePassInfoZClear(unsigned long *p)
{
    *p &= 0xbfffffff;
}
