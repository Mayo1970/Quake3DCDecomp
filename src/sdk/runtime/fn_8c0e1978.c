/* Hitachi SH C runtime (sh4nlfzn): a second copy of memcmp. The member name is unknown. */

int fn_8c0e1978(const unsigned char *s1, const void *s2, unsigned long n)
{
    const unsigned char *p2 = s2;
    unsigned long i;

    if (n == 0)
        return 0;
    for (i = 0; i < n; i++) {
        if (*s1++ != *p2++)
            break;
    }
    return s1[-1] - p2[-1];
}
