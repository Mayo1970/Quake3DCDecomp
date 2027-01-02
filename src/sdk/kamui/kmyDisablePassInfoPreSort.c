/* Kamui2 (0xca2f4): clears bit 29 of a control word. */
void kmyDisablePassInfoPreSort(unsigned long *p)
{
    *p &= 0xdfffffff;
}
