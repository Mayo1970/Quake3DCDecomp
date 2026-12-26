/* Hitachi SH C runtime (sh4nlfzn): classifies a double as finite (0), NaN (1) or infinity (2). The member name is unknown. */

int fn_8c0e2afc(double x)
{
    unsigned long *p;

    p = (unsigned long *)&x + 1;
    if ((*p & 0x7ff00000) != 0x7ff00000)
        return 0;
    if ((*p & 0xfffff) != 0)
        return 1;
    p--;
    if (*p != 0)
        return 1;
    return 2;
}
