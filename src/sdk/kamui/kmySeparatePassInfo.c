/* Kamui2 kmySeparatePassInfo (0xba1ec): splits a pass word into five 2-bit fields. */
int kmySeparatePassInfo(unsigned long info, unsigned long *a, unsigned long *b,
                        unsigned long *c, unsigned long *d, unsigned long *e)
{
    *a = info & 3;
    *b = (info >> 4) & 3;
    *c = (info >> 8) & 3;
    *d = (info >> 12) & 3;
    *e = (info >> 16) & 3;
    return 0;
}
